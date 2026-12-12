#pragma once
#include <SDL3/SDL.h>
#include "combatHelpers.h"
#include "styleManager.h"

struct TilePreset
{
    ECombatTileBehaviorType mType{ ECombatTileBehaviorType_INVALID };
    SDL_Color       mRegularColor{ SDL_Color() };

    TilePreset() { ; }
};

struct RegularTilePreset : public TilePreset { RegularTilePreset(); };
static RegularTilePreset gStaticRegularTilePreset;

struct ImpassableTilePreset : public TilePreset { ImpassableTilePreset(); };
static ImpassableTilePreset gStaticImpassibleTilePreset;