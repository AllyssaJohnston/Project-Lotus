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
public:
    int   mNumRows = -1;
    int   mNumCols = -1;

    const int   mStartX     = 20;
    const int   mStartY     = 375;
    const int   mTileWidth  = 25;
    const int   mTileHeight = 25;
    const int   mSpacing    = 5;

    std::vector <Tile*> mvpTiles;

    Grid() { ; }

    void createGrid(const int numRows, const int numCols);

    void preTick();

    int getIndex(const int x, const int y) const;

    Tile* findTile(const TileCoords& tileCoords) const;

   

    void setMouseTile(const int mouseX, const int mouseY);

    void setMouseTileMode(const ECombatTileMode mode);

    Tile* getMouseTile() const;

    void resetTileColors();

    void resetAllTilesModes(const ECombatTileMode tileMode);

    bool isLegalCoords(const int row, const int col) const;

    void printGrid(const ScreenObject& screen) const;

    bool isSetUp() const;
};