#include "tileHelpers.h"

std::string getTileDescription(const Tile& tile)
{
    const std::string elem      = tile.getElementType() == ECombatTileElementModifier_NONE ? "" : getTileElementDescription(tile) + " ";
    const std::string behavior  = tile.getBehaviorType() == ECombatTileBehaviorType_NORMAL ? "" : getTileBehaviorTypeDescription(tile) + " ";
    const std::string attrib    = tile.getAttributeModifier() == ECombatTileAttributeModifier_NONE ? "" : getTileAttributeDescription(tile);
    std::string full = elem + behavior + attrib;
    trim(full);
    return full;
}

std::string getTileElementDescription(const Tile& tile)
{
    switch (tile.getElementType())
    {
    case ECombatTileElementModifier_NONE:   return "Bare";
    case ECombatTileElementModifier_EARTH:  return "Earth";
    case ECombatTileElementModifier_FIRE:   return "Fire";
    case ECombatTileElementModifier_WATER:  return "Water";
    case ECombatTileElementModifier_AIR:    return "Air";
    case ECombatTileElementModifier_LIGHT:  return "Light";
    case ECombatTileElementModifier_DARK:   return "Dark";
    default:
        SDL_assert(false);
        return "Invalid";
    }
}

std::string getTileBehaviorTypeDescription(const Tile& tile)
{
    switch (tile.getBehaviorType())
    {
    case ECombatTileBehaviorType_NORMAL:        return "Normal";
    case ECombatTileBehaviorType_IMPASSABLE:    return "Impassible";
    case ECombatTileBehaviorType_BURNING:       return "Burning";
    case ECombatTileBehaviorType_ICY:           return "Icy";
    case ECombatTileBehaviorType_GUSTY:         return "Gusty";
    case ECombatTileBehaviorType_GLOWING:       return "Glowing";
    case ECombatTileBehaviorType_TELEPORTER:    return "Teleporter";
    default:
        SDL_assert(false);
        return "Invalid";
    }
}

std::string getTileAttributeDescription(const Tile& tile)
{
    switch (tile.getAttributeModifier())
    {
    case ECombatTileAttributeModifier_NONE:     return "None";
    case ECombatTileAttributeModifier_ATTACK:   return "Aggressive";
    case ECombatTileAttributeModifier_DEFENSE:  return "Defensive";
    case ECombatTileAttributeModifier_HEALTH:   return "Hearty";
    case ECombatTileAttributeModifier_HIDE:     return "Hidden";
    case ECombatTileAttributeModifier_POISON:   return "Poisoning";
    case ECombatTileAttributeModifier_STUN:     return "Stunning";
    default:
        SDL_assert(false);
        return "Invalid";
    }
}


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