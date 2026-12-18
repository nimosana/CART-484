#include "MainComponent.h"

//==============================================================================
// File I/O and transport: importing a WAV file, play/pause, and exporting the
// modified audio (gain/fades/EQ/crop baked in) back out to disk.
//==============================================================================
//==============================================================================
void MainComponent::importFile()
{
    auto chooser = std::make_shared<juce::FileChooser>(
        "Select a WAV file",
        juce::File{},
        "*.wav");
    chooser->launchAsync(
        juce::FileBrowserComponent::openMode |
        juce::FileBrowserComponent::canSelectFiles,
        [this, chooser](const juce::FileChooser& fc)
        {
            juce::File file = fc.getResult();
            if (!file.existsAsFile()) return;
            currentFile = file;
            transportSource.stop();
            transportSource.setSource(nullptr);
            readerSource.reset();
            memorySource.reset();
            sharedAudioBuffer.reset();
            std::unique_ptr<juce::AudioFormatReader> reader(formatManager.createReaderFor(file));
            if (reader == nullptr) return;
            currentSampleRate = reader->sampleRate;
            fileSampleRate = reader->sampleRate;
            fileNumChannels = (int)reader->numChannels;
            cropStart = cropEnd = -1.0;
            splitPoint = -1.0;
            splitEnabled = false;
            splitKeepBefore = true;
            splitEditMode = false;
            updateFilterCoefficients();
            updateEQCoefficients();
            auto newSource = std::make_unique<juce::AudioFormatReaderSource>(reader.release(), true);
            transportSource.setSource(newSource.get(), 0, nullptr, newSource->getAudioFormatReader()->sampleRate);
            readerSource.reset(newSource.release());
            juce::AccessibilityHandler::postAnnouncement(currentFile.getFileName() + " loaded successfully.", juce::AccessibilityHandler::AnnouncementPriority::high);
        });
}

//==============================================================================
void MainComponent::togglePlayback()
{
    bool hasSource = (readerSource != nullptr) || (memorySource != nullptr);
    if (!hasSource) return;
    if (transportSource.isPlaying())
        transportSource.stop();
    else
        transportSource.start();
}

void MainComponent::exportModifiedFile()
{
    if ((sharedAudioBuffer == nullptr || sharedAudioBuffer->getNumSamples() <= 0) &&
        (readerSource == nullptr || !currentFile.existsAsFile()))
        return;
    auto chooser = std::make_shared<juce::FileChooser>(
        "Export modified WAV file",
        currentFile.getSiblingFile(currentFile.getFileNameWithoutExtension() + "_modified"),
        "*.wav");
    chooser->launchAsync(
        juce::FileBrowserComponent::saveMode |
        juce::FileBrowserComponent::canSelectFiles,
        [this, chooser](const juce::FileChooser& fc)
        {
            auto outputFile = fc.getResult();
            if (outputFile == juce::File{}) return;
            if (!outputFile.hasFileExtension(".wav"))
                outputFile = outputFile.withFileExtension(".wav");

            // Resolve the active source and its cut range after the async file chooser
            // returns, so edits made while it is open are included in this export.
            const bool hasMemoryBuffer = (sharedAudioBuffer != nullptr && sharedAudioBuffer->getNumSamples() > 0);
            std::unique_ptr<juce::AudioFormatReader> sourceReader;
            if (!hasMemoryBuffer)
            {
                if (readerSource == nullptr || !currentFile.existsAsFile()) return;
                sourceReader.reset(formatManager.createReaderFor(currentFile));
                if (sourceReader == nullptr) return;
            }

            const double exportSR = hasMemoryBuffer ? fileSampleRate : sourceReader->sampleRate;
            const int exportChannels = hasMemoryBuffer ? sharedAudioBuffer->getNumChannels() : (int)sourceReader->numChannels;
            const juce::int64 sourceSamples = hasMemoryBuffer
                ? (juce::int64)sharedAudioBuffer->getNumSamples()
                : sourceReader->lengthInSamples;
            if (exportSR <= 0.0 || exportChannels <= 0 || sourceSamples <= 0) return;
            const double sourceLength = (double)sourceSamples / exportSR;
            if (splitEnabled && splitPoint < 0.0)
            {
                juce::AccessibilityHandler::postAnnouncement("File split is enabled, but no split point has been set. Press T to set one before exporting.", juce::AccessibilityHandler::AnnouncementPriority::high);
                return;
            }
            auto startSample = (juce::int64)(juce::jlimit(0.0, sourceLength, cropStart >= 0.0 ? cropStart : 0.0) * exportSR);
            auto endSample = (juce::int64)(juce::jlimit(0.0, sourceLength, cropEnd >= 0.0 ? cropEnd : sourceLength) * exportSR);
            if (splitEnabled && splitPoint >= 0.0)
            {
                const auto splitSample = (juce::int64)(juce::jlimit(0.0, sourceLength, splitPoint) * exportSR);
                if (splitKeepBefore) endSample = juce::jmin(endSample, splitSample);
                else startSample = juce::jmax(startSample, splitSample);
            }
            if (startSample >= endSample)
            {
                juce::AccessibilityHandler::postAnnouncement("The crop or split points leave no audio to export.", juce::AccessibilityHandler::AnnouncementPriority::high);
                return;
            }

            const auto selectedSamples64 = endSample - startSample;
            if (selectedSamples64 > 0x7fffffff)
            {
                juce::AccessibilityHandler::postAnnouncement("The selected audio section is too large to buffer for export.", juce::AccessibilityHandler::AnnouncementPriority::high);
                return;
            }
            const int selectedSamples = (int)selectedSamples64;
            juce::AudioBuffer<float> exportBuffer(exportChannels, selectedSamples);
            if (hasMemoryBuffer)
            {
                for (int ch = 0; ch < exportChannels; ++ch)
                    exportBuffer.copyFrom(ch, 0, *sharedAudioBuffer, ch, (int)startSample, selectedSamples);
            }
            else if (!sourceReader->read(&exportBuffer, 0, selectedSamples, startSample, true, true))
            {
                juce::AccessibilityHandler::postAnnouncement("Could not read the selected audio section for export.", juce::AccessibilityHandler::AnnouncementPriority::high);
                return;
            }

            std::unique_ptr<juce::FileOutputStream> fileStream(outputFile.createOutputStream());
            if (fileStream == nullptr || !fileStream->openedOk()) return;
            juce::WavAudioFormat wavFormat;
            std::unique_ptr<juce::AudioFormatWriter> writer(wavFormat.createWriterFor(fileStream.release(), exportSR, (unsigned int)exportChannels, 16, {}, 0));
            if (writer == nullptr) return;

            juce::IIRFilter exportLow[2], exportHigh[2];
            auto lowCoeffs = juce::IIRCoefficients::makeLowShelf(exportSR, lowShelfFreq, 0.7, 0.25f);
            auto highCoeffs = juce::IIRCoefficients::makeHighShelf(exportSR, highShelfFreq, 0.7, 0.25f);
            juce::IIRFilter exportEQ[kNumEQBands][2];
            if (eqEnabled)
            {
                for (int b = 0; b < kNumEQBands; ++b)
                {
                    float lg = juce::Decibels::decibelsToGain((float)eqBands[b].gainDB);
                    auto c = juce::IIRCoefficients::makePeakFilter(exportSR, eqBands[b].freq, eqBands[b].Q, lg);
                    for (int ch = 0; ch < 2; ++ch)
                        exportEQ[b][ch].setCoefficients(c);
                }
            }
            for (int ch = 0; ch < 2; ++ch)
            {
                exportLow[ch].setCoefficients(lowCoeffs);
                exportHigh[ch].setCoefficients(highCoeffs);
            }

            exportBuffer.applyGain(gain);
            for (int ch = 0; ch < exportBuffer.getNumChannels() && ch < 2; ++ch)
            {
                float* data = exportBuffer.getWritePointer(ch);
                if (lowPassEnabled) exportLow[ch].processSamples(data, selectedSamples);
                if (highPassEnabled) exportHigh[ch].processSamples(data, selectedSamples);
                if (eqEnabled)
                    for (int b = 0; b < kNumEQBands; ++b)
                        if (eqBands[b].enabled) exportEQ[b][ch].processSamples(data, selectedSamples);
                if (fadeInEnabled || fadeOutEnabled || midFadeEnabled)
                {
                    for (int s = 0; s < selectedSamples; ++s)
                    {
                        const double pos = (double)(startSample + s) / exportSR;
                        float fadeGain = 1.0f;
                        if (fadeInEnabled && fadeInDuration > 0.0)
                            fadeGain *= juce::jlimit(0.0f, 1.0f, (float)(pos / fadeInDuration));
                        if (fadeOutEnabled && fadeOutDuration > 0.0)
                            fadeGain *= juce::jlimit(0.0f, 1.0f, (float)((sourceLength - pos) / fadeOutDuration));
                        if (midFadeEnabled && midFadeDuration > 0.0)
                        {
                            const double halfDip = midFadeDuration * 0.5;
                            const double dipStart = midFadeCenter - halfDip;
                            const double dipEnd = midFadeCenter + halfDip;
                            if (pos >= dipStart && pos < midFadeCenter)
                            {
                                const double t = (midFadeCenter - pos) / halfDip;
                                fadeGain *= (float)(0.5 * (1.0 - std::cos(juce::MathConstants<double>::pi * t)));
                            }
                            else if (pos >= midFadeCenter && pos <= dipEnd)
                            {
                                const double t = (pos - midFadeCenter) / halfDip;
                                fadeGain *= (float)(0.5 * (1.0 - std::cos(juce::MathConstants<double>::pi * t)));
                            }
                        }
                        data[s] *= fadeGain;
                    }
                }
            }
            writer->writeFromAudioSampleBuffer(exportBuffer, 0, selectedSamples);
        });
}
