#include "MainComponent.h"

void MainComponent::toggleGainEditMode()
{
	bool anyOther = fadeInEditMode || fadeOutEditMode || lowFreqEditMode || highFreqEditMode || eqEditMode;
	if (anyOther)
	{
		fadeInEditMode = fadeOutEditMode = lowFreqEditMode = highFreqEditMode = eqEditMode = false;
		gainEditMode = true;
	}
	else {
		gainEditMode = !gainEditMode;
	}
	saveUndoState("Gain edit mode " + juce::String(gainEditMode ? "enabled" : "disabled"));
	logEffect("Gain edit mode " + juce::String(gainEditMode ? "enabled" : "disabled"));
	juce::AccessibilityHandler::postAnnouncement(
		gainEditMode ? "Gain edit mode enabled. Use up and down arrow keys to edit gain." : "Gain edit mode disabled.",
		juce::AccessibilityHandler::AnnouncementPriority::high);
	repaint();
}

void MainComponent::toggleLowShelf() {
	saveUndoState("Low shelf filter " + juce::String(!lowPassEnabled ? "on" : "off"));
	logEffect("Low shelf filter " + juce::String(!lowPassEnabled ? "on" : "off"));
	lowPassEnabled = !lowPassEnabled;
	juce::AccessibilityHandler::postAnnouncement(lowPassEnabled
		? "Low shelf filter on. " + juce::String((int)lowShelfFreq) + " Hz. Press Ctrl + L to edit frequencies."
		: "Low shelf filter off.",
		juce::AccessibilityHandler::AnnouncementPriority::high);
	lowShelfFilter[0].reset();
	lowShelfFilter[1].reset();
	repaint();
}
void MainComponent::toggleLowShelfEdit() {
	bool anyOther = gainEditMode || fadeInEditMode || fadeOutEditMode ||
		highFreqEditMode || eqEditMode;
	bool targetState = anyOther ? true : !lowFreqEditMode;
	if (targetState && !lowPassEnabled)
	{
		juce::AccessibilityHandler::postAnnouncement("Low shelf filter is off. Press L to enable it first.", juce::AccessibilityHandler::AnnouncementPriority::high);
		return;
	}
	gainEditMode = fadeInEditMode = fadeOutEditMode = highFreqEditMode = eqEditMode = false;
	lowFreqEditMode = targetState;
	juce::AccessibilityHandler::postAnnouncement(
		lowFreqEditMode ? "Low shelf frequency edit mode. Use up and down arrows to change frequency. Currently " + juce::String((int)lowShelfFreq) + " Hz." : "Low shelf frequency edit mode off.",
		juce::AccessibilityHandler::AnnouncementPriority::high);
	repaint();
}
void MainComponent::toggleHighShelf() {
	saveUndoState("High shelf filter " + juce::String(!highPassEnabled ? "on" : "off"));
	logEffect("High shelf filter " + juce::String(!highPassEnabled ? "on" : "off"));
	highPassEnabled = !highPassEnabled;
	juce::AccessibilityHandler::postAnnouncement(highPassEnabled
		? "High shelf filter on. " + juce::String((int)highShelfFreq) + " Hz. Press Ctrl + H to edit frequencies."
		: "High shelf filter off.",
		juce::AccessibilityHandler::AnnouncementPriority::high);
	highShelfFilter[0].reset();
	highShelfFilter[1].reset();
	repaint();
}
void MainComponent::toggleHighShelfEdit() {
	bool anyOther = gainEditMode || fadeInEditMode || fadeOutEditMode ||
		lowFreqEditMode || eqEditMode;
	bool targetState = anyOther ? true : !highFreqEditMode;
	if (targetState && !highPassEnabled)
	{
		juce::AccessibilityHandler::postAnnouncement("High shelf filter is off. Press H to enable it first.", juce::AccessibilityHandler::AnnouncementPriority::high);
		return;
	}
	gainEditMode = lowFreqEditMode = fadeInEditMode = fadeOutEditMode = eqEditMode = false;
	highFreqEditMode = targetState;
	juce::AccessibilityHandler::postAnnouncement(
		highFreqEditMode ? "High shelf frequency edit mode. Use up and down arrows to change frequency. Currently " + juce::String((int)highShelfFreq) + " Hz." : "High shelf frequency edit mode off.",
		juce::AccessibilityHandler::AnnouncementPriority::high);
	repaint();
}
void MainComponent::toggleFadeIn() {
	saveUndoState("Fade in " + juce::String(!fadeInEnabled ? "on" : "off"));
	logEffect("Fade in " + juce::String(!fadeInEnabled ? "on" : "off"));
	fadeInEnabled = !fadeInEnabled;
	juce::AccessibilityHandler::postAnnouncement(
		fadeInEnabled
		? "Fade in on. " + juce::String(fadeInDuration, 1) + " seconds. Press Ctrl + Q to edit duration."
		: "Fade in off.",
		juce::AccessibilityHandler::AnnouncementPriority::high);
	repaint();
}
void MainComponent::toggleFadeInEdit() {
	bool anyOther = gainEditMode || fadeOutEditMode ||
		lowFreqEditMode || highFreqEditMode || eqEditMode;
	bool targetState = anyOther ? true : !fadeInEditMode;
	if (targetState && !fadeInEnabled)
	{
		juce::AccessibilityHandler::postAnnouncement("Fade in is off. Press Q to enable it first.", juce::AccessibilityHandler::AnnouncementPriority::high);
		return;
	}
	gainEditMode = fadeOutEditMode = lowFreqEditMode = highFreqEditMode = eqEditMode = false;
	fadeInEditMode = targetState;
	juce::AccessibilityHandler::postAnnouncement(
		fadeInEditMode ? "Fade in duration edit mode. Use up and down arrows to change duration. Currently " + juce::String(fadeInDuration, 1) + " seconds." : "Fade in duration edit mode off.",
		juce::AccessibilityHandler::AnnouncementPriority::high);
	repaint();
}
void MainComponent::toggleFadeOut() {
	saveUndoState("Fade out " + juce::String(!fadeOutEnabled ? "on" : "off"));
	logEffect("Fade out " + juce::String(!fadeOutEnabled ? "on" : "off"));
	fadeOutEnabled = !fadeOutEnabled;
	juce::AccessibilityHandler::postAnnouncement(
		fadeOutEnabled
		? "Fade out on. " + juce::String(fadeOutDuration, 1) + " seconds. Press Ctrl + W to edit duration."
		: "Fade out off.",
		juce::AccessibilityHandler::AnnouncementPriority::high);
	repaint();
}
void MainComponent::toggleFadeOutEdit() {
	bool anyOther = gainEditMode || fadeInEditMode ||
		lowFreqEditMode || highFreqEditMode || eqEditMode;
	bool targetState = anyOther ? true : !fadeOutEditMode;
	if (targetState && !fadeOutEnabled)
	{
		juce::AccessibilityHandler::postAnnouncement("Fade out is off. Press W to enable it first.", juce::AccessibilityHandler::AnnouncementPriority::high);
		return;
	}
	gainEditMode = fadeInEditMode = lowFreqEditMode = highFreqEditMode = eqEditMode = false;
	fadeOutEditMode = targetState;
	juce::AccessibilityHandler::postAnnouncement(
		fadeOutEditMode ? "Fade out duration edit mode. Use up and down arrows to change duration. Currently " + juce::String(fadeOutDuration, 1) + " seconds." : "Fade out duration edit mode off.",
		juce::AccessibilityHandler::AnnouncementPriority::high);
	repaint();
}
void MainComponent::toggleMidFade() {
	double pos = transportSource.getCurrentPosition();
	if (!midFadeEnabled)
	{
		midFadeCenter = pos;
		midFadeEnabled = true;
		saveUndoState("Mid-fade on at " + formatTime(midFadeCenter));
		logEffect("Mid-fade on at " + formatTime(midFadeCenter));
		juce::AccessibilityHandler::postAnnouncement(
			"Mid-fade enabled at " + formatTime(midFadeCenter) + ". Press Ctrl + M to edit.",
			juce::AccessibilityHandler::AnnouncementPriority::high);
	}
	else
	{
		midFadeEnabled = false;
		midFadeEditMode = false;
		saveUndoState("Mid-fade off");
		logEffect("Mid-fade off");
		juce::AccessibilityHandler::postAnnouncement("Mid-fade off.", juce::AccessibilityHandler::AnnouncementPriority::high);
	}
	repaint();
}
void MainComponent::toggleMidFadeEdit() {
	if (!midFadeEditMode && !midFadeEnabled)
	{
		juce::AccessibilityHandler::postAnnouncement("Mid-fade is off. Press M at the desired position to enable it first.", juce::AccessibilityHandler::AnnouncementPriority::high);
		return;
	}
	gainEditMode = fadeInEditMode = fadeOutEditMode = lowFreqEditMode = highFreqEditMode = eqEditMode = false;
	midFadeEditMode = !midFadeEditMode;
	juce::AccessibilityHandler::postAnnouncement(
		midFadeEditMode
		? "Mid-fade edit mode. Shift + Left and Right arrows adjust position by 0.1 seconds. Ctrl + Shift + Left and Right arrows adjust position by 1 second. Up and Down arrows change duration. Centre at " + formatTime(midFadeCenter) + ", duration " + juce::String(midFadeDuration, 1) + " seconds."
		: "Mid-fade edit mode off.",
		juce::AccessibilityHandler::AnnouncementPriority::high);
	repaint();
}
void MainComponent::toggleEq() {
	eqEnabled = !eqEnabled;
	juce::AccessibilityHandler::postAnnouncement(
		eqEnabled ? "EQ on. Press Ctrl + E to enter EQ band editing mode." : "EQ off.",
		juce::AccessibilityHandler::AnnouncementPriority::high);
	repaint();
}
void MainComponent::toggleEqEdit() {
	bool anyOther = gainEditMode || fadeInEditMode || fadeOutEditMode ||
		lowFreqEditMode || highFreqEditMode;
	bool targetState = anyOther ? true : !eqEditMode;
	if (targetState && !eqEnabled)
	{
		juce::AccessibilityHandler::postAnnouncement("EQ is off. Press E to enable it first.", juce::AccessibilityHandler::AnnouncementPriority::high);
		return;
	}
	gainEditMode = fadeInEditMode = fadeOutEditMode = lowFreqEditMode = highFreqEditMode = false;
	eqEditMode = targetState;
	juce::AccessibilityHandler::postAnnouncement(
		eqEditMode ? "EQ edit mode. Shift+Left and Right arrows to select band. Up and down arrows to adjust gain." : "EQ edit mode off.",
		juce::AccessibilityHandler::AnnouncementPriority::high);
	repaint();
}
void MainComponent::scrubbingLeft() {
	double currentPos = transportSource.getCurrentPosition();
	double newPos = currentPos - 5.0;

	if (newPos < 0.0)
	{
		transportSource.setPosition(0.0);
		gamepad.doubleTick();
	}
	else
	{
		transportSource.setPosition(newPos);
		gamepad.tick();
	}
}
void MainComponent::scrubbingRight() {
	double currentPos = transportSource.getCurrentPosition();
	double newPos = currentPos + 5.0;
	double length = transportSource.getLengthInSeconds();

	if (length > 0.0 && newPos >= length)
	{
		transportSource.setPosition(length);
		gamepad.doubleTick();
	}
	else
	{
		transportSource.setPosition(newPos);
		gamepad.tick();
	}
}
void MainComponent::scrubToDigit(int digit)
{
	if (digit < 0 || digit > 9)
		return;

	double length = transportSource.getLengthInSeconds();

	transportSource.setPosition((digit / 10.0) * length);
	repaint();
}

