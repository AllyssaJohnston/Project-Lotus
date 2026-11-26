#include "tile.h"

Tile::Tile(const std::string name, int row, int col, const int chunk, const CoordsX1Y1WidthHeight coords, const TilePreset& preset)
    : mName(name), mType(preset.mType), mRow(row), mCol(col), mChunk(chunk), mRegularColor(preset.mRegularColor), 
    mCurColor(preset.mRegularColor), mHitbox(coords) { ; }

void Tile::preTick() { mLastFrameMode = mCurMode; }

void Tile::setMode(const ECombatTileMode newMode) { mCurMode = newMode; }

ECombatTileMode Tile::getLastFrameMode() const { return mLastFrameMode; }

ECombatTileMode Tile::getMode() const { return mCurMode; }

void Tile::setType(const TilePreset& preset)
{
    mRegularColor = preset.mRegularColor;
    mCurColor = preset.mRegularColor;
    mType = preset.mType;
}

void Tile::setType(const ECombatTileType type, const SDL_Color& regularColor)
{
    mRegularColor = regularColor;
    mCurColor = regularColor;
    mType = type;
}

ECombatTileType Tile::getType() const { return mType; }

void Tile::setCurColor(const SDL_Color& newColor) { mCurColor = newColor; }

void Tile::resetCurColor() { mCurColor = mRegularColor; }

bool Tile::operator==(const Tile& other) const { return mRow == other.mRow && mCol == other.mCol; }

bool Tile::operator!=(const Tile& other) const { return !(*this == other); }
