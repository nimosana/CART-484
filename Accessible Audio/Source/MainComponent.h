#pragma once

#include <JuceHeader.h>
#include "UI/CropDialog.h"
#include "LookAndFeel/DarkLookAndFeel.h"
#include "UI/AccessibleMenuBar.h"
#include "GamepadManager.h"

#include <deque>
#include <array>

class MainComponent : public juce::AudioAppComponent,
	public juce::KeyListener,
	public juce::MenuBarModel,
	private juce::Timer
{
public:
	MainComponent();
	~MainComponent() override;

	void paint(juce::Graphics&) override;
	void resized() override;

	// Audio
	void prepareToPlay(int samplesPerBlockExpected, double sampleRate) override;
	void getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill) override;
	void releaseResources() override;

	// Keyboard
	bool keyPressed(const juce::KeyPress& key, juce::Component*) override;

	// Effects
	void toggleGainEditMode();
	void toggleLowShelf();
	void toggleLowShelfEdit();
	void toggleHighShelf();
	void toggleHighShelfEdit();
	void toggleFadeIn();
	void toggleFadeInEdit();
	void toggleFadeOut();
	void toggleFadeOutEdit();
	void toggleMidFade();
	void toggleMidFadeEdit();
	void toggleEq();
	void toggleEqEdit();
	bool checkIfOpenFile(bool, bool);

	// Existing controller-ready functions
	void scrubbingLeft();
	void scrubbingRight();

	// Playback and navigation
	void scrubToDigit(int digit);
	void scrubBy(double seconds);
	void jumpToStart();
	void jumpToEnd();
	void togglePlayback();

	// File operations and history
	void undoAction();
	void redoAction();
	void importAudioFile();
	void exportAudioFile();

	// Accessibility announcements
	void announceCurrentTime();
	void announceCurrentEffectsStatus();

	// Cropping
	void setCropStart();
	void setCropEnd();
	void applyCrop();
	void setSplitPoint();
	void cycleSplitMode();
	void toggleSplitEffect();
	void setSplitKeepBefore(bool keepBefore);
	void toggleSplitEdit();

	// EQ editing
	void selectEQBand(int direction);
	void toggleSelectedEQBand();
	void adjustSelectedEQGain(double amount);
	void adjustSelectedEQQ(double amount);

	// Fade editing
	void adjustMidFadeDuration(double amount);
	void adjustMidFadePosition(double amount);
	void adjustFadeInDuration(double amount);
	void adjustFadeOutDuration(double amount);

	// Filter and gain editing
	void adjustLowShelfFrequency(double amount);
	void adjustHighShelfFrequency(double amount);
	void adjustGainBy(double amount);

	// Menus
	void openMenu(int menuIndex);

	// Controller functions
	void controllerDpadDown();
	void controllerSquare();
	void controllerTriangle();

	// Trigger state
	bool isL2Pressed() const;
	bool isR2Pressed() const;

	// Mouse (EQ dragging) can make Vytautas lose keyboard focus
	// void mouseDown(const juce::MouseEvent& e) override;
	// void mouseDrag(const juce::MouseEvent& e) override;

	// Menu
	juce::StringArray getMenuBarNames() override;
	juce::PopupMenu getMenuForIndex(int menuIndex, const juce::String&) override;
	void menuItemSelected(int menuItemID, int) override;

	void timerCallback() override { repaint(); }

