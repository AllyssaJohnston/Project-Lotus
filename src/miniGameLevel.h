#pragma once
#include "grid.h"
#include "combatManager.h"
#include "worldHelpers.h"

struct MiniGameStage
{
    Grid mGrid{ Grid() };
    CombatManager mCombatManager{ CombatManager() };

    const LevelData mLevelData;
    // either mini game level or main game level
    const LevelData mNextLevelData;

    MiniGameStage(const LevelData levelData, const LevelData nextLevelData);

    void preTick();

    void resetStats();
};

struct MiniGameLevel
{
    const int mLevelNumber;

    std::vector<MiniGameStage*> mvpStages{};

    MiniGameLevel(const int levelNumber);

    ~MiniGameLevel();
};

struct MiniGameWorld
{
    const int mWorldNumber;

    std::vector<MiniGameLevel*> mvpLevels{};

    MiniGameWorld(const int worldNumber);

    ~MiniGameWorld();
};