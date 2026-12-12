#pragma once
#include "Tile/tile.h"
#include "Tile/tileHelpers.h"

struct PatternLookup
{
    const Tile& mRefTile;
    const Pattern mPattern;
    const EDirection mDirection;

    PatternLookup(const Tile& refTile, const Pattern& pattern, const EDirection direction);

    bool operator== (const PatternLookup& other) const;

    bool operator!= (const PatternLookup& other) const;

    bool operator< (const PatternLookup& other) const;
};