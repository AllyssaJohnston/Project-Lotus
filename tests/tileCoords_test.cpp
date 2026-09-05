#include <gtest/gtest.h>
#include "tileCoords.h"

TEST(TileCoords, StoresRowAndColumn)
{
	const TileCoords coords(3, 5);
	EXPECT_EQ(coords.mRow, 3);
	EXPECT_EQ(coords.mCol, 5);
}

TEST(TileCoords, DefaultSentinelValues)
{
	const TileCoords coords(-1, -1);
	EXPECT_EQ(coords.mRow, -1);
	EXPECT_EQ(coords.mCol, -1);
}
