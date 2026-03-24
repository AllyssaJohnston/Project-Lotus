#pragma once
#include "grid.h"
#include "combatManager.h"
#include "worldHelpers.h"

struct MiniGameStage
{
    const int mStageNumber;

    Grid mGrid;
    CombatManager mCombatManager;


    MiniGameStage(const int stageNumber);

    void preTick();

    void resetStats();
};

struct MiniGameLevel
{
    const int mLevelNumber;

    std::vector<MiniGameStage*> mvpStages;

    // either mini game level or main game level
    LevelData mNextLevelData;

    MiniGameLevel(const int levelNumber, const LevelData nextLevelData);

    ~MiniGameLevel();
};

struct MiniGameWorld
{
   const int mWorldNumber;

    std::vector<MiniGameLevel*> mvpLevels;

    MiniGameWorld(const int worldNumber);

    ~MiniGameWorld();
};