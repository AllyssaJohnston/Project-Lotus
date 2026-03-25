#include "miniGameLevel.h"

MiniGameStage::MiniGameStage(const int stageNumber, const LevelData nextLevelData) : mStageNumber(stageNumber), mNextLevelData(nextLevelData) { ; }

void MiniGameStage::preTick() { mGrid.preTick(); }

void MiniGameStage::resetStats() { mCombatManager.resetStats(); }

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