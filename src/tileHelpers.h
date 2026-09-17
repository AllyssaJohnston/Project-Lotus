#pragma once
#include "helpers.h"
#include "tile.h"
#include "combatHelpers.h"

bool isPlayableTile(const Tile& gGivenTile);

float getDistanceBetweenTiles(const Tile& tile1, const Tile& tile2);

EDirection getDirectionBetweenTiles(const Tile& tile1, const Tile& tile2);