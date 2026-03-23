#pragma once
#include <vector>
#include "helpers.h"

struct SettingsManager
{
	// keyboard mappings
	std::vector <EKeyboardInput> leftKeys	= { EKeyboardInput_LEFT, EKeyboardInput_A };
	std::vector <EKeyboardInput> upKeys		= { EKeyboardInput_UP, EKeyboardInput_W, EKeyboardInput_SPACE_BAR };
	std::vector <EKeyboardInput> rightKeys	= { EKeyboardInput_RIGHT, EKeyboardInput_D};

	EKeyboardInput resetLevel      = EKeyboardInput_R;
	EKeyboardInput resetCheckpoint = EKeyboardInput_T;

	EKeyboardInput shootProjectileHorizontal = EKeyboardInput_J;
	EKeyboardInput shootProjectileVertical   = EKeyboardInput_K;

	EKeyboardInput slash                     = EKeyboardInput_L;

	// text scale
	float								mLastTextScale	= 1.0f;         
	float								mTextScale		= 1.0f;

	// DEBUGGING Tools
	bool							mSingleSteppingMode		= false;
	bool							mFrameStepInputRequest	= false;
};