#include "tileImageManager.h"

TileImageManager::TileImageManager()
{
    mAttackTileIcon.setupImageObject(   "UIElements/swordUI.bmp",       mTileWidth, mTileHeight, EImageRendering_GET_BEST_IMAGE_RATIO);
    mDefenseTileIcon.setupImageObject(  "UIElements/shield.bmp",        mTileWidth, mTileHeight, EImageRendering_GET_BEST_IMAGE_RATIO);
    mHealthTileIcon.setupImageObject(   "UIElements/heart.bmp",         mTileWidth, mTileHeight, EImageRendering_GET_BEST_IMAGE_RATIO);
    mStunTileIcon.setupImageObject(     "UIElements/LightningBolt.bmp", mTileWidth, mTileHeight, EImageRendering_GET_BEST_IMAGE_RATIO);
    mPoisonTileIcon.setupImageObject(   "UIElements/corruption.bmp",    mTileWidth, mTileHeight, EImageRendering_GET_BEST_IMAGE_RATIO);
    mHideTileIcon.setupImageObject(     "UIElements/targetUI.bmp",      mTileWidth, mTileHeight, EImageRendering_GET_BEST_IMAGE_RATIO);
}

void TileImageManager::setUpAllTextures(SDL_Renderer* pRenderer)
{
    mAttackTileIcon.setUpTexture(pRenderer);
    mDefenseTileIcon.setUpTexture(pRenderer);
    mHealthTileIcon.setUpTexture(pRenderer);
    mStunTileIcon.setUpTexture(pRenderer);
    mPoisonTileIcon.setUpTexture(pRenderer);
    mHideTileIcon.setUpTexture(pRenderer);
}

ImageObject* TileImageManager::getTileIcon(const ECombatTileAttributeModifier attribute)
{
    switch (attribute)
    {
    case ECombatTileAttributeModifier_NONE:     return nullptr;
    case ECombatTileAttributeModifier_ATTACK:   return &mAttackTileIcon;
    case ECombatTileAttributeModifier_DEFENSE:  return &mDefenseTileIcon;
    case ECombatTileAttributeModifier_HEALTH:   return &mHealthTileIcon;
    case ECombatTileAttributeModifier_STUN:     return &mStunTileIcon;
    case ECombatTileAttributeModifier_POISON:   return &mPoisonTileIcon;
    case ECombatTileAttributeModifier_HIDE:     return &mHideTileIcon;
    default:
        SDL_assert(false);
        break;
    }
    return nullptr;
}