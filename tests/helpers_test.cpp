#include <gtest/gtest.h>
#include "helpers.h"

TEST(DirectionToString, NamedDirections)
{
	EXPECT_EQ(directionToString(EDirection_LEFT), "left");
	EXPECT_EQ(directionToString(EDirection_RIGHT), "right");
	EXPECT_EQ(directionToString(EDirection_UP), "up");
	EXPECT_EQ(directionToString(EDirection_DOWN), "down");
	EXPECT_EQ(directionToString(EDirection_NONE), "none");
}

TEST(DirectionToString, InvalidDirection)
{
	EXPECT_EQ(directionToString(EDirection_INVALID), "invalid");
	EXPECT_EQ(directionToString(EDirection_MAX), "invalid");
}

TEST(Tokenize, SplitsOnDelimiter)
{
	const std::vector<std::string> tokens = tokenize("a,b,c", ",");
	ASSERT_EQ(tokens.size(), 3u);
	EXPECT_EQ(tokens[0], "a");
	EXPECT_EQ(tokens[1], "b");
	EXPECT_EQ(tokens[2], "c");
}

TEST(Tokenize, NoDelimiterReturnsWholeString)
{
	const std::vector<std::string> tokens = tokenize("hello", ",");
	ASSERT_EQ(tokens.size(), 1u);
	EXPECT_EQ(tokens[0], "hello");
}

TEST(Tokenize, EmptyInput)
{
	const std::vector<std::string> tokens = tokenize("", ",");
	EXPECT_TRUE(tokens.empty());
}

TEST(DegreesToImageRotationDegrees, WrapsNegativeResults)
{
	EXPECT_FLOAT_EQ(degreesToImageRotationDegrees(0, 90), 270.0f);
	EXPECT_FLOAT_EQ(degreesToImageRotationDegrees(90, 90), 0.0f);
	EXPECT_FLOAT_EQ(degreesToImageRotationDegrees(0, 0), 0.0f);
}

TEST(IsWaitForInput, WaitStates)
{
	EXPECT_TRUE(isWaitForInput(EMiniGameState_PLAYER_WAIT_FOR_MOVE_INPUT));
	EXPECT_TRUE(isWaitForInput(EMiniGameState_PLAYER_WAIT_FOR_ACTION_INPUT));
	EXPECT_TRUE(isWaitForInput(EMiniGameState_PLAYER_WAIT_FOR_ATTACK_OPTION_INPUT));
}

TEST(IsWaitForInput, NonWaitStates)
{
	EXPECT_FALSE(isWaitForInput(EMiniGameState_PLAYER_MOVE_CHARACTER));
	EXPECT_FALSE(isWaitForInput(EMiniGameState_ENEMY_TAKE_ACTION));
	EXPECT_FALSE(isWaitForInput(EMiniGameState_BUFFER));
}

TEST(WithinRange, InclusiveDistance)
{
	EXPECT_TRUE(withinRange(1.0f, 1.05f, 0.1f));
	EXPECT_TRUE(withinRange(1.0f, 1.1f, 0.1f));
	EXPECT_FALSE(withinRange(1.0f, 2.0f, 0.1f));
}

TEST(FloatToString, TwoDecimalPlaces)
{
	EXPECT_EQ(floatToString(1.23f), "1.23");
	EXPECT_EQ(floatToString(1.2f), "1.20");
}
