#pragma once
#include "helpers.h"
#include "tile.h"
#include "combatHelpers.h"


std::string getTileDescription(const Tile& tile);

std::string getTileElementDescription(const Tile& tile);

std::string getTileBehaviorTypeDescription(const Tile& tile);

std::string getTileAttributeDescription(const Tile& tile);


bool isPlayableTile(const Tile& gGivenTile);

float getDistanceBetweenTiles(const Tile& tile1, const Tile& tile2);

float getDistanceBetweenTiles(const int row1, const int col1, const int row2, const int col2);

EDirection getDirectionBetweenTiles(const Tile& tile1, const Tile& tile2);

bool isRowColInTiles(const std::vector<Tile*>& vpTiles, int row, int col);