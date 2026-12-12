#include "worldHelpers.h"

CanGoToNextLevelResults::CanGoToNextLevelResults(LevelData* pNextLevelData) : mpNextLevelData(pNextLevelData) {  mCanGoToNextLevel = true; }

CanGoToNextLevelResults::~CanGoToNextLevelResults()
{
	mpNextLevelData = nullptr;
}

LevelInfo::LevelInfo(bool doubleJumpAllowed, bool throwProjectileAllowed, bool throwDownwardProjectileAllowed, bool slashAllowed, 
		bool mustKillAllEnemies)
{
	mDoubleJumpAllowed				= doubleJumpAllowed;
	mThrowProjectileAllowed			= throwProjectileAllowed;
	mThrowDownwardProjectileAllowed = throwDownwardProjectileAllowed;
	mSlashAllowed					= slashAllowed;
	mMustKillAllEnemies				= mustKillAllEnemies;
}

LevelData::LevelData(ELevelType type, int worldNumber, int levelNumber, int stageNumber, bool restart) : 
		mType(type), mWorldNumber(worldNumber), mLevelNumber(levelNumber), mStageNumber(stageNumber), mRestart(restart) { ; }

LevelData::LevelData(int worldNumber, int levelNumber) :  mWorldNumber(worldNumber), mLevelNumber(levelNumber) {  mType = ELevelType_PLATFORMING;  }

LevelData::LevelData(int worldNumber, int levelNumber, bool restart) : mWorldNumber(worldNumber), mLevelNumber(levelNumber), mRestart(restart) { mType = ELevelType_PLATFORMING; }

LevelData::LevelData(int worldNumber, int levelNumber, int stageNumber) : mWorldNumber(worldNumber), mLevelNumber(levelNumber), mStageNumber(stageNumber)
        { mType = ELevelType_MINI_GAME; }

LevelData::LevelData(int worldNumber, int levelNumber, int stageNumber, bool restart) : mWorldNumber(worldNumber), mLevelNumber(levelNumber), mStageNumber(stageNumber), mRestart(restart)
		{ mType = ELevelType_MINI_GAME; }