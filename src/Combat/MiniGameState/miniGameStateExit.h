#pragma once
#include "miniGameState.h"

struct MiniGameExit : public MiniGameState { MiniGameExit(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager); };