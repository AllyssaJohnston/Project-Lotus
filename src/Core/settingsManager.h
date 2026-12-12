#pragma once
#include <vector>
#include "helpers.h"
#include "keyboard.h"

struct SettingsManager
{
	// keyboard mappings
	static std::vector <EKeyboardInput> vLeftKeys;
	static std::vector <EKeyboardInput> vUpKeys;
	static std::vector <EKeyboardInput> vRightKeys;

	static const EKeyboardInput mainMenu = EKeyboardInput_ESC;
	static EKeyboardInput resetLevel;
	static EKeyboardInput resetCheckpoint;

	static EKeyboardInput shootProjectileHorizontal;
	static EKeyboardInput shootProjectileVertical;

	static EKeyboardInput slash;

	// cheat keyboard mappings
	static const EKeyboardInput switchTo2XTextScale		= EKeyboardInput_3;
	static const EKeyboardInput switchToNormalTextScale = EKeyboardInput_4;
	static const EKeyboardInput skipLevel				= EKeyboardInput_P;
	static const EKeyboardInput toggleRushMode			= EKeyboardInput_M;
	static const EKeyboardInput toggleVisionMode		= EKeyboardInput_V;
	static const EKeyboardInput toggleAudioMute			= EKeyboardInput_U;

	// text scale
	static float lastTextScale;
	static float textScale;

	// DEBUGGING Tools
	static bool singleSteppingMode;
	static bool frameStepInputRequest;
	static bool miniGameRushMode; // go between mini game levels
	static bool miniGamePlayerVisionMode;
	static bool audioMute;
};