void MainComponent::scrubBy(double seconds)
{
	double length = transportSource.getLengthInSeconds();
	double currentPos = transportSource.getCurrentPosition();

	double newPos = juce::jlimit(0.0, length, currentPos + seconds);

	transportSource.setPosition(newPos);
	repaint();
}

void MainComponent::jumpToStart()
{
	transportSource.setPosition(0.0);
	repaint();
}

void MainComponent::jumpToEnd()
{
	double length = transportSource.getLengthInSeconds();

	transportSource.setPosition(length);

	juce::AccessibilityHandler::postAnnouncement(
		"Moved to end, " + formatTime(length),
		juce::AccessibilityHandler::AnnouncementPriority::high
	);

	repaint();
}
void MainComponent::undoAction()
{
	performUndo();
}

void MainComponent::redoAction()
{
	performRedo();
}

void MainComponent::importAudioFile()
{
	importFile();
}

void MainComponent::exportAudioFile()
{
	exportModifiedFile();
}
void MainComponent::announceCurrentTime()
{
	announceTime();
}

void MainComponent::announceCurrentEffectsStatus()
{
	announceEffectsStatus();
}
void MainComponent::setCropStart()
{
	cropStart = transportSource.getCurrentPosition();

	juce::String msg =
		"Crop start set at " + formatTime(cropStart);

	juce::AccessibilityHandler::postAnnouncement(
		msg,
		juce::AccessibilityHandler::AnnouncementPriority::high
	);

	repaint();
}

