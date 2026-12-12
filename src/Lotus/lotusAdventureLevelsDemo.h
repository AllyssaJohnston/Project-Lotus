#pragma once
#include "globals.h"
#include "hitbox.h"
#include "helpers.h"
#include "uiBoxHelpers.h"
#include "Entities/platformPresets.h"
#include "Entities/platform.h"
#include "Entities/enemyPresets.h"
#include "Entities/enemy.h"
#include "Entities/collectiblePresets.h"
#include "Entities/collectible.h"
#include "worldData.h"
#include "world.h"
#include "miniGameWorldData.h"
#include "miniGameLevel.h"
#include "screen.h"

void createNames(Level* pCurLevel);

void createMiniGameNames(MiniGameStage* pCurStage);

#if DEMO != 0
void createLevels(WorldData& worldData, MiniGameWorldData& mgWorldData, ScreenObject& screen);
#endif

void createDemoLevels(WorldData& worldData, MiniGameWorldData& mgWorldData, ScreenObject& screen);