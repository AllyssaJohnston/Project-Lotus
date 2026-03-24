#include "miniGameLevel.h"

MiniGameStage::MiniGameStage(const int stageNumber) : mStageNumber(stageNumber) { ; }

void MiniGameStage::preTick() { mGrid.preTick(); }

void MiniGameStage::resetStats() { mCombatManager.resetStats(); }

MiniGameLevel::MiniGameLevel(const int levelNumber, const LevelData nextLevelData) : mLevelNumber(levelNumber), mNextLevelData(nextLevelData) { ; }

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