void MainComponent::setCropEnd()
{
	cropEnd = transportSource.getCurrentPosition();

	juce::String msg =
		"Crop end set at " + formatTime(cropEnd);

	juce::AccessibilityHandler::postAnnouncement(
		msg,
		juce::AccessibilityHandler::AnnouncementPriority::high
	);

	repaint();
}

void MainComponent::setSplitPoint()
{
	if (transportSource.getLengthInSeconds() <= 0.0)
	{
		juce::AccessibilityHandler::postAnnouncement("No audio file loaded.", juce::AccessibilityHandler::AnnouncementPriority::high);
		return;
	}

	saveUndoState("Split point set at " + formatTime(transportSource.getCurrentPosition()));
	splitPoint = transportSource.getCurrentPosition();
	logEffect("Split point set at " + formatTime(splitPoint));
	juce::AccessibilityHandler::postAnnouncement("Split point set at " + formatTime(splitPoint), juce::AccessibilityHandler::AnnouncementPriority::high);
	repaint();
}

void MainComponent::cycleSplitMode()
{
	saveUndoState("File split mode changed");
	if (!splitEnabled)
	{
		splitEnabled = true;
		splitKeepBefore = true;
	}
	else if (splitKeepBefore)
		splitKeepBefore = false;
	else
		splitEnabled = false;

	const juce::String status = !splitEnabled ? "File split off." :
		(splitKeepBefore ? "File split on. Export will keep audio before the split point." :
			"File split on. Export will keep audio after the split point.");
	logEffect(status);
	juce::AccessibilityHandler::postAnnouncement(status, juce::AccessibilityHandler::AnnouncementPriority::high);
	repaint();
}

