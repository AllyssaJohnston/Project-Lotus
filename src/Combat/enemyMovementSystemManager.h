#include <vector>
#include <algorithm>
#include "Tile/tile.h"
#include "Character/combatCharacter.h"
#include "miniGameWorldData.h"
#include "gtest/gtest_prod.h"
#include "loggingManager.h"
#include "miniGameStateHelpers.h"

struct EnemyMovementSystemManagerResults
{
    CombatCharacter* mpTargetCharacter = nullptr;
};

class EnemyMovementSystemManager
{
    const MiniGameWorldData& mWorldData;
    const float mCloseToEnemies = 3.0f;
    const float mIdealRangeFromPlayer = 4.0f;
    const float mIdealRangeFromPack = 2.0f;
    const float mMargin = .5f;
    const int mNumCandidatesToConsider = 5;

public:
    EnemyMovementSystemManager(const MiniGameWorldData& worldData);

    Tile* getTileToMoveTo(const CombatCharacter& character, EnemyMovementSystemManagerResults& results);

private:
    // have target
    bool playersInSight(const CombatCharacter& character);

    Tile* aggressiveMeleeMove(const CombatCharacter& character, const std::vector <Tile*>& vpAllPossibleMoveTiles, EnemyMovementSystemManagerResults& results);

    Tile* aggressiveRangedMove(const CombatCharacter& character, const std::vector <Tile*>& vpAllPossibleMoveTiles, EnemyMovementSystemManagerResults& results);

    Tile* defensiveMeleeMove(const CombatCharacter& character, const std::vector <Tile*>& vpAllPossibleMoveTiles, EnemyMovementSystemManagerResults& results);

    Tile* defensiveRangedMove(const CombatCharacter& character, const std::vector <Tile*>& vpAllPossibleMoveTiles, EnemyMovementSystemManagerResults& results);

    Tile* packTacticsMove(const CombatCharacter& character, const std::vector <Tile*>& vpAllPossibleMoveTiles, EnemyMovementSystemManagerResults& results);

    Tile* supportiveMove(const CombatCharacter& character, const std::vector <Tile*>& vpAllPossibleMoveTiles, EnemyMovementSystemManagerResults& results);


    Tile* getMostDamageTile(const CombatCharacter& character, const std::vector <Tile*>& vpAllPossibleMoveTiles, const ECombatActionCategoryType actionType, const bool melee, EnemyMovementSystemManagerResults& results);

    Tile* getMostDefensiveTile(const CombatCharacter& character, const std::vector <Tile*>& vpAllPossibleMoveTiles, const bool melee, EnemyMovementSystemManagerResults& results);

    Tile* getPackTacticsTile(const CombatCharacter& character, const std::vector <Tile*>& vpAllPossibleMoveTiles, EnemyMovementSystemManagerResults& results);

    
    Tile* getBestMoveTowardsCharacterType(const CombatCharacter& character, const std::vector <Tile*>& vpValidMoveTiles, const ECombatCharacterType targetCharacterType, const bool moveCloser, EnemyMovementSystemManagerResults& results);




    // get explore tile
    Tile* getBestExploreTile(const CombatCharacter& character, const std::vector <Tile*>& vpAllPossibleMoveTiles);

    int getFurthestLastExploredChunk(const CombatCharacter& character);

    int getClosestLastExploredChunk(const CombatCharacter& character);

    // get the top 5 tiles closest to the chunk
    std::vector<Tile*> getTilesClosestToChunk(const CombatCharacter& character, const std::vector <Tile*>& vpAllPossibleMoveTiles, int chunkIndex);

    std::vector<Tile*> getTilesCloseToEnemies(const CombatCharacter& character, const std::vector <Tile*>& vpAllPossibleMoveTiles);

    Tile* getTileClosestToUnexploredChunk(const CombatCharacter& character, const std::vector <Tile*>& vpAllPossibleMoveTiles);

    Tile* chooseExploreTile(const CombatCharacter& character, const std::vector <Tile*>& vpTiles, const float wallMultiplier, const float enemyMultiplier, const float distMultiplier, const int chunkIndex);


    Tile* exploreAggressiveMelee(const CombatCharacter& character, const std::vector <Tile*>& vpAllPossibleMoveTiles);

    Tile* exploreAggressiveRanged(const CombatCharacter& character, const std::vector <Tile*>& vpAllPossibleMoveTiles);

    Tile* exploreDefensiveMelee(const CombatCharacter& character, const std::vector <Tile*>& vpAllPossibleMoveTiles);

    Tile* exploreDefensiveRanged(const CombatCharacter& character, const std::vector <Tile*>& vpAllPossibleMoveTiles);

    Tile* explorePackTactics(const CombatCharacter& character, const std::vector <Tile*>& vpAllPossibleMoveTiles);

    Tile* exploreSupportive(const CombatCharacter& character, const std::vector <Tile*>& vpAllPossibleMoveTiles);


    float getMaxActionDist(const CombatCharacter& character) const;

    std::vector <Tile*> returnEncirclingTiles(const CombatCharacter& character, const CombatCharacter& target, const std::vector<Tile*>& vpAllPossibleMoveTiles) const;

    std::vector<CombatCharacter*> findEncirclingPackMembers(const CombatCharacter& character, const CombatCharacter& target) const;

    Tile* getBestEncircleTile(const CombatCharacter& character, const std::vector<Tile*>& vpCircleTiles, const std::vector<CombatCharacter*>& vpPackMembers) const;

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
    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, ExploreAgressiveMelee);
    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, ExploreAgressiveRanged);
    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, ExploreDefensiveMelee);
    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, ExploreDefensiveRanged);
    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, ExplorePackTactics);
    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, ExploreSupportive);
};