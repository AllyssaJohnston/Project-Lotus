#pragma once
#include <vector>
#include "globals.h"
#include "miniGameLevel.h"
#include "worldHelpers.h"

struct MiniGameWorldData
{
    std::vector <MiniGameWorld*>	mvpMiniGameWorlds;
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

    void setNextLevel(const int worldNumber, const int levelNumber, const int stageNumber);

    void goToNextLevel();

    bool onLastStage() const;

    MiniGameLevel* getLevel() const;
    MiniGameStage* getStage() const;
};