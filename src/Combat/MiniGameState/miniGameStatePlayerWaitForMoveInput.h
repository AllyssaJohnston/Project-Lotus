#pragma once
#include "miniGameState.h"

struct MiniGamePlayerWaitForMoveInput : public MiniGameState
{
    MiniGamePlayerWaitForMoveInput(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager);

    void postTick(Tile& tileToMoveTo);

private:
    void selectTile(Tile* pTile) override;

    void moveToTile(Tile& givenTile);

    FRIEND_TEST(MiniGameUndoTest, TestPlayerMoveUndo);
    FRIEND_TEST(MiniGameUndoTest, TestPlayerActionUndo);
    FRIEND_TEST(MiniGameUndoTest, TestPlayerAttackSingleTileUndo);
    FRIEND_TEST(MiniGameUndoTest, TestPlayerAttackDirectionUndo);
    FRIEND_TEST(MiniGameUndoTest, TestPlayerAttackSingleCharacterUndo);
    FRIEND_TEST(MiniGameUndoTest, TestPlayerAttackAllTilesUndo);
    FRIEND_TEST(MiniGameUndoTest, TestStatusEffectUndo);
};