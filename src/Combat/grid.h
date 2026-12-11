#pragma once
#include <vector>
#include <map>
#include <set>
#include <SDL3/SDL.h>
#include "Tile/tile.h"
#include "Tile/tileHelpers.h"
#include "Tile/TileImageManager.h"
#include "uiHelpers.h"
#include "gridHelpers.h"
#include "loggingManager.h"

enum EGridState
{
    EGridState_INVALID = -1,
    EGridState_NOT_SETUP,
    EGridState_TILES_CREATED,
    EGridState_SETUP_COMPLETE,
    EGridState_MAX
};

class Grid
{
public:
    int mNumRows{ -1 };
    int mNumCols{ -1 };

private:
    const int mChunkSize{ 3 };

    const int mStartX{ 20 };
    const int mStartY{ 375 };
    const int mTileWidth{  25 };
    const int mTileHeight{ 25 };
    const int mSpacing{ 5 };

    int mVirtVisRow{ 0 };
    int mVirtVisCol{ 0 };
    int mFirstVisRow{ 0 };
    int mFirstVisCol{ 0 };
    const int mMaxRowsOnScreen{ 16 }; // 15
    const int mMaxColsOnScreen{ 16 }; // 22
    int mLastVisRow{ mMaxRowsOnScreen };
    int mLastVisCol{ mMaxColsOnScreen };

    Tile* mpMouseTile{ nullptr }; // tile under mouse pointer
    EGridState mSetupState{ EGridState_NOT_SETUP };

    std::vector <Tile*> mvpTiles{};  // the actual 'grid' of tiles
    Tile* mpFocalPoint{ nullptr }; // middle tile that is printed

    // for each pattern, direction, and reference tile, there is a list of tiles
    std::map <PatternLookup, std::vector<Tile*>> mvTilePatternLookup{};

    int mNumChunks{ -1 };
    int mChunksInRow{ -1 };

public:
    ~Grid();

    void createGrid(const int numRows, const int numCols);

    void createPatternLookup(const std::set<Pattern>& vPatterns);

    void preTick();

    std::vector <Tile*> getAllTiles() const;

    Tile* getCenterChunkTile(int chunkIndex) const;

    int getNumChunks() const;

    Tile* findTile(const int row, const int col) const;

    Tile* useMouseInput(const int mouseX, const int mouseY);

    bool isLegalCoords(const int row, const int col) const;

    void setFocalPoint(Tile* pFocalTile);

    void printGrid(const ScreenObject& screen) const;

    bool isSetUp() const;

    bool withinPattern(const Tile& refTile, const Tile& givenTile, const Pattern& pattern, const EDirection direction) const;

    std::vector <Tile*> getPatternTiles(const Tile& refTile, const Pattern& pattern, const EDirection direction) const;

    void resetStats();

private:
    int getIndex(const int row, const int col) const;

    void resetTileColors();

    void resetAllTilesModes(const ECombatTileMode tileMode);

    void setPatternTiles(const Tile& givenTile, const Pattern& pattern, const EDirection direction);

    void setSquareTiles(const Tile& centerTile, const Pattern& pattern, const EDirection directions);

    void setCrossTiles(const Tile& centerTile, const Pattern& pattern, const EDirection directions);

    void setCheckerboardTiles(const Tile& centerTile, const Pattern& pattern, const EDirection directions);

    void setCircleTiles(const Tile& centerTile, const Pattern& pattern, const EDirection direction);
};