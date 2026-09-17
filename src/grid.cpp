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
    mvpTiles.clear();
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
    mSetupState = EGridState_TILES_CREATED;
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

void Grid::createPatternLookup(const std::set<Pattern>& vPatterns)
{
    if (mSetupState == EGridState_SETUP_COMPLETE)
    {
        return;
    }
    SDL_assert(mSetupState == EGridState_TILES_CREATED);
    mvTilePatternLookup.clear();
    for (Tile* pTile : mvpTiles)
    {
        setPatternTiles(*pTile, ECombatActionGridPattern_WHOLE_GRID, 0, 0, EDirection_ALL);
        for (const Pattern& pattern : vPatterns)
        {
            if (pattern.mPatternType == ECombatActionGridPattern_WHOLE_GRID)
            {
                continue;
            }
            setPatternTiles(*pTile, ECombatActionGridPattern(pattern.mPatternType), pattern.mPatternSize, pattern.mPatternOut, EDirection_ALL);
            setPatternTiles(*pTile, ECombatActionGridPattern(pattern.mPatternType), pattern.mPatternSize, pattern.mPatternOut, EDirection_LEFT);
            setPatternTiles(*pTile, ECombatActionGridPattern(pattern.mPatternType), pattern.mPatternSize, pattern.mPatternOut, EDirection_RIGHT);
            setPatternTiles(*pTile, ECombatActionGridPattern(pattern.mPatternType), pattern.mPatternSize, pattern.mPatternOut, EDirection_UP);
            setPatternTiles(*pTile, ECombatActionGridPattern(pattern.mPatternType), pattern.mPatternSize, pattern.mPatternOut, EDirection_DOWN);
        }
    }
    mSetupState = EGridState_SETUP_COMPLETE;
}

void Grid::setPatternTiles(const Tile& refTile, const ECombatActionGridPattern patternType, const int num, const int out, const EDirection direction)
{
    switch (patternType)
    {
    case ECombatActionGridPattern_CROSS:        setCrossTiles(refTile, out, num, direction);                                               break;
    case ECombatActionGridPattern_SQUARE:       setSquareTiles(refTile, out, num, direction);                                              break;
    case ECombatActionGridPattern_CHECKERBOARD: setCheckerboardTiles(refTile, out, num, direction);                                        break;
    case ECombatActionGridPattern_WHOLE_GRID:   mvTilePatternLookup[PatternLookup(refTile, patternType, EDirection_ALL, 0, 0)] = mvpTiles; break;
    default:
        SDL_assert(false);
        break;
    }
}

void Grid::setSquareTiles(const Tile& centerTile, const int startOut, const int squareSize, const EDirection direction)
{
    std::vector <Tile*> vpTileList;
    // assume direction is all
    int rowStart = -squareSize - startOut;
    int rowEnd = squareSize + startOut;
    int colStart = -squareSize - startOut;
    int colEnd = squareSize + startOut;

    // narrow down if needed
    switch (direction)
    {
    case EDirection_LEFT:
        colEnd = startOut - 1;
        break;
    case EDirection_RIGHT:
        colStart = startOut + 1;
        break;
    case EDirection_UP:
        rowEnd = startOut - 1;
        break;
    case EDirection_DOWN:
        rowStart = startOut + 1;
        break;
    }

    for (int rowI = rowStart; rowI <= rowEnd; rowI++)
    {
        for (int colI = colStart; colI <= colEnd; colI++)
        {
            if (std::abs(rowI) <= startOut && std::abs(colI) <= startOut)
            {
                continue;
            }
            Tile* pTile = findTile(rowI + centerTile.mRow, colI + centerTile.mCol);
            if (pTile != nullptr)
            {
                vpTileList.push_back(pTile);
            }
        }
    }
    mvTilePatternLookup[PatternLookup(centerTile, ECombatActionGridPattern_SQUARE, direction, squareSize, startOut)] = vpTileList;
}

