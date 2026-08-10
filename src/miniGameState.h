#pragma once
#include "hitbox.h"
#include "combatAttack.h"
#include "tileCoords.h"
#include "helpers.h"
#include "miniGameLevel.h"
#include "miniGameStateHelpers.h"
#include "miniGameWorldData.h"
#include "screen.h"
#include "keyboard.h"
#include "loggingManager.h"


struct MiniGameState
{
    MiniGameStateData&  mData; 
    MiniGameWorldData&  mWorldData;
    KeyboardData&       mKeyboardData;
protected:
    LevelManager& mLevelManager;
public:

    MiniGameState(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, LevelManager& levelManager);
    ~MiniGameState() { ; }

    virtual void tick() { ; }

    void useInput(const EMiniGameState curStateEnum, const ScreenObject& screenObject);

private:
    void highlightTile(const Vect2& pos);

    virtual void selectTile(const Vect2& pos) { ; }
};

struct MiniGamePlayerWaitForMoveInput : public MiniGameState
{
    MiniGamePlayerWaitForMoveInput(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, LevelManager& levelManager);

    void postTick(Tile& tileToMoveTo);

private:
    void selectTile(const Vect2& pos) override;

    void moveToTile(Tile& givenTile);
};


struct MiniGamePlayerMoveCharacter : public MiniGameState
{
    MiniGamePlayerMoveCharacter(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, LevelManager& levelManager);

    void tick() override;

    void postTick();
};

struct MiniGamePlayerWaitForActionInput : public MiniGameState
{
    MiniGamePlayerWaitForActionInput(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, LevelManager& levelManager);

    void postTick(const EMiniGameState nextStateEnum);
};

struct MiniGamePlayerWaitForAttackOptionInput : public MiniGameState
{
    MiniGamePlayerWaitForAttackOptionInput(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, LevelManager& levelManager);

    void postTick(Action& attack);
};

struct MiniGamePlayerWaitForAttackDirectionInput : public MiniGameState
{
    MiniGamePlayerWaitForAttackDirectionInput(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, LevelManager& levelManager);

    void postTick(const EDirection curAttackDirection);
};

struct MiniGamePlayerWaitForAttackTileInput : public MiniGameState
{
    MiniGamePlayerWaitForAttackTileInput(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, LevelManager& levelManager);

    void postTick();

private:
    void selectTile(const Vect2& pos) override;
};

struct MiniGamePlayerWaitForAttackCharacterInput : public MiniGameState
{
    MiniGamePlayerWaitForAttackCharacterInput(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, LevelManager& levelManager);

    void postTick(CombatCharacter* pTarget);
};

struct MiniGamePlayerCompleteActionAttack : public MiniGameState
{
    MiniGamePlayerCompleteActionAttack(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, LevelManager& levelManager);
    
    void tick() override;

    void postTick();

private:
    void attackTiles();
};

struct MiniGamePlayerCompleteActionDefend : public MiniGameState
{
    MiniGamePlayerCompleteActionDefend(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, LevelManager& levelManager);

    void tick() override;

    void postTick();
};

struct MiniGamePlayerCompleteActionHeal : public MiniGameState
{
    MiniGamePlayerCompleteActionHeal(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, LevelManager& levelManager);

    void tick() override;

    void postTick();
};

struct MiniGameEnemyMoveCharacter : public MiniGameState
{
    MiniGameEnemyMoveCharacter(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, LevelManager& levelManager);

    void tick() override;

    void postTick();

private:
    const float mIdealRangeFromPlayer = 2.0f;
    const float mIdealRangeFromPack = 4.0f;
    const float mMargin = .5f;

    void decideTileToMoveTo();

    void aggressiveMeleeMove(const std::vector <Tile*>& vpAllPossibleMoveTiles);

    void aggressiveRangedMove(const std::vector <Tile*>& vpAllPossibleMoveTiles);

    void defensiveMeleeMove(const std::vector <Tile*>& vpAllPossibleMoveTiles);

    void defensiveRangedMove(const std::vector <Tile*>& vpAllPossibleMoveTiles);

    void pactPacticsMove(const std::vector <Tile*>& vpAllPossibleMoveTiles);

    void supportiveMove(const std::vector <Tile*>& vpAllPossibleMoveTiles);


    Tile* getMostAggressiveTile(const std::vector <Tile*>& vpAllPossibleMoveTiles, const bool melee);

    Tile* getMostDefensiveTile(const std::vector <Tile*>& vpAllPossibleMoveTiles, const bool melee);

    Tile* getPactTacticsTile(const std::vector <Tile*>& vpAllPossibleMoveTiles);

    Tile* getMostSupportiveTile(const std::vector <Tile*>& vpAllPossibleMoveTiles);


    Tile* getMostDamageTile(const std::vector <Tile*>& vpAllPossibleMoveTiles, ECombatActionCategoryType actionType, const bool melee);

    Tile* moveCloserToCharacterType(const std::vector <Tile*>& vpAllPossibleMoveTiles, const ECombatCharacterType targetCharacterType);

    Tile* moveAwayFromCharacterType(const std::vector <Tile*>& vpAllPossibleMoveTiles, const ECombatCharacterType targetCharacterType);

    CombatCharacter* findPlayerTarget();

};

struct MiniGameEnemyTakeAction : public MiniGameState
{
    MiniGameEnemyTakeAction(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, LevelManager& levelManager);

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
    MiniGameCharacterStunned(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, LevelManager& levelManager);

    void tick() override;

    void postTick();
};

struct MiniGameBuffer : public MiniGameState
{
    MiniGameBuffer(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, LevelManager& levelManager);

    void tick() override;

    void postTick();
};

struct MiniGameExit : public MiniGameState { MiniGameExit(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, LevelManager& levelManager); };