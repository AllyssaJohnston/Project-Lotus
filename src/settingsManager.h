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

	static EKeyboardInput resetLevel;
	static EKeyboardInput resetCheckpoint;

	static EKeyboardInput shootProjectileHorizontal;
	static EKeyboardInput shootProjectileVertical;

	static EKeyboardInput slash;

	// text scale
	static float lastTextScale;
	static float textScale;

	// DEBUGGING Tools
	static bool singleSteppingMode;
	static bool frameStepInputRequest;
	static bool miniGameRushMode; // go between mini game levels
};