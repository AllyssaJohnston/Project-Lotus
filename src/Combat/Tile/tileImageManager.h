#pragma once
#include "image.h"
#include "combatHelpers.h"

struct TileImageManager
{
    int mAttackTileIconRotation = -30;
    ImageObject mAttackTileIcon{ ImageObject()};
    ImageObject mDefenseTileIcon{ ImageObject() };
    ImageObject mHealthTileIcon{ ImageObject() };
    ImageObject mStunTileIcon{ ImageObject() };
    ImageObject mPoisonTileIcon{ ImageObject() };
    ImageObject mHideTileIcon{ ImageObject() };

    const int mTileWidth{ 25 };
    const int mTileHeight{ 25 };

    TileImageManager();

    void setUpAllTextures(SDL_Renderer* pRenderer);

    ImageObject* getTileIcon(const ECombatTileAttributeModifier attribute);
};