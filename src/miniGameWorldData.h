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

    bool                            mGoToNextLevel      = false;
    LevelData*                      mpCheatLevelData    = nullptr;
    LevelData*                      mpNextLevelData     = nullptr;

    ~MiniGameWorldData();

    void resetStage();

    void setNextLevel(const int worldNumber, const int levelNumber, const int stageNumber);

    void goToNextLevel();

    const LevelData* getNextLevelData() const;

    bool onLastStage() const;

    MiniGameLevel* getLevel() const;
    MiniGameStage* getStage() const;
};