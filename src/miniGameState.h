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

    void postTick(Attack& attack);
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
    void decideTileToMoveTo();

    bool attemptAggressiveMeleeMove(std::vector <Tile*>& vpAllPossibleMoveTiles);

    bool attemptAggressiveRangedMove(std::vector <Tile*>& vpAllPossibleMoveTiles);

    bool attemptDefensiveMeleeMove(std::vector <Tile*>& vpAllPossibleMoveTiles);

    bool attemptDefensiveRangedMove(std::vector <Tile*>& vpAllPossibleMoveTiles);

    bool attemptScurry(std::vector <Tile*>& vpAllPossibleMoveTiles);

    bool attemptPactPactics(std::vector <Tile*>& vpAllPossibleMoveTiles);

    bool attemptSupportive(std::vector <Tile*>& vpAllPossibleMoveTiles);
};

struct MiniGameEnemyTakeAction : public MiniGameState
{
    MiniGameEnemyTakeAction(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, LevelManager& levelManager);

    void tick() override;

    void postTick();

private:
    void planAction();

    bool shouldAttack();

    bool shouldDefend();

    bool shouldHeal();

    void performAttack();

    bool performAggressiveMeleeMove(std::vector <Tile*>& vpAllPossibleMoveTiles);

    bool performAggressiveRangedMove(std::vector <Tile*>& vpAllPossibleMoveTiles);

    bool performDefensiveMeleeMove(std::vector <Tile*>& vpAllPossibleMoveTiles);

    bool performDefensiveRangedMove(std::vector <Tile*>& vpAllPossibleMoveTiles);

    bool performScurry(std::vector <Tile*>& vpAllPossibleMoveTiles);

    bool performPactPactics(std::vector <Tile*>& vpAllPossibleMoveTiles);

    bool performSupportive(std::vector <Tile*>& vpAllPossibleMoveTiles);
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