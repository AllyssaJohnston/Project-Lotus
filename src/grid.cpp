#include "grid.h"

PatternLookup::PatternLookup(const Tile& refTile, const ECombatActionGridPattern patternType, const EDirection direction, const int patternSize, const int patternOut) 
    : mRefTile(refTile), mPatternType(patternType), 
    mDirection(     patternType == ECombatActionGridPattern_WHOLE_GRID ? EDirection_ALL : direction),
    mPatternSize(   patternType == ECombatActionGridPattern_WHOLE_GRID ? 0              : patternSize),
    mPatternOut(    patternType == ECombatActionGridPattern_WHOLE_GRID ? 0              : patternOut)  { ; }

bool PatternLookup::operator== (const PatternLookup& other) const
{
    return &mRefTile == &other.mRefTile && mPatternType == other.mPatternType 
        && mPatternSize == other.mPatternSize 
        && mPatternOut == other.mPatternOut 
        && mDirection == other.mDirection;
}

bool PatternLookup::operator!= (const PatternLookup& other) const { return !(*this == other); }

bool PatternLookup::operator< (const PatternLookup& other) const
{
    if (mRefTile.mRow == other.mRefTile.mRow)
    {
        if (mRefTile.mCol == other.mRefTile.mCol)
        {
            if (mPatternType == other.mPatternType)
            {
                if (mDirection == other.mDirection)
                {
                    if (mPatternSize == other.mPatternSize)
                    {
                        return mPatternOut < other.mPatternOut;
                    }
                    return mPatternSize < other.mPatternSize;
                }
                return mDirection < other.mDirection;
            }
            return mPatternType < other.mPatternType;
        }
        return mRefTile.mCol < other.mRefTile.mCol;
    }
    return mRefTile.mRow < other.mRefTile.mRow;
}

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
    createPatternLookup();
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

void Grid::createPatternLookup()
{
    for (Tile* pTile : mvpTiles)
    {
        for (int pattern = (int)ECombatActionGridPattern_NONE + 1; pattern < ECombatActionGridPattern_MAX; pattern++)
        {
            if (pattern == (int)ECombatActionGridPattern_WHOLE_GRID)
            {
                setPatternTiles(*pTile, ECombatActionGridPattern_WHOLE_GRID, 0, 0, EDirection_ALL);
            }
            else
            {
                for (int num = 1; num <= mMaxNumConsidered; num++)
                {
                    for (int out = 0; out <= mMaxOutConsidered; out++)
                    {
                        setPatternTiles(*pTile, ECombatActionGridPattern(pattern), num, out, EDirection_ALL);
                        setPatternTiles(*pTile, ECombatActionGridPattern(pattern), num, out, EDirection_LEFT);
                        setPatternTiles(*pTile, ECombatActionGridPattern(pattern), num, out, EDirection_RIGHT);
                        setPatternTiles(*pTile, ECombatActionGridPattern(pattern), num, out, EDirection_UP);
                        setPatternTiles(*pTile, ECombatActionGridPattern(pattern), num, out, EDirection_DOWN);
                    }
                }
            }
            
        }
    }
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