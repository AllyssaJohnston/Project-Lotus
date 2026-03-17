#pragma once
#include <vector>
#include "globals.h"
#include "miniGameLevel.h"
#include "worldHelpers.h"

struct MiniGameWorldData
{
    std::vector <MiniGameWorld*>	mpMiniGameWorlds;
    int                             mCurWorldNumber = 0;
    int								mCurLevelNumber = 0;
    int                             mCurStageNumber = 0;

    int mCheatWorldNumber = -1;  //init in main
    int mCheatLevelNumber = -1;  //init in main
    int mCheatStageNumber = -1;  //init in main

    bool                            mGoToNextLevel = false;
    LevelData*                      mpNextLevelData = nullptr;

    ~MiniGameWorldData();

    void resetStage();

    void setNextLevel(int worldNumber, int levelNumber, int stageNumber);

    void goToNextLevel();

    bool onLastStage() const;

    MiniGameLevel* getLevel() const;
    MiniGameStage* getStage() const;
};