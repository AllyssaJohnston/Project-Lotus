#pragma once
#include <SDL3/SDL.h>
#include <vector>
#include "helpers.h"
#include "worldHelpers.h"


struct GameStateManagerData
{
    EGameState				    mCurStateEnum = EGameState_INVALID;
    EGameState				    mLastFrameStateEnum = EGameState_INVALID;
    bool                        mRunGame = true;
};

class GameStateData
{
public:
    EGameState mNextGameState = EGameState_INVALID;
    bool mCleanNextState = false;
private:
    const LevelData* mpNextLevelData = nullptr;

public:
    void setNextLevelData(const LevelData* pNextLevelData);

    void resetNextLevelData();

    const LevelData* getNextLevelData();
};