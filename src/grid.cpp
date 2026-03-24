#include "grid.h"

void Grid::preTick()
{
    for (Tile* pTile : mvpTiles)
    {
        pTile->preTick();
    }
    resetTileColors();
    resetAllTilesModes(ECombatTileMode_NOT_SELECTED);
}

int Grid::getIndex(const int x, const int y) const { return (x * mNumCols) + y; }

Tile* Grid::findTile(const TileCoords& tileCoords) const
{
    if (isLegalCoords(tileCoords.mRow, tileCoords.mCol))
    {
        return mvpTiles[getIndex(tileCoords.mRow, tileCoords.mCol)];
    }
    return nullptr;
}

void Grid::createGrid(const int numRows, const int numCols)
{
    mNumRows = numRows;
    mNumCols = numCols;
    int curY = mStartY;
    int curX = 0;
    RegularTilePreset preset = RegularTilePreset();
    for (int row = 0; row < mNumRows; row++)
    {
        curX = mStartX;
        for (int col = 0; col < mNumCols; col++)
        {
            mvpTiles.push_back(new Tile(createTileName(row, col), row, col, CoordsX1Y1WidthHeight(curX, curY, mTileWidth, mTileHeight), preset));
            curX += mTileWidth + mSpacing;
        }
        curY += mTileHeight + mSpacing;
    }
    mIsSetup = true;
}

void Grid::setMouseTile(const int mouseX, const int mouseY)
{
    int endX = mStartX + ((mTileWidth + mSpacing) * mNumCols);
    int endY = mStartY + ((mTileHeight + mSpacing) * mNumRows);
    if ((mouseX < mStartX) or (mouseX >= endX) || (mouseY < mStartY) or (mouseY >= endY))
    {
        // out of range
        mpMouseTile = nullptr;
        return;
    }

    int row = (mouseY - mStartY) / (mTileHeight + mSpacing);
    int col = (mouseX - mStartX) / (mTileWidth + mSpacing);

    mpMouseTile = mvpTiles[getIndex(row, col)];
}

void Grid::setMouseTileMode(const ECombatTileMode mode)
{
    if (mpMouseTile != nullptr)
    {
        mpMouseTile->setMode(mode);
    }
}

Tile* Grid::getMouseTile() const { return mpMouseTile; }

void Grid::resetTileColors()
{
    for (Tile* pTile : mvpTiles)
    {
        pTile->resetCurColor();
    }
}

void Grid::resetAllTilesModes(const ECombatTileMode tileMode)
{
    for (Tile* pTile : mvpTiles)
    {
        if (pTile->getLastFrameMode() == ECombatTileMode_SELECTED)
        {
            pTile->setMode(tileMode);
        }
    }
}

bool Grid::isLegalCoords(const int row, const int col) const { return (row >= 0 and row < mNumRows and col >= 0 and col < mNumCols); }

void Grid::printGrid(const ScreenObject& screen) const
{
    for (Tile* pCurTile : mvpTiles)
    {
        drawRect(pCurTile->mHitbox, pCurTile->mCurColor, screen);
    }
}

bool Grid::isSetUp() const { return mIsSetup; }