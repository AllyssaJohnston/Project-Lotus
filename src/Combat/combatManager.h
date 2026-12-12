#pragma once
#include <vector>
#include <set>
#include <algorithm>
#include "Character/combatCharacter.h"
#include "Attack/combatAttack.h"
#include "Attack/combatAttackHelpers.h"
#include "Tile/tileHelpers.h"
#include "combatHelpers.h"
#include "gtest/gtest_prod.h"

class CombatManager
{
private:
    std::vector <CombatCharacter*> mpCurAliveCombatCharacters{};  // characters from last posttick with the alive state
    std::vector <CombatCharacter*> mpCurDeadCombatCharacters{};   // characters from last posttick with the dead state
    std::vector <CombatCharacter*> mpAllCombatCharacters{};       // all characters of all states
    std::vector <CombatCharacter*> mpCharctersSpawningNextRound{};
    int mRounds{ 0 };

    const int mMaxCharactersInPlay{ 5 };

    // int round number to spawn the list of characters
    std::map<int, std::vector<CombatCharacter*>> mpCharactersToSpawnInRound{};

    std::set<Pattern> mPatternsInPlay{}; // a list of all move + action patterns across all characters

public:
    CombatManager() { ; }

    ~CombatManager();

    void start(int numChunks);

    // gets called when returning to the first alive character
    void endRound(const std::vector<Tile*>& vpCombinedPlayerVisionTiles);

    // for undo
    void setRound(const int round, const std::vector<Tile*>& vpCombinedPlayerVisionTiles);

    // gets called each character switch (except when returning to first alive char, in which
    // end round is called instead
    void postTick(const std::vector<Tile*>& vpCombinedPlayerVisionTiles);


    void updateAllCharacterLocs();


    void addCharacter(const int roundNum, CombatCharacter* pCharacter);


    std::vector <CombatCharacter*> getAllCharacters() const;
    CombatCharacter* getFromAllCharacters(const int index) const;
    std::vector <CombatCharacter*> getCurAliveCharacters() const;

    std::vector <CombatCharacter*> getAllPlayers() const;
    std::vector <CombatCharacter*> getCurAlivePlayers() const;
    std::vector <CombatCharacter*> getCurDeadPlayers() const;

    std::vector <CombatCharacter*> getAllEnemies() const;
    std::vector <CombatCharacter*> getCurAliveEnemies() const;
    std::vector <CombatCharacter*> getGhostEnemies() const;
    std::vector <CombatCharacter*> getCurDeadEnemies() const;

    std::vector <CombatCharacter*> getCurCharactersOfType(ECombatCharacterType characterType, ECombatCharacterState state) const;

    CombatCharacter* tickToNextAliveCharacter(const CombatCharacter& curCharacter, int& outIndex);
    CombatCharacter* returnNextAliveCharacter(const CombatCharacter& curCharacter);
    CombatCharacter* returnPrevAliveCharacter(const CombatCharacter& curCharacter);

    int getCharacterIndex(const CombatCharacter& givenCharacter) const;

    void preAttack(const CombatCharacter& attackingCharacter, const Tile& givenTile, const Action& attack, PreAttackResults& results) const;
    void preAttack(const CombatCharacter& attackingCharacter, const CombatCharacter& attackedCharacter, const Action& attack, PreAttackResults& results) const;
    void preAttackMultipleTiles(const CombatCharacter& attackingCharacter, const std::vector <Tile*>& vpTilesToAttack, const Action& attack, PreAttackResults& results) const;


    void attack(CombatCharacter& attackingCharacter, const Tile& givenTile, Action& attack);
    void attack(CombatCharacter& attackingCharacter, CombatCharacter& attackedCharacter, Action& attack);
    void attackMultipleTiles(CombatCharacter& attackingCharacter, const std::vector <Tile*>& vpTilesToAttack, Action& attack);

    std::vector<FullCharacterSnapshot> createCombatCharacterSnapShots();
    
    
    bool isCharacterOnTile(const Tile& tile) const;

    CombatCharacter* returnMouseCharacter(const Hitbox& mouseHitbox, int& outIndex);

    int getRoundNum() const;

    GameOverStats getGameOverStats() const;

    std::set<Pattern> getPatternsInPlay() const;

    void resetStats();

    void resetAllSnapshots();

private:
    CombatCharacter* returnNextAliveCharacterInternal(const CombatCharacter& curCharacter, int& outIndex, const bool tickTurns);

    void createCurCharacterLists(const std::vector<Tile*>& vpCombinedPlayerVisionTiles);

    void preAttackInternal(const CombatCharacter& attackingCharacter, const CombatCharacter& attackedCharacter, const Action& attack, PreAttackResults& results) const;

    void attackInternal(CombatCharacter& attackingCharacter, CombatCharacter& attackedCharacter, const Action& attack);

    int getAttackDamageOutputInternal(const CombatCharacter& attackingCharacter, const CombatCharacter& attackedCharacter, const Action& attack) const;

    void getNumCharacterTileSpecialEffectsSucceed(const CombatCharacter& attackingCharacter, const CombatCharacter& attackCharacter, const Action& attack, PreAttackResults& results) const;

    // special effects that happen per attacked character/ tile
    void characterTileSpecialEffect(CombatCharacter& attackingCharacter, CombatCharacter& attackedCharacter, const Action& attack);

    void getNumGenericSpecialEffectsSucceed(const CombatCharacter& attackingCharacter, const Action& attack, PreAttackResults& results) const;

    // special effects that happen once, per the attack
    void genericSpecialEffect(CombatCharacter& attackingCharacter, const Action& attack);
    FRIEND_TEST(MiniGameStateHelpersTest, GetClosestCharacterType);

    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, GetMostAggressiveTile);
    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, GetMostAggressiveMeleeTileWithUnreachablePlayers);
    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, GetMostAggressiveRangedTileWithUnreachablePlayers);
    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, GetAggressiveExploreTile);

    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, GetMostDefensiveTile);
    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, GetMostDefensiveTileWhenNoSafeTiles);
    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, GetDefenseExploreTile);

    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, GetMostSupportiveTile);
    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, GetMostSupportiveTileWithUnreachablePlayers);
    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, GetSupportiveExploreTile);

    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, GetPackTacticsTileWithUnreachablePlayers);
    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, GetPackTacticsExploreTile);


    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, GetExplorationTiles);
};