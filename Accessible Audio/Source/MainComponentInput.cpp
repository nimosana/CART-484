#include "MainComponent.h"
//using namespace MainComponent;

//==============================================================================
// Keyboard input: this app is keyboard/screen-reader driven, so keyPressed()
// is the primary interaction surface. Mouse-drag EQ editing was prototyped
// but is currently disabled in favour of the keyboard workflow (left commented
// out below rather than deleted, in case it is revisited).
//==============================================================================
//==============================================================================
//void MainComponent::mouseDown(const juce::MouseEvent& e)
//{
//    //grabKeyboardFocus();
//    //if (eqSlidersArea.contains(e.getPosition()))
//    //{
//    //    int axisW = 28;
//    //    int trackLeft = eqSlidersArea.getX() + axisW;
//    //    int trackAreaWidth = eqSlidersArea.getWidth() - axisW;
//    //    int bandW = trackAreaWidth / kNumEQBands;
//    //    int x = e.getPosition().getX();
//    //    int b = (x - trackLeft) / bandW;
//    //    if (b >= 0 && b < kNumEQBands)
//    //    {
//    //        eqSelectedBand = b;
//    //        eqEditMode = true; // Auto select & enter edit mode
//    //        gainEditMode = fadeInEditMode = fadeOutEditMode = lowFreqEditMode = highFreqEditMode = false;
//    //        mouseDrag(e); // apply initial gain change
//    //        juce::AccessibilityHandler::postAnnouncement(
//    //            "EQ band " + eqBands[b].name + " selected.",
//    //            juce::AccessibilityHandler::AnnouncementPriority::high);
//    //    }
//    //}
//}

//void MainComponent::mouseDrag(const juce::MouseEvent& e)
//{
//    if (eqSlidersArea.contains(e.getPosition()) || eqEditMode)
//    {
//        int labelTopH = 18;
//        int labelBotH = 16;
//        int trackTop = eqSlidersArea.getY() + labelTopH;
//        int trackH = eqSlidersArea.getHeight() - labelTopH - labelBotH;
//        int y = e.getPosition().getY();
//        y = juce::jlimit(trackTop, trackTop + trackH, y);
//        float frac = (float)(y - trackTop) / (float)trackH;
//        double db = (0.5 - frac) * 24.0;
//        if (eqSelectedBand >= 0 && eqSelectedBand < kNumEQBands)
//        {
//            eqBands[eqSelectedBand].gainDB = juce::jlimit(-12.0, 12.0, db);
//            eqBands[eqSelectedBand].enabled = true; // auto enable when touched
//            updateEQCoefficients();
//            repaint();
//        }
//    }
//}

