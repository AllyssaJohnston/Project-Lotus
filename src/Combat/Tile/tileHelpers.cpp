#include "tileHelpers.h"

bool isPlayableTile(const Tile& givenTile)
{
    switch (givenTile.getBehaviorType())
    {
    case ECombatTileBehaviorType_IMPASSABLE: return false;
    case ECombatTileBehaviorType_TELEPORTER:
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

bool isRowColInTiles(const std::vector<Tile*>& vpTiles, int row, int col)
{
    bool rowPresent = row == -1;
    bool colPresent = col == -1;

    for (Tile* pTile : vpTiles)
    {
        if (pTile->mRow == row)
        {
            rowPresent = true;
        }
        if (pTile->mCol == col)
        {
            colPresent = true;
        }

        if (rowPresent && colPresent)
        {
            return true;
        }
    }
    return rowPresent && colPresent;
}

Tile* goInDirection(const EDirection direction, const std::vector<Tile*>& vpTiles, const Tile& refTile)
{
    Tile* pBestTile = vpTiles[0];
    for (Tile* pTile : vpTiles)
    {
        switch (direction)
        {
        case EDirection_LEFT:
            if (pTile->mCol < pBestTile->mCol)
            {
                pBestTile = pTile;
            }
            else if (pTile->mCol == pBestTile->mCol && abs(pTile->mRow - refTile.mRow) < abs(pBestTile->mRow - refTile.mRow))
            {
                pBestTile = pTile;
            }
            break;
        case EDirection_RIGHT:
            if (pTile->mCol > pBestTile->mCol)
            {
                pBestTile = pTile;
            }
            else if (pTile->mCol == pBestTile->mCol && abs(pTile->mRow - refTile.mRow) < abs(pBestTile->mRow - refTile.mRow))
            {
                pBestTile = pTile;
            }
            break;
        case EDirection_UP:
            if (pTile->mRow < pBestTile->mRow)
            {
                pBestTile = pTile;
            }
            else if (pTile->mRow == pBestTile->mRow && abs(pTile->mCol - refTile.mCol) < abs(pBestTile->mCol - refTile.mCol))
            {
                pBestTile = pTile;
            }
            break;
        case EDirection_DOWN:
            if (pTile->mRow > pBestTile->mRow)
            {
                pBestTile = pTile;
            }
            else if (pTile->mRow == pBestTile->mRow && abs(pTile->mCol - refTile.mCol) < abs(pBestTile->mCol - refTile.mCol))
            {
                pBestTile = pTile;
            }
            break;
        default:
            SDL_assert(false);
            break;
        }
    }
    return pBestTile;
}