#pragma once
#include "worldHelpers.h"

struct LevelManager
{
    const LevelData* mpNextLevelData = nullptr;

    ~LevelManager();
};