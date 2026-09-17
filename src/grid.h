#pragma once
#include <vector>
#include <map>
#include <set>
#include <SDL3/SDL.h>
#include "tile.h"
#include "tileHelpers.h"
#include "uiHelpers.h"
#include "gridHelpers.h"

enum EGridState
{
    EGridState_INVALID = -1,
    EGridState_NOT_SETUP = 0,
    EGridState_TILES_CREATED = 1,
    EGridState_SETUP_COMPLETE = 2,
    EGridState_MAX
};

class Grid
{
private:
    Tile* mpMouseTile = nullptr; // tile under mouse pointer
    EGridState mSetupState = EGridState_NOT_SETUP;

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

    void createPatternLookup(const std::set<Pattern>& vPatterns);

    void preTick();

    std::vector <Tile*> getAllTiles() const;

    Tile* findTile(const int row, const int col) const;

    Tile* useMouseInput(const int mouseX, const int mouseY);

    bool isLegalCoords(const int row, const int col) const;

    void printGrid(const ScreenObject& screen) const;

    EGridState isSetUp() const;

    bool withinPattern(const Tile& refTile, const Tile& givenTile, const ECombatActionGridPattern patternType, const int num, const int out, const EDirection direction) const;

    std::vector <Tile*> getPatternTiles(const Tile& refTile, const ECombatActionGridPattern patternType, const int num, const int out, const EDirection direction) const;

private:
    int getIndex(const int row, const int col) const;

    void resetTileColors();

    void resetAllTilesModes(const ECombatTileMode tileMode);

    void setPatternTiles(const Tile& givenTile, const ECombatActionGridPattern patternType, const int num, const int out, const EDirection direction);

    void setSquareTiles(const Tile& centerTile, const int startOut, const int numOut, const EDirection directions);

    void setCrossTiles(const Tile& centerTile, const int startOut, const int numOut, const EDirection directions);

    void setCheckerboardTiles(const Tile& centerTile, const int startOut, const int numOut, const EDirection directions);
};