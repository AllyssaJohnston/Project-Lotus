#include "tilePresets.h"

RegularTilePreset::RegularTilePreset() : TilePreset()
{
    mType           = ECombatTileBehaviorType_NORMAL;
    mRegularColor   = StyleManager::oliveGreen;
}

ImpassableTilePreset::ImpassableTilePreset() : TilePreset()
{
    mType           = ECombatTileBehaviorType_IMPASSABLE;
    mRegularColor   = StyleManager::gray;
}