void MainComponent::toggleSplitEffect()
{
	saveUndoState("File split " + juce::String(splitEnabled ? "off" : "on"));
	splitEnabled = !splitEnabled;
	const juce::String status = !splitEnabled ? "File split off." :
		(splitKeepBefore ? "File split on. Keeping the part before the split point." :
			"File split on. Keeping the part after the split point.");
	logEffect(status);
	juce::AccessibilityHandler::postAnnouncement(status, juce::AccessibilityHandler::AnnouncementPriority::high);
	repaint();
}

void MainComponent::setSplitKeepBefore(bool keepBefore)
{
	saveUndoState("File split side changed");
	splitKeepBefore = keepBefore;
	const juce::String status = keepBefore ? "File split will keep the part before the split point." :
		"File split will keep the part after the split point.";
	logEffect(status);
	juce::AccessibilityHandler::postAnnouncement(status, juce::AccessibilityHandler::AnnouncementPriority::high);
	repaint();
}

void MainComponent::toggleSplitEdit()
{
	if (!splitEditMode && !splitEnabled)
	{
		juce::AccessibilityHandler::postAnnouncement("File split is off. Toggle it on first.", juce::AccessibilityHandler::AnnouncementPriority::high);
		return;
	}
	const bool targetState = !splitEditMode;
	gainEditMode = fadeInEditMode = fadeOutEditMode = lowFreqEditMode = highFreqEditMode = eqEditMode = midFadeEditMode = false;
	splitEditMode = targetState;
	juce::AccessibilityHandler::postAnnouncement(
		splitEditMode ? "File split edit mode. Press up or down on the controller to set the split point. Left keeps the part before; right keeps the part after." : "File split edit mode off.",
		juce::AccessibilityHandler::AnnouncementPriority::high);
	repaint();
}

