#pragma once
#include "worldHelpers.h"

struct LevelManager
{
    const LevelData* mpNextLevelData = nullptr;
    bool mResetNextLevel = false;
    ~LevelManager();
};