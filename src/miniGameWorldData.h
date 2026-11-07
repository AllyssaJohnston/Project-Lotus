#pragma once
#include <vector>
#include "globals.h"
#include "miniGameLevel.h"
#include "worldHelpers.h"
#include "levelManager.h"
#include "settingsManager.h"

struct MiniGameWorldData
{
    std::vector <MiniGameWorld*>	mvpMiniGameWorlds = {};
    int                             mCurWorldNumber = 0;
    int								mCurLevelNumber = 0;
    int                             mCurStageNumber = 0;

    LevelData*                      mpCheatLevelData    = nullptr;
    LevelManager&                   mLevelManager;

    MiniGameWorldData(LevelManager& levelManager);
    ~MiniGameWorldData();

    void resetStage();

    void setNextLevel();

    const LevelData* getNextLevelData() const;

    bool onLastStage() const;

    MiniGameLevel* getLevel() const;
    MiniGameStage* getStage() const;

private:
    const LevelData* getNextMiniGameRushLevelData() const;
};