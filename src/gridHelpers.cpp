#include "gridHelpers.h"

PatternLookup::PatternLookup(const Tile& refTile, const ECombatActionGridPattern patternType, const EDirection direction, const int patternSize, const int patternOut)
    : mRefTile(refTile), mPatternType(patternType),
    mDirection(patternType == ECombatActionGridPattern_WHOLE_GRID ? EDirection_ALL : direction),
    mPatternSize(patternType == ECombatActionGridPattern_WHOLE_GRID ? 0 : patternSize),
    mPatternOut(patternType == ECombatActionGridPattern_WHOLE_GRID ? 0 : patternOut) {
    ;
}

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