//==============================================================================
bool MainComponent::keyPressed(const juce::KeyPress& key, juce::Component*)
{
	char c = (char)std::tolower(key.getTextCharacter());
	bool ctrlDown = key.getModifiers().isCtrlDown();
	bool altDown = key.getModifiers().isAltDown();
	bool shiftDown = key.getModifiers().isShiftDown();
	int kc = key.getKeyCode();

	bool isCommand = false;

	if (kc == 'g' || kc == 'G' || kc == 'e' || kc == 'E' ||
		kc == 'q' || kc == 'Q' || kc == 'w' || kc == 'W' ||
		kc == 'l' || kc == 'L' || kc == 'h' || kc == 'H' ||
		kc == 'm' || kc == 'M' || kc == 's' || kc == 'S' ||
		kc == 'y' || kc == 'Y' || kc == 't' || kc == 'T')
	{
		isCommand = true;
	}

	if (checkIfOpenFile(isCommand, altDown))
		return true;

	// Digit scrub and effects shortcuts
	if (readerSource != nullptr || transportSource.getLengthInSeconds() > 0.0)
	{
		if (c >= '0' && c <= '9')
		{
			scrubToDigit(c - '0');
			return true;
		}
		else if (c == 'g')
		{
			toggleGainEditMode();
			return true;
		}
		else if (c == 't' && !ctrlDown && !altDown)
		{
			setSplitPoint();
			return true;
		}
		else if (c == 'y' && !ctrlDown && !altDown)
		{
			announceCurrentEffectsStatus();
			return true;
		}
		else if (c == 'e' && !ctrlDown && !altDown)
		{
			toggleEq();
			return true;
		}
		else if (c == 'i')
		{
			setCropStart();
			return true;
		}
		else if (c == 'o' && !ctrlDown)
		{
			setCropEnd();
			return true;
		}
		else if (c == 'c' && shiftDown)
		{
			applyCrop();
			return true;
		}

		if (c == 'l')
		{
			toggleLowShelf();
			return true;
		}
		else if (c == 'h' && !altDown)
		{
			toggleHighShelf();
			return true;
		}
		else if (c == 'q')
		{
			toggleFadeIn();
			return true;
		}
		else if (c == 'w')
		{
			toggleFadeOut();
			return true;
		}
		else if (c == 'm' && !ctrlDown)
		{
			toggleMidFade();
			return true;
		}
	}

	// Space toggles playback
	if (key == juce::KeyPress::spaceKey)
	{
		togglePlayback();
		return true;
	}

	double scrubAmount = ctrlDown ? 10.0 : 2.0;

	if (ctrlDown)
	{
		if (kc == 'z' || kc == 'Z')
		{
			undoAction();
			return true;
		}

		if (kc == 'y' || kc == 'Y')
		{
			redoAction();
			return true;
		}

		if (kc == 'o' || kc == 'O')
		{
			importAudioFile();
			return true;
		}

		if (kc == 's' || kc == 'S')
		{
			exportAudioFile();
			return true;
		}

		if (kc == 't' || kc == 'T')
		{
			cycleSplitMode();
			return true;
		}

		// Ctrl+L: low shelf frequency edit mode
		if (kc == 'l' || kc == 'L')
		{
			toggleLowShelfEdit();
			return true;
		}

		// Ctrl+E: EQ edit mode
		if (kc == 'e' || kc == 'E')
		{
			toggleEqEdit();
			return true;
		}

		// Ctrl+H: high shelf frequency edit mode
		if (kc == 'h' || kc == 'H')
		{
			toggleHighShelfEdit();
			return true;
		}

		// Ctrl+Q: fade-in duration edit mode
		if (kc == 'q' || kc == 'Q')
		{
			toggleFadeInEdit();
			return true;
		}

		// Ctrl+W: fade-out duration edit mode
		if (kc == 'w' || kc == 'W')
		{
			toggleFadeOutEdit();
			return true;
		}

		// Ctrl+M: mid-fade edit mode
		if (kc == 'm' || kc == 'M')
		{
			toggleMidFadeEdit();
			return true;
		}

		// Ctrl+Home: jump to start
		if (kc == juce::KeyPress::homeKey)
		{
			jumpToStart();
			return true;
		}

		// Ctrl+End: jump to end
		if (kc == juce::KeyPress::endKey)
		{
			jumpToEnd();
			return true;
		}
	}

	// EQ Edit Mode
	// Shift+Left/Right selects bands.
	// Up/Down adjusts gain; Ctrl+Up/Down adjusts Q.
	if (eqEditMode)
	{
		if (shiftDown && !ctrlDown &&
			(kc == juce::KeyPress::rightKey ||
				kc == juce::KeyPress::leftKey))
		{
			selectEQBand(
				kc == juce::KeyPress::rightKey ? 1 : -1
			);
			return true;
		}

		if (key == juce::KeyPress::spaceKey)
		{
			toggleSelectedEQBand();
			return true;
		}

		if (kc == juce::KeyPress::upKey ||
			kc == juce::KeyPress::downKey)
		{
			double direction =
				kc == juce::KeyPress::upKey ? 1.0 : -1.0;

			if (ctrlDown)
			{
				double step = shiftDown ? 0.5 : 0.1;
				adjustSelectedEQQ(direction * step);
			}
			else
			{
				double step = shiftDown ? 3.0 : 1.0;
				adjustSelectedEQGain(direction * step);
			}

			return true;
		}
	}

	// Mid-Fade Edit Mode
	if (midFadeEditMode)
	{
		if (kc == juce::KeyPress::upKey)
		{
			adjustMidFadeDuration(0.1);
			return true;
		}

		if (kc == juce::KeyPress::downKey)
		{
			adjustMidFadeDuration(-0.1);
			return true;
		}

		// Shift+Left/Right adjusts position
		if (shiftDown &&
			(kc == juce::KeyPress::rightKey ||
				kc == juce::KeyPress::leftKey))
		{
			double step = ctrlDown ? 1.0 : 0.1;
			double direction =
				kc == juce::KeyPress::rightKey ? 1.0 : -1.0;

			adjustMidFadePosition(direction * step);
			return true;
		}
	}

	// Left/Right scrubbing when Shift is not held
	if (!shiftDown)
	{
		if (kc == juce::KeyPress::rightKey)
		{
			scrubBy(scrubAmount);
			return true;
		}

		if (kc == juce::KeyPress::leftKey)
		{
			scrubBy(-scrubAmount);
			return true;
		}
	}

	// Up/Down editing modes:
	// fade in -> fade out -> low shelf -> high shelf -> gain
	if (fadeInEditMode)
	{
		if (kc == juce::KeyPress::upKey)
		{
			adjustFadeInDuration(0.1);
			return true;
		}

		if (kc == juce::KeyPress::downKey)
		{
			adjustFadeInDuration(-0.1);
			return true;
		}
	}
	else if (fadeOutEditMode)
	{
		if (kc == juce::KeyPress::upKey)
		{
			adjustFadeOutDuration(0.1);
			return true;
		}

		if (kc == juce::KeyPress::downKey)
		{
			adjustFadeOutDuration(-0.1);
			return true;
		}
	}
	else if (lowFreqEditMode)
	{
		if (kc == juce::KeyPress::upKey)
		{
			adjustLowShelfFrequency(50.0);
			return true;
		}

		if (kc == juce::KeyPress::downKey)
		{
			adjustLowShelfFrequency(-50.0);
			return true;
		}
	}
	else if (highFreqEditMode)
	{
		if (kc == juce::KeyPress::upKey)
		{
			adjustHighShelfFrequency(200.0);
			return true;
		}

		if (kc == juce::KeyPress::downKey)
		{
			adjustHighShelfFrequency(-200.0);
			return true;
		}
	}
	else if (gainEditMode)
	{
		if (kc == juce::KeyPress::upKey)
		{
			adjustGainBy(gainStep);
			return true;
		}

		if (kc == juce::KeyPress::downKey)
		{
			adjustGainBy(-gainStep);
			return true;
		}
	}

	// Alt+F / Alt+P / Alt+E / Alt+H opens menus
	if (altDown)
	{
		if (c == 'f')
		{
			openMenu(0);
			return true;
		}

		if (c == 'p')
		{
			openMenu(1);
			return true;
		}

		if (c == 'e')
		{
			openMenu(2);
			return true;
		}

		if (c == 'h' && !ctrlDown)
		{
			openMenu(3);
			return true;
		}
	}

	return false;
}
