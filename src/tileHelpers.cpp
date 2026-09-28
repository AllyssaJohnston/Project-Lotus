#include "tileHelpers.h"

bool isPlayableTile(const Tile& givenTile)
{
    switch (givenTile.getType())
    {
    case ECombatTileType_IMPASSABLE: return false;
    case ECombatTileType_TELEPORTER:
        //TODO
        break;
    default: return true;
    }
    return false;
}

float getDistanceBetweenTiles(const Tile& tile1, const Tile& tile2)
{
    int distanceRow = abs(tile1.mRow - tile2.mRow);
    int distanceCol = abs(tile1.mCol - tile2.mCol);
    return (float)sqrt(pow(distanceRow, 2) + pow(distanceCol, 2));
}

float getDistanceBetweenTiles(const int row1, const int col1, const int row2, const int col2)
{
    int distanceRow = abs(row1 - row2);
    int distanceCol = abs(col1 - col2);
    return (float)sqrt(pow(distanceRow, 2) + pow(distanceCol, 2));
}

EDirection getDirectionBetweenTiles(const Tile& tile1, const Tile& tile2)
{
    if (tile1.mRow > tile2.mRow)
    {
        return EDirection_UP;
    }
    else if (tile1.mRow < tile2.mRow)
    {
        return EDirection_DOWN;
    }
    if (tile1.mCol > tile2.mCol)
    {
        return EDirection_LEFT;
    }
    else if (tile1.mCol < tile2.mCol)
    {
        return EDirection_RIGHT;
    }

    return EDirection_NONE;
}