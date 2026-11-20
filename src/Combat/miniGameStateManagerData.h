#pragma once
#include "miniGameStateHelpers.h"
#include "miniGameStateData.h"

struct MiniGameStateManagerData
{
    EMiniGameState      mLastFrameStateEnum = EMiniGameState_INVALID;
    EMiniGameState	    mCurStateEnum       = EMiniGameState_PLAYER_WAIT_FOR_MOVE_INPUT;
    MiniGameStateData   mStateData          = MiniGameStateData();
    std::stack<std::pair<EMiniGameState, MiniGameStateData>> msPreviousStateDatas = {};
    std::stack<std::vector<FullCharacterSnapshot>> msvPreTickCharacters = {};
    std::stack<int> msRoundNum = {};
    int mTicksSinceUndo{ 0 };
};