void MainComponent::selectEQBand(int direction)
{
	if (direction == 0)
		return;

	int step = direction > 0 ? 1 : kNumEQBands - 1;

	eqSelectedBand =
		(eqSelectedBand + step) % kNumEQBands;

	juce::String msg;
	msg << "Band " << (eqSelectedBand + 1)
		<< ": " << eqBands[eqSelectedBand].name
		<< ", "
		<< (eqBands[eqSelectedBand].gainDB >= 0 ? "+" : "")
		<< juce::String(eqBands[eqSelectedBand].gainDB, 1)
		<< " dB"
		<< (eqBands[eqSelectedBand].enabled ? ", on." : ", off.");

	juce::AccessibilityHandler::postAnnouncement(
		msg,
		juce::AccessibilityHandler::AnnouncementPriority::high
	);

	repaint();
}

void MainComponent::toggleSelectedEQBand()
{
	eqBands[eqSelectedBand].enabled =
		!eqBands[eqSelectedBand].enabled;

	updateEQCoefficients();

	juce::AccessibilityHandler::postAnnouncement(
		eqBands[eqSelectedBand].name +
		(eqBands[eqSelectedBand].enabled ? " on." : " off."),
		juce::AccessibilityHandler::AnnouncementPriority::high
	);

	repaint();
}

void MainComponent::adjustSelectedEQGain(double amount)
{
	double& db = eqBands[eqSelectedBand].gainDB;

	db = juce::jlimit(-12.0, 12.0, db + amount);
	eqBands[eqSelectedBand].enabled = true;

	updateEQCoefficients();

	juce::String msg;
	msg << eqBands[eqSelectedBand].name << " "
		<< (db >= 0 ? "+" : "")
		<< juce::String(db, 1) << " dB.";

	juce::AccessibilityHandler::postAnnouncement(
		msg,
		juce::AccessibilityHandler::AnnouncementPriority::high
	);

	repaint();
}

void MainComponent::adjustSelectedEQQ(double amount)
{
	double& q = eqBands[eqSelectedBand].Q;

	q = juce::jlimit(0.3, 10.0, q + amount);

	updateEQCoefficients();

	juce::String msg;
	msg << eqBands[eqSelectedBand].name
		<< " Q: " << juce::String(q, 2)
		<< (q < 0.7 ? " (wide)" : q > 2.0 ? " (narrow)" : "");

	juce::AccessibilityHandler::postAnnouncement(
		msg,
		juce::AccessibilityHandler::AnnouncementPriority::high
	);

	repaint();
}
void MainComponent::adjustMidFadeDuration(double amount)
{
	midFadeDuration = juce::jlimit(
		0.1, 30.0, midFadeDuration + amount
	);

	juce::AccessibilityHandler::postAnnouncement(
		"Mid-fade duration " +
		juce::String(midFadeDuration, 1) + " seconds.",
		juce::AccessibilityHandler::AnnouncementPriority::high
	);

	repaint();
}

