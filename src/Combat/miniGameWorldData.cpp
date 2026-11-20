#include "miniGameWorldData.h"

MiniGameWorldData::MiniGameWorldData(LevelManager& levelManager) : mLevelManager(levelManager) { ; }

MiniGameWorldData::~MiniGameWorldData()
{
    for (MiniGameWorld* pWorld : mvpMiniGameWorlds)
    {
        delete pWorld;
    }
    mvpMiniGameWorlds.clear();
    mpCheatLevelData = nullptr;
}

void MiniGameWorldData::resetStage() { mvpMiniGameWorlds[mCurWorldNumber]->mvpLevels[mCurLevelNumber]->mvpStages[mCurStageNumber]->resetStats(); }

void MiniGameWorldData::setNextLevel()
{
    mCurWorldNumber = mLevelManager.mpNextLevelData->mWorldNumber;
    mCurLevelNumber = mLevelManager.mpNextLevelData->mLevelNumber;
    mCurStageNumber = mLevelManager.mpNextLevelData->mStageNumber;
    if (mLevelManager.mpNextLevelData->mRestart)
    {
        resetStage();
    }
    mLevelManager.mpNextLevelData = nullptr;
}

const LevelData* MiniGameWorldData::getNextMiniGameRushLevelData() const
{
    int worldNum = mCurWorldNumber;
    int levelNum = mCurLevelNumber;
    int stageNum = mCurStageNumber;
    if (mCurStageNumber + 1 < (int)mvpMiniGameWorlds[mCurWorldNumber]->mvpLevels[mCurLevelNumber]->mvpStages.size())
    {
        // go to next stage
        stageNum++;
    }
    else if (mCurLevelNumber + 1 < (int)mvpMiniGameWorlds[mCurWorldNumber]->mvpLevels.size())
    {
        stageNum = 0;
        levelNum++;
    }
    else if (mCurWorldNumber + 1 < (int)mvpMiniGameWorlds.size())
    {
        stageNum = 0;
        levelNum = 0;
        worldNum++;
    }
    return &mvpMiniGameWorlds[worldNum]->mvpLevels[levelNum]->mvpStages[stageNum]->mLevelData;
}

const LevelData* MiniGameWorldData::getNextLevelData() const
{
    if (SettingsManager::miniGameRushMode)
    {
        return getNextMiniGameRushLevelData(); // next mini game level
    }
    else
    {
        return &mvpMiniGameWorlds[mCurWorldNumber]->mvpLevels[mCurLevelNumber]->mvpStages[mCurStageNumber]->mNextLevelData;  // follow level order
    }
}

bool MiniGameWorldData::onLastStage() const { return mCurStageNumber + 1 >= (int)mvpMiniGameWorlds[mCurWorldNumber]->mvpLevels[mCurLevelNumber]->mvpStages.size(); }

MiniGameLevel* MiniGameWorldData::getLevel() const { return mvpMiniGameWorlds[mCurWorldNumber]->mvpLevels[mCurLevelNumber]; }

MiniGameStage* MiniGameWorldData::getStage() const { return mvpMiniGameWorlds[mCurWorldNumber]->mvpLevels[mCurLevelNumber]->mvpStages[mCurStageNumber]; }