#include "miniGameWorldData.h"

MiniGameWorldData::~MiniGameWorldData()
{
    for (MiniGameWorld* pWorld : mvpMiniGameWorlds)
    {
        delete pWorld;
    }
    mpCheatLevelData = nullptr;
    mvpMiniGameWorlds.clear();
}

void MiniGameWorldData::resetStage() { mvpMiniGameWorlds[mCurWorldNumber]->mvpLevels[mCurLevelNumber]->mvpStages[mCurStageNumber]->resetStats(); }

void MiniGameWorldData::setNextLevel(const int worldNumber, const int levelNumber, const int stageNumber)
{
    mCurWorldNumber = worldNumber;
    mCurLevelNumber = levelNumber;
    mCurStageNumber = stageNumber;
    resetStage();
}

void MiniGameWorldData::goToNextLevel()
{

    if (mCurStageNumber + 1 < (int)mvpMiniGameWorlds[mCurWorldNumber]->mvpLevels[mCurLevelNumber]->mvpStages.size())
    {
        // go to next stage
        mCurStageNumber++;
    }
    else if (mCurLevelNumber + 1 < (int)mvpMiniGameWorlds[mCurWorldNumber]->mvpLevels.size())
    {
        mCurStageNumber = 0;
        mCurLevelNumber++;
    }
    else if (mCurWorldNumber + 1 < (int)mvpMiniGameWorlds.size())
    {
        mCurStageNumber = 0;
        mCurLevelNumber = 0;
        mCurWorldNumber++;
    }
    mvpMiniGameWorlds[mCurWorldNumber]->mvpLevels[mCurLevelNumber]->mvpStages[mCurStageNumber]->resetStats();
}

const LevelData* MiniGameWorldData::getNextLevelData() const { return &mvpMiniGameWorlds[mCurWorldNumber]->mvpLevels[mCurLevelNumber]->mvpStages[mCurStageNumber]->mNextLevelData; }

bool MiniGameWorldData::onLastStage() const { return mCurStageNumber + 1 >= mvpMiniGameWorlds[mCurWorldNumber]->mvpLevels[mCurLevelNumber]->mvpStages.size(); }

MiniGameLevel* MiniGameWorldData::getLevel() const { return mvpMiniGameWorlds[mCurWorldNumber]->mvpLevels[mCurLevelNumber]; }

MiniGameStage* MiniGameWorldData::getStage() const { return mvpMiniGameWorlds[mCurWorldNumber]->mvpLevels[mCurLevelNumber]->mvpStages[mCurStageNumber]; }