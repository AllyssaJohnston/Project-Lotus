#include "miniGameLevel.h"

MiniGameStage::MiniGameStage(const LevelData levelData, const LevelData nextLevelData) : mLevelData(levelData), mNextLevelData(nextLevelData) { ; }

void MiniGameStage::preTick() { mGrid.preTick(); }

void MiniGameStage::resetStats() 
{ 
    mGrid.resetStats();
    mCombatManager.resetStats(); 
}

MiniGameLevel::MiniGameLevel(const int levelNumber) : mLevelNumber(levelNumber) { ; }

MiniGameLevel::~MiniGameLevel() 
{ 
    for (MiniGameStage* pStage : mvpStages)
    {
        delete pStage;
    }
    mvpStages.clear();
}


MiniGameWorld::MiniGameWorld(const int worldNumber) : mWorldNumber(worldNumber) { ; }

MiniGameWorld::~MiniGameWorld() {

    for (MiniGameLevel* pLevel : mvpLevels)
    {
        delete pLevel;
    }
    mvpLevels.clear();
}