private:
	void importFile();
	void exportModifiedFile();
	void updateFilterCoefficients();
	void openCropDialog(bool isStart);
	void announceTime();
	void announceEffectsStatus();

	DarkLookAndFeel darkLAF;

	std::unique_ptr<juce::MemoryAudioSource> memorySource;
	static juce::String formatTime(double seconds);

	int activeMenuIndex = -1;
	juce::PopupMenu activePopup;
	std::unique_ptr<AccessibleMenuBar> menuBar;

	juce::AudioFormatManager formatManager;
	std::unique_ptr<juce::AudioFormatReaderSource> readerSource;
	juce::AudioTransportSource transportSource;
	juce::File currentFile;
	std::shared_ptr<juce::AudioBuffer<float>> sharedAudioBuffer;

	double fileSampleRate = 44100.0;
	int fileNumChannels = 2;
	double cropStart = -1.0;
	double cropEnd = -1.0;
	bool cropEnabled = true;
	double splitPoint = -1.0;
	bool splitEnabled = false;
	bool splitKeepBefore = true;
	bool splitEditMode = false;

	float gain = 1.0f;
	float gainStep = 0.1f;
	bool gainEditMode = false;
	bool scrubMode = false;

	bool fadeInEnabled = false;
	bool fadeOutEnabled = false;
	bool fadeInEditMode = false;
	bool fadeOutEditMode = false;
	double fadeInDuration = 1.0;
	double fadeOutDuration = 1.0;

	bool midFadeEnabled = false;
	bool midFadeEditMode = false;
	double midFadeCenter = 0.0;
	double midFadeDuration = 1.0;

	bool lowPassEnabled = false;
	bool highPassEnabled = false;
	bool lowFreqEditMode = false;
	bool highFreqEditMode = false;
	double lowShelfFreq = 300.0;
	double highShelfFreq = 8000.0;
	double currentSampleRate = 44100.0;

	juce::IIRFilter lowShelfFilter[2];
	juce::IIRFilter highShelfFilter[2];

	juce::StringArray effectHistory;
	void logEffect(const juce::String& description);

	static constexpr int kNumEQBands = 11;

	struct EQBand
	{
		juce::String name;
		double freq, gainDB, Q;
		bool enabled;
	};

	struct AppState
	{
		juce::String description;
		float gain, gainStep;
		bool fadeInEnabled, fadeOutEnabled;
		double fadeInDuration, fadeOutDuration;
		bool lowPassEnabled, highPassEnabled;
		double lowShelfFreq, highShelfFreq;
		double cropStart, cropEnd;
		bool eqEnabled, midFadeEnabled;
		double midFadeCenter, midFadeDuration;
		EQBand eqBands[kNumEQBands];
		std::shared_ptr<juce::AudioBuffer<float>> sharedBuffer;
		double fileSampleRate;
		int fileNumChannels;
		double splitPoint;
		bool splitEnabled, splitKeepBefore;
	};

	static constexpr int maxUndoLevels = 50;

	std::deque<AppState> undoStack, redoStack;

	void saveUndoState(const juce::String& description);
	void performUndo();
	void performRedo();
	AppState captureCurrentState();
	void restoreState(const AppState& state);

	EQBand eqBands[kNumEQBands] = {
		{"20 Hz",    20.0,    0.0, 1.0, false},
		{"63 Hz",    63.0,    0.0, 1.0, false},
		{"125 Hz",   125.0,   0.0, 1.0, false},
		{"250 Hz",   250.0,   0.0, 1.0, false},
		{"500 Hz",   500.0,   0.0, 1.0, false},
		{"1k Hz",    1000.0,  0.0, 1.0, false},
		{"2k Hz",    2000.0,  0.0, 1.0, false},
		{"4k Hz",    4000.0,  0.0, 1.0, false},
		{"8k Hz",    8000.0,  0.0, 1.0, false},
		{"16k Hz",   16000.0, 0.0, 1.0, false},
		{"20k Hz",   20000.0, 0.0, 1.0, false}
	};

	bool eqEnabled = false;
	bool eqEditMode = false;
	int eqSelectedBand = 0;
	int selectedControllerEffect = 0; // Gain, mid-fade, fade in/out, shelves, crop, split, EQ
	float controllerGainLevel = 2.0f;

	juce::Rectangle<int> eqSlidersArea;

	// Dynamic layout: computed each paint() so curve + EQ share remaining height
	int eqFlexCurveH = 140;
	int eqFlexH = 200;
	juce::IIRFilter eqFilter[kNumEQBands][2];

	void updateEQCoefficients();
	void applyEQToBuffer(float* data, int numSamples, int channel);
	void drawEQSliders(juce::Graphics& g, juce::Rectangle<int> area);

	GamepadManager gamepad;

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainComponent)
};
