#pragma once
#include "miniGameState.h"

struct MiniGameEnemyMoveCharacter : public MiniGameState
{
    MiniGameEnemyMoveCharacter(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager);

    void tick() override;

    void postTick();

private:
    const float mIdealRangeFromPlayer = 4.0f;
    const float mIdealRangeFromPack = 2.0f;
    const float mMargin = .5f;

    void decideTileToMoveTo();

    void aggressiveMeleeMove(const std::vector <Tile*>& vpAllPossibleMoveTiles);

    void aggressiveRangedMove(const std::vector <Tile*>& vpAllPossibleMoveTiles);

    void defensiveMeleeMove(const std::vector <Tile*>& vpAllPossibleMoveTiles);

    void defensiveRangedMove(const std::vector <Tile*>& vpAllPossibleMoveTiles);

    void packTacticsMove(const std::vector <Tile*>& vpAllPossibleMoveTiles);

    void supportiveMove(const std::vector <Tile*>& vpAllPossibleMoveTiles);


    Tile* getMostAggressiveTile(const std::vector <Tile*>& vpAllPossibleMoveTiles, const bool melee);

    Tile* getMostDefensiveTile(const std::vector <Tile*>& vpAllPossibleMoveTiles, const bool melee);

    Tile* getPackTacticsTile(const std::vector <Tile*>& vpAllPossibleMoveTiles);

    Tile* getMostSupportiveTile(const std::vector <Tile*>& vpAllPossibleMoveTiles);

    Tile* getMostDamageTile(const std::vector <Tile*>& vpAllPossibleMoveTiles, const ECombatActionCategoryType actionType, const bool melee);


    Tile* getBestMoveTowardsCharacterType(const std::vector <Tile*>& vpValidMoveTiles, const ECombatCharacterType targetCharacterType, const bool moveCloser);

    Tile* getBestExploreTile(const std::vector <Tile*>& vpAllPossibleMoveTiles);


    float getMaxActionDist() const;

    std::vector <Tile*> returnEncirclingTiles(const CombatCharacter& target, const std::vector<Tile*>& vpAllPossibleMoveTiles) const;

    std::vector<CombatCharacter*> findEncirclingPackMembers(const CombatCharacter& target) const;

    Tile* getBestEncircleTile(const std::vector<Tile*>& vpCircleTiles, const std::vector<CombatCharacter*>& vpPackMembers) const;

    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, GetMostAggressiveTile);
    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, GetMostAggressiveMeleeTileWithUnreachablePlayers);
    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, GetMostAggressiveRangedTileWithUnreachablePlayers);

    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, GetMostDefensiveTile);
    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, GetMostDefensiveTileWhenNoSafeTiles);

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