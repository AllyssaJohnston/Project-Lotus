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

std::vector <Tile*> Grid::getAllTiles() const { return mvpTiles; }

int Grid::getIndex(const int x, const int y) const { return (x * mNumCols) + y; }

Tile* Grid::findTile(const TileCoords& tileCoords) const { return findTile(tileCoords.mRow, tileCoords.mCol); }

Tile* Grid::findTile(const int row, const int col) const
{
    if (isLegalCoords(row, col))
    {
        return mvpTiles[getIndex(row, col)];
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

Tile* Grid::useMouseInput(const int mouseX, const int mouseY)
{
    if (mpMouseTile)
    {
        mpMouseTile->setMode(ECombatTileMode_NOT_SELECTED);
    }
    int row = (mouseY - mStartY) / (mTileHeight + mSpacing);
    int col = (mouseX - mStartX) / (mTileWidth + mSpacing);
    if (isLegalCoords(row, col))
    {
        mpMouseTile = mvpTiles[getIndex(row, col)];
    }
    else
    {
        mpMouseTile = nullptr;
    }
    return mpMouseTile;
}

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