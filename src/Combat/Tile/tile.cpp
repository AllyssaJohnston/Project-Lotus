#include "tile.h"

Tile::Tile(const std::string name, int row, int col, const int chunk, const CoordsX1Y1WidthHeight coords)
    : mName(name), mBehaviorType(gStaticRegularTilePreset.mType), mRow(row), mCol(col), mChunk(chunk), mRegularColor(gStaticRegularTilePreset.mRegularColor),
    mCurColor(gStaticRegularTilePreset.mRegularColor), mHitbox(coords) { ; }

void Tile::preTick() { mLastFrameMode = mCurMode; }


void Tile::setMode(const ECombatTileMode newMode) { mCurMode = newMode; }

ECombatTileMode Tile::getLastFrameMode() const { return mLastFrameMode; }

ECombatTileMode Tile::getMode() const { return mCurMode; }


void Tile::setBehaviorType(const TilePreset& preset)
{
    mRegularColor   = preset.mRegularColor;
    mCurColor       = preset.mRegularColor;
    mBehaviorType   = preset.mType;
}

ECombatTileBehaviorType Tile::getBehaviorType() const { return mBehaviorType; }


void Tile::setElementType(const ECombatTileElementModifier elemType) { mElementType = elemType; }

ECombatTileElementModifier Tile::getElementType() const { return mElementType; }


void Tile::setAttributeModifier(const ECombatTileAttributeModifier attributeModif) { mAttributeType = attributeModif; }

ECombatTileAttributeModifier Tile::getAttributeModifier() const { return mAttributeType; }


void Tile::setCurColor(const SDL_Color& newColor) { mCurColor = newColor; }

void Tile::resetCurColor() { mCurColor = mRegularColor; }


bool Tile::operator==(const Tile& other) const { return mRow == other.mRow && mCol == other.mCol; }

bool Tile::operator!=(const Tile& other) const { return !(*this == other); }