void MainComponent::adjustMidFadePosition(double amount)
{
	double totalLength = transportSource.getLengthInSeconds();

	midFadeCenter = juce::jlimit(
		0.0,
		juce::jmax(0.0, totalLength),
		midFadeCenter + amount
	);

	saveUndoState(
		"Mid-fade position " + juce::String(midFadeCenter, 1) + "s"
	);

	juce::AccessibilityHandler::postAnnouncement(
		"Mid-fade centre " +
		juce::String(midFadeCenter, 1) + " seconds.",
		juce::AccessibilityHandler::AnnouncementPriority::high
	);

	repaint();
}

void MainComponent::adjustFadeInDuration(double amount)
{
	fadeInDuration = juce::jlimit(
		0.1, 30.0, fadeInDuration + amount
	);

	juce::AccessibilityHandler::postAnnouncement(
		"Fade in " + juce::String(fadeInDuration, 1) + " seconds.",
		juce::AccessibilityHandler::AnnouncementPriority::high
	);

	repaint();
}

void MainComponent::adjustFadeOutDuration(double amount)
{
	fadeOutDuration = juce::jlimit(
		0.1, 30.0, fadeOutDuration + amount
	);

	juce::AccessibilityHandler::postAnnouncement(
		"Fade out " + juce::String(fadeOutDuration, 1) + " seconds.",
		juce::AccessibilityHandler::AnnouncementPriority::high
	);

	repaint();
}
void MainComponent::adjustLowShelfFrequency(double amount)
{
	lowShelfFreq = juce::jlimit(
		0.0, 2000.0, lowShelfFreq + amount
	);

	updateFilterCoefficients();

	juce::AccessibilityHandler::postAnnouncement(
		"Low shelf " + juce::String((int)lowShelfFreq) + " Hz.",
		juce::AccessibilityHandler::AnnouncementPriority::high
	);

	repaint();
}

void MainComponent::adjustHighShelfFrequency(double amount)
{
	highShelfFreq = juce::jlimit(
		1000.0, 20000.0, highShelfFreq + amount
	);

	updateFilterCoefficients();

	juce::AccessibilityHandler::postAnnouncement(
		"High shelf " + juce::String((int)highShelfFreq) + " Hz.",
		juce::AccessibilityHandler::AnnouncementPriority::high
	);

	repaint();
}

void MainComponent::adjustGainBy(double amount)
{
	float newGain = juce::jlimit(
		0.0f, 4.0f, gain + static_cast<float>(amount)
	);

	saveUndoState(
		"Gain adjusted to " + juce::String(newGain, 2)
	);

	logEffect(
		"Gain adjusted to " + juce::String(newGain, 2)
	);

	gain = newGain;

	juce::AccessibilityHandler::postAnnouncement(
		"Gain set to " + juce::String(gain, 1),
		juce::AccessibilityHandler::AnnouncementPriority::high
	);

	repaint();
}
void MainComponent::openMenu(int menuIndex)
{
	if (menuBar != nullptr && menuIndex >= 0 && menuIndex < 4)
		menuBar->openMenuByIndex(menuIndex);
}

bool MainComponent::checkIfOpenFile(bool isCommand, bool altDown) {
	if (isCommand && !altDown && readerSource == nullptr && memorySource == nullptr && transportSource.getLengthInSeconds() <= 0.0)
	{
		juce::AccessibilityHandler::postAnnouncement(
			"No audio file loaded. Press Ctrl + O to open a .wav file.",
			juce::AccessibilityHandler::AnnouncementPriority::high);
		return true;
	}
	else return false;
}
