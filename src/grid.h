#pragma once
#include <vector>
#include <map>
#include <tuple>
#include "tile.h"
#include "tileHelpers.h"
#include "tileCoords.h"
#include "uiHelpers.h"

struct PatternLookup
{
    const Tile& mRefTile;
    const ECombatActionGridPattern mPatternType;
    const EDirection mDirection;
    const int mPatternSize;
    const int mPatternOut;

    PatternLookup(const Tile& refTile, const ECombatActionGridPattern patternType, const EDirection direction, const int patternSize, const int patternOut);

    bool operator== (const PatternLookup& other) const;

    bool operator!= (const PatternLookup& other) const;

    bool operator< (const PatternLookup& other) const;
};

// TODO make one grid for the whole game (20 by 20 or something). For each level, restrict which tiles are shown and adjust the tilePatternLookup to the list of shown tiles
class Grid
{
private:
    Tile* mpMouseTile = nullptr; // tile under mouse pointer
    bool mIsSetup = false;

    std::vector <Tile*> mvpTiles; // the actual 'grid' of tiles

    // for each pattern, direction, numTiles, numOut and reference tile, there is a list of tiles
    const int mMaxNumConsidered = 5;
    const int mMaxOutConsidered = 3;
    std::map <PatternLookup, std::vector<Tile*>> mvTilePatternLookup;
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
    void createPatternLookup();

    int getIndex(const int row, const int col) const;

    void resetTileColors();

    void resetAllTilesModes(const ECombatTileMode tileMode);

    void setPatternTiles(const Tile& givenTile, const ECombatActionGridPattern moveAttackType, const int num, const int out, const EDirection direction);

    void setSquareTiles(const Tile& centerTile, const int startOut, const int numOut, const EDirection directions);

    void setCrossTiles(const Tile& centerTile, const int startOut, const int numOut, const EDirection directions);

    void setCheckerboardTiles(const Tile& centerTile, const int startOut, const int numOut, const EDirection directions);
};