#pragma once
#include "tile.h"
#include "tileHelpers.h"
#include "tileCoords.h"
#include "uiHelpers.h"

class Grid
{
private:
    Tile* mpMouseTile = nullptr; // tile under mouse pointer
    bool mIsSetup = false;

    std::vector <Tile*> mvpTiles;
public:
    int   mNumRows = -1;
    int   mNumCols = -1;

    const int   mStartX     = 20;
    const int   mStartY     = 375;
    const int   mTileWidth  = 25;
    const int   mTileHeight = 25;
    const int   mSpacing    = 5;

    Grid() { ; }

    void createGrid(const int numRows, const int numCols);

    void preTick();

    std::vector <Tile*> getAllTiles() const;

    Tile* findTile(const int row, const int col) const;
    Tile* findTile(const TileCoords& tileCoords) const;

    Tile* useMouseInput(const int mouseX, const int mouseY);

    bool isLegalCoords(const int row, const int col) const;

    void printGrid(const ScreenObject& screen) const;

    bool isSetUp() const;

private:
    int getIndex(const int row, const int col) const;

    void resetTileColors();

    void resetAllTilesModes(const ECombatTileMode tileMode);
};