void Grid::setCrossTiles(const Tile& centerTile, const int startOut, const int squareSize, const EDirection direction)
{
    const int& curRow = centerTile.mRow;
    const int& curCol = centerTile.mCol;
    std::vector <Tile*> vpTileList;

    if (direction == EDirection_UP || direction == EDirection_ALL)
    {
        for (int i = startOut + 1; i <= startOut + squareSize; i++)
        {
            Tile* pTile = findTile(curRow - i, curCol);
            if (pTile != nullptr)
            {
                vpTileList.push_back(pTile);
            }
        }
    }
    if (direction == EDirection_LEFT || direction == EDirection_ALL)
    {
        for (int i = startOut + 1; i <= startOut + squareSize; i++)
        {
            Tile* pTile = findTile(curRow, curCol - i);
            if (pTile != nullptr)
            {
                vpTileList.push_back(pTile);
            }
        }
    }
    if (direction == EDirection_RIGHT || direction == EDirection_ALL)
    {
        for (int i = startOut + 1; i <= startOut + squareSize; i++)
        {
            Tile* pTile = findTile(curRow, curCol + i);
            if (pTile != nullptr)
            {
                vpTileList.push_back(pTile);
            }
        }
    }
    if (direction == EDirection_DOWN || direction == EDirection_ALL)
    {
        for (int i = startOut + 1; i <= startOut + squareSize; i++)
        {
            Tile* pTile = findTile(curRow + i, curCol);
            if (pTile != nullptr)
            {
                vpTileList.push_back(pTile);
            }
        }
    }
    mvTilePatternLookup[PatternLookup(centerTile, ECombatActionGridPattern_CROSS, direction, squareSize, startOut)] = vpTileList;
}

void Grid::setCheckerboardTiles(const Tile& centerTile, const int startOut, const int squareSize, const EDirection direction)
{
    const int& curRow = centerTile.mRow;
    const int& curCol = centerTile.mCol;
    std::vector <Tile*> vpTileList;

    int rowStart = -squareSize;
    int rowEnd = squareSize;
    int colStart = -squareSize;
    int colEnd = squareSize;

    switch (direction)
    {
    case EDirection_LEFT:
        colEnd = startOut - 1;
        break;
    case EDirection_RIGHT:
        colStart = startOut + 1;
        break;
    case EDirection_UP:
        rowEnd = startOut - 1;
        break;
    case EDirection_DOWN:
        rowStart = startOut + 1;
        break;
    }

    for (int rowI = rowStart; rowI <= rowEnd; rowI++)
    {
        for (int colI = colStart; colI <= colEnd; colI++)
        {
            if ((std::abs(rowI) < startOut && std::abs(colI) < startOut) || std::abs(rowI % 2) == std::abs(colI % 2))
            {
                continue;
            }
            Tile* pTile = findTile(rowI + curRow, colI + curCol);
            if (pTile != nullptr)
            {
                vpTileList.push_back(pTile);
            }
        }
    }
    mvTilePatternLookup[PatternLookup(centerTile, ECombatActionGridPattern_CHECKERBOARD, direction, squareSize, startOut)] = vpTileList;
}

bool Grid::withinPattern(const Tile& refTile, const Tile& givenTile, const ECombatActionGridPattern patternType, const int num, const int out, const EDirection direction) const
{
    std::map<PatternLookup, std::vector<Tile*>>::const_iterator patternIt = mvTilePatternLookup.find(PatternLookup(refTile, patternType, direction, num, out));
    SDL_assert(patternIt != mvTilePatternLookup.end());
    const std::vector<Tile*>& vpTiles = patternIt->second;
    std::vector<Tile*>::const_iterator tileIt = std::find(vpTiles.cbegin(), vpTiles.cend(), &givenTile);
    return tileIt != vpTiles.end(); // when tile iter is not at the end, tile has been found
}

std::vector <Tile*> Grid::getPatternTiles(const Tile& refTile, const ECombatActionGridPattern patternType, const int num, const int out, const EDirection direction) const
{
    return mvTilePatternLookup.find(PatternLookup(refTile, patternType, direction, num, out))->second;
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

EGridState Grid::isSetUp() const { return mSetupState; }