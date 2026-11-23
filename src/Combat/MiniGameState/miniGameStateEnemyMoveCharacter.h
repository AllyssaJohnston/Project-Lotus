#pragma once
#include "miniGameState.h"
#include "enemyMovementSystemManager.h"

struct MiniGameEnemyMoveCharacter : public MiniGameState
{
    
    MiniGameEnemyMoveCharacter(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager);

    void tick() override;

    void postTick();

private:
    EnemyMovementSystemManager mEnemyMovementSystemManager;

    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, GetMostAggressiveTile);
    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, GetMostAggressiveMeleeTileWithUnreachablePlayers);
    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, GetMostAggressiveRangedTileWithUnreachablePlayers);

    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, GetMostDefensiveTile);
    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, GetMostDefensiveTileWhenNoSafeTiles);

    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, GetMostSupportiveTile);
    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, GetMostSupportiveTileWithUnreachablePlayers);

    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, GetMaxActionDist);
    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, ReturnEncirclingTiles);
    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, FindEncirclingPackMembers);
    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, GetBestEncircleTile);
    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, GetPackTacticsTile);
    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, GetPackTacticsTileWithUnreachablePlayers);
    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, GetPackTacticsTileWhenNoPackMembers);
    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, GetPackTacticsTileWhenNoSpacing);

    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, GetExplorationTiles);
};