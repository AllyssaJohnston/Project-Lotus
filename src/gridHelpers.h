#pragma once
#include "tile.h"
#include "tileHelpers.h"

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