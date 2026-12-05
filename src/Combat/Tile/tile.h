#pragma once
#include <SDL3/SDL.h>
#include <string>
#include "hitbox.h"
#include "tilePresets.h"
#include "combatHelpers.h"

class Tile
{
private:
    SDL_Color mRegularColor;
    ECombatTileMode mLastFrameMode{                 ECombatTileMode_NOT_SELECTED };
    ECombatTileMode mCurMode{                       ECombatTileMode_NOT_SELECTED };
    ECombatTileBehaviorType mBehaviorType;
    ECombatTileElementModifier mElementType{        ECombatTileElementModifier_NONE };
    ECombatTileAttributeModifier mAttributeType{    ECombatTileAttributeModifier_NONE };

public:
    const std::string       mName;
   
    const int               mRow;
    const int               mCol;
    const int               mChunk;
    Hitbox                  mHitbox;

    SDL_Color               mCurColor;

    Tile(const std::string name, const int row, const int col, const int chunk, const CoordsX1Y1WidthHeight coords);

    void preTick();

    void setMode(const ECombatTileMode newMode);
    ECombatTileMode getLastFrameMode() const;
    ECombatTileMode getMode() const;

    void setBehaviorType(const TilePreset& preset);
    ECombatTileBehaviorType getBehaviorType() const;

    void setElementType(const ECombatTileElementModifier elemType);
    ECombatTileElementModifier getElementType() const;

    void setAttributeModifier(const ECombatTileAttributeModifier attributeModif);
    ECombatTileAttributeModifier getAttributeModifier() const;


    void setCurColor(const SDL_Color& newColor);
    void resetCurColor();

    bool operator==(const Tile& other) const;
    bool operator!=(const Tile& other) const;
};