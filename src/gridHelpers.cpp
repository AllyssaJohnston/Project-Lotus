#include "gridHelpers.h"

PatternLookup::PatternLookup(const Tile& refTile, const Pattern& pattern, const EDirection direction) : mRefTile(refTile), mPattern(pattern), 
        mDirection(pattern.mPatternType == ECombatActionGridPattern_WHOLE_GRID ? EDirection_ALL : direction) { ; }

bool PatternLookup::operator== (const PatternLookup& other) const { return &mRefTile == &other.mRefTile && mPattern == other.mPattern && mDirection == other.mDirection;  }

bool PatternLookup::operator!= (const PatternLookup& other) const { return !(*this == other); }

bool PatternLookup::operator< (const PatternLookup& other) const
{
    if (mRefTile.mRow == other.mRefTile.mRow)
    {
        if (mRefTile.mCol == other.mRefTile.mCol)
        {
            if (mPattern == other.mPattern)
            {
                return mDirection < other.mDirection;
            }
            return mPattern < other.mPattern;
        }
        return mRefTile.mCol < other.mRefTile.mCol;
    }
    return mRefTile.mRow < other.mRefTile.mRow;
}
