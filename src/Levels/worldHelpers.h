#pragma once
#include "hitbox.h"

struct LevelInfo
{
	bool mDoubleJumpAllowed                 = false;
	bool mThrowProjectileAllowed            = false;
	bool mThrowDownwardProjectileAllowed    = false;
	bool mSlashAllowed                      = false;
	bool mMustKillAllEnemies                = false;

	LevelInfo(bool doubleJumpAllowed, bool throwProjectileAllowed, bool throwDownwardProjectileAllowed, bool slashAllowed, bool mustKillAllEnemies);
};

enum ELevelType
{
    ELevelType_INVALID = -1,
    ELevelType_PLATFORMING,
    ELevelType_MINI_GAME,
    ELevelType_MAX
};

struct LevelData
{
    ELevelType mType = ELevelType_INVALID;
    int mWorldNumber = -1;
    int mLevelNumber = -1;
    int mStageNumber = -1;
    bool mRestart = true;

    LevelData(ELevelType type, int worldNumber, int levelNumber, int stageNumber, bool restart);

    // platforming
    LevelData(int worldNumber, int levelNumber);
    LevelData(int worldNumber, int levelNumber, bool restart);

    // mini game
    LevelData(int worldNumber, int levelNumber, int stageNumber);
    LevelData(int worldNumber, int levelNumber, int stageNumber, bool restart);
};

struct CanGoToNextLevelResults
{
    LevelData* mpNextLevelData = nullptr;
    bool mCanGoToNextLevel = false;

    CanGoToNextLevelResults() { ; }
    CanGoToNextLevelResults(LevelData* pNextLevelData);

    ~CanGoToNextLevelResults();
};