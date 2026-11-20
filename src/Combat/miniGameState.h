#pragma once
#include "hitbox.h"
#include "combatAttack.h"
#include "helpers.h"
#include "miniGameLevel.h"
#include "miniGameStateData.h"
#include "miniGameStateHelpers.h"
#include "miniGameWorldData.h"
#include "screen.h"
#include "keyboard.h"
#include "loggingManager.h"
#include "gtest/gtest_prod.h"


struct MiniGameState
{
    MiniGameStateData&  mData; 
    MiniGameWorldData&  mWorldData;
    KeyboardData&       mKeyboardData;
protected:
    MouseObjects& mMouseObjects;
    LevelManager& mLevelManager;
public:

    MiniGameState(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager);
    ~MiniGameState() { ; }

    virtual void tick() { ; }

    void useInput(const EMiniGameState curStateEnum, const ScreenObject& screenObject);

protected:
    void highlightTile(Tile* pTile);

    virtual void selectTile(Tile* pTile) { ; }

    void setUpForBufferState();

private:

    void postTickCharacter(CombatCharacter& character);

    bool shouldDerageAggressiveCharacter(const CombatCharacter& character);

    bool shouldDerageDefensiveCharacter(const CombatCharacter& character);

    bool shouldDerageMeleeCharacter(const CombatCharacter& character);

    bool shouldDerageRangedCharacter(const CombatCharacter& character);

    bool shouldDeragePackTacticsCharacter(const CombatCharacter& character);

    bool shouldDerageSupportiveCharacter(const CombatCharacter& character);
};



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

struct MiniGamePlayerMoveCharacter : public MiniGameState
{
    MiniGamePlayerMoveCharacter(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager);

    void tick() override;

    void postTick();
};

struct MiniGamePlayerWaitForActionInput : public MiniGameState
{
    MiniGamePlayerWaitForActionInput(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager);

    void postTick(const EMiniGameState nextStateEnum);
};

struct MiniGamePlayerWaitForAttackOptionInput : public MiniGameState
{
    MiniGamePlayerWaitForAttackOptionInput(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager);

    void postTick(Action& attack);
};

struct MiniGamePlayerWaitForAttackDirectionInput : public MiniGameState
{
    MiniGamePlayerWaitForAttackDirectionInput(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager);

    void postTick(const EDirection curAttackDirection);
};

struct MiniGamePlayerWaitForAttackTileInput : public MiniGameState
{
    MiniGamePlayerWaitForAttackTileInput(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager);

    void postTick();

private:
    void selectTile(Tile* pTile) override;

    FRIEND_TEST(MiniGameUndoTest, TestPlayerAttackSingleTileUndo);
    FRIEND_TEST(MiniGameUndoTest, TestPlayerAttackDirectionUndo);
    FRIEND_TEST(MiniGameUndoTest, TestPlayerAttackSingleCharacterUndo);
    FRIEND_TEST(MiniGameUndoTest, TestPlayerAttackAllTilesUndo);
    FRIEND_TEST(MiniGameUndoTest, TestStatusEffectUndo);
};

struct MiniGamePlayerWaitForAttackCharacterInput : public MiniGameState
{
    MiniGamePlayerWaitForAttackCharacterInput(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager);

    void postTick(CombatCharacter* pTarget);
};

struct MiniGamePlayerCompleteActionAttack : public MiniGameState
{
    MiniGamePlayerCompleteActionAttack(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager);
    
    void tick() override;

    void postTick();

private:
    void attackTiles();
};

struct MiniGamePlayerCompleteActionDefend : public MiniGameState
{
    MiniGamePlayerCompleteActionDefend(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager);

    void tick() override;

    void postTick();
};

struct MiniGamePlayerCompleteActionHeal : public MiniGameState
{
    MiniGamePlayerCompleteActionHeal(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager);

    void tick() override;

    void postTick();
};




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

struct MiniGameEnemyTakeAction : public MiniGameState
{
    MiniGameEnemyTakeAction(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager);

    void tick() override;

    void postTick();

private:
    void planAction();

    void planAggressiveAction();

    void planDefensiveAction();

    void planSupportiveAction();

    bool shouldAttack();

    bool shouldSupport();

    bool shouldDefend();

    bool shouldHeal();

    

    void performAction();

    void performAttack();
};

struct MiniGameCharacterStunned : public MiniGameState
{
    MiniGameCharacterStunned(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager);

    void tick() override;

    void postTick();
};

struct MiniGameBuffer : public MiniGameState
{
    MiniGameBuffer(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager);

    void tick() override;

    void postTick();
};

struct MiniGameExit : public MiniGameState { MiniGameExit(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager); };