#include <gtest/gtest.h>
#include "miniGameStateManager.h"
#include "miniGameWorldData.h"
#include "modifiedTestCombatCharacterPresets.h"

const static LotusCombatPreset		mgLotusPreset = LotusCombatPreset();
const static EzraCombatPreset		mgEzraPreset = EzraCombatPreset();
const static RatCombatPreset		mgRatPreset = RatCombatPreset();
const static HidingRatCombatPreset  mgHidingRatPreset = HidingRatCombatPreset();
const static StatusRatCombatPreset  mgStatusRatPrest = StatusRatCombatPreset();

static KeyboardData keyboardData = KeyboardData();
static LevelManager levelManager = LevelManager();

static std::set<Pattern> vPatternsInPlay = { Pattern(ECombatActionGridPattern_CROSS, 2, 0),
                                             Pattern(ECombatActionGridPattern_CROSS, 1, 0),
                                             Pattern(ECombatActionGridPattern_CROSS, 3, 0),
                                             Pattern(ECombatActionGridPattern_CHECKERBOARD, 2, 0),
                                             Pattern(ECombatActionGridPattern_SQUARE, 1, 0),
                                             Pattern(ECombatActionGridPattern_SQUARE, 2, 0),
                                             Pattern(ECombatActionGridPattern_CROSS, 3, 1),
                                             Pattern(ECombatActionGridPattern_CIRCLE, 6, 0),
                                             Pattern(ECombatActionGridPattern_WHOLE_GRID, 0, 0) };

static void setUpStage(MiniGameWorldData& worldData)
{
    worldData.mvpMiniGameWorlds.push_back(new MiniGameWorld(0));
    worldData.mvpMiniGameWorlds[0]->mvpLevels.push_back(new MiniGameLevel(0));
    worldData.mvpMiniGameWorlds[0]->mvpLevels[0]->mvpStages.clear();
    worldData.mvpMiniGameWorlds[0]->mvpLevels[0]->mvpStages.push_back(new MiniGameStage(0, LevelData(0, 0, 0), LevelData(0, 0, 1)));
}

TEST(MiniGameUndoTest, TestPlayerMoveUndo)
{
    MiniGameWorldData mgWorldData = MiniGameWorldData(levelManager);
    MiniGameStateManager stateManager = MiniGameStateManager(keyboardData, mgWorldData, levelManager);

    setUpStage(mgWorldData);
    CombatManager& combatManager = mgWorldData.getStage()->mCombatManager;
    Grid& grid = mgWorldData.getStage()->mGrid;
    grid.createGrid(8, 8);
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(1, 1), mgLotusPreset));
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(1, 4), mgRatPreset));
    grid.createPatternLookup(vPatternsInPlay);
    stateManager.start();

    CombatCharacter prevCharacter = *stateManager.mpCurState->mData.getCharacter();
    ((MiniGamePlayerWaitForMoveInput*)stateManager.mpCurState)->moveToTile(*grid.findTile(1, 3));
    stateManager.preTick();
    stateManager.tick();
    stateManager.postTick();

    // player move state
    stateManager.preTick();
    stateManager.tick();
    stateManager.postTick();

    // player wait for action
    stateManager.preTick();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_PLAYER_WAIT_FOR_ACTION_INPUT);
    stateManager.undo();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_PLAYER_WAIT_FOR_MOVE_INPUT);
    ASSERT_EQ(prevCharacter, *stateManager.mpCurState->mData.getCharacter());
}

TEST(MiniGameUndoTest, TestPlayerActionUndo)
{
    MiniGameWorldData mgWorldData = MiniGameWorldData(levelManager);
    MiniGameStateManager stateManager = MiniGameStateManager(keyboardData, mgWorldData, levelManager);

    setUpStage(mgWorldData);
    CombatManager& combatManager = mgWorldData.getStage()->mCombatManager;
    Grid& grid = mgWorldData.getStage()->mGrid;
    grid.createGrid(8, 8);
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(1, 1), mgLotusPreset));
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(1, 4), mgRatPreset));
    grid.createPatternLookup(vPatternsInPlay);
    stateManager.start();

    ((MiniGamePlayerWaitForMoveInput*)stateManager.mpCurState)->moveToTile(*grid.findTile(1, 3));
    stateManager.preTick();
    stateManager.tick();
    stateManager.postTick();

    // player move state
    stateManager.preTick();
    stateManager.tick();
    stateManager.postTick();

    // player wait for action input
    stateManager.preTick();
    CombatCharacter prevCharacter = *stateManager.mpCurState->mData.getCharacter();
    stateManager.tick();
    ((MiniGamePlayerWaitForActionInput*)stateManager.mpCurState)->postTick(EMiniGameState_PLAYER_WAIT_FOR_ATTACK_OPTION_INPUT);
    stateManager.postTick();

    // player wait for action option input
    stateManager.preTick();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_PLAYER_WAIT_FOR_ATTACK_OPTION_INPUT);
    stateManager.undo();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_PLAYER_WAIT_FOR_ACTION_INPUT);
    ASSERT_EQ(prevCharacter, *stateManager.mpCurState->mData.getCharacter());


    // player wait for action input
    stateManager.preTick();
    CombatCharacter prevCharacter2 = *stateManager.mpCurState->mData.getCharacter();
    stateManager.tick();
    ((MiniGamePlayerWaitForActionInput*)stateManager.mpCurState)->postTick(EMiniGameState_PLAYER_COMPLETE_ACTION_DEFEND);
    stateManager.postTick();

    // player complete defend
    stateManager.preTick();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_PLAYER_COMPLETE_ACTION_DEFEND);
    stateManager.undo();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_PLAYER_WAIT_FOR_ACTION_INPUT);
    ASSERT_EQ(prevCharacter2, *stateManager.mpCurState->mData.getCharacter());


    // player wait for action input
    stateManager.preTick();
    CombatCharacter prevCharacter3 = *stateManager.mpCurState->mData.getCharacter();
    stateManager.tick();
    ((MiniGamePlayerWaitForActionInput*)stateManager.mpCurState)->postTick(EMiniGameState_PLAYER_COMPLETE_ACTION_HEAL);
    stateManager.postTick();

    // player complete heal
    stateManager.preTick();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_PLAYER_COMPLETE_ACTION_HEAL);
    stateManager.undo();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_PLAYER_WAIT_FOR_ACTION_INPUT);
    ASSERT_EQ(prevCharacter3, *stateManager.mpCurState->mData.getCharacter());
}

TEST(MiniGameUndoTest, TestPlayerAttackSingleTileUndo)
{
    MiniGameWorldData mgWorldData = MiniGameWorldData(levelManager);
    MiniGameStateManager stateManager = MiniGameStateManager(keyboardData, mgWorldData, levelManager);

    setUpStage(mgWorldData);
    CombatManager& combatManager = mgWorldData.getStage()->mCombatManager;
    Grid& grid = mgWorldData.getStage()->mGrid;
    grid.createGrid(8, 8);
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(1, 1), mgLotusPreset));
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(1, 4), mgRatPreset));
    grid.createPatternLookup(vPatternsInPlay);
    stateManager.start();

    ((MiniGamePlayerWaitForMoveInput*)stateManager.mpCurState)->moveToTile(*grid.findTile(1, 3));
    stateManager.preTick();
    stateManager.tick();
    stateManager.postTick();

    // player move state
    stateManager.preTick();
    stateManager.tick();
    stateManager.postTick();

    // player wait for action input
    stateManager.preTick();
    stateManager.tick();
    ((MiniGamePlayerWaitForActionInput*)stateManager.mpCurState)->postTick(EMiniGameState_PLAYER_WAIT_FOR_ATTACK_OPTION_INPUT);
    stateManager.postTick();

    // player wait for attack option input
    stateManager.preTick();
    CombatCharacter prevCharacter = *stateManager.mpCurState->mData.getCharacter();
    stateManager.tick();
    ((MiniGamePlayerWaitForAttackOptionInput*)stateManager.mpCurState)->postTick(stateManager.mpCurState->mData.getCharacter()->mCombatMovementManager.getActionRef(0));
    stateManager.postTick();

    stateManager.preTick();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_PLAYER_WAIT_FOR_ATTACK_TILE_INPUT);
    stateManager.undo();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_PLAYER_WAIT_FOR_ATTACK_OPTION_INPUT);
    ASSERT_EQ(prevCharacter, *stateManager.mpCurState->mData.getCharacter());

    // player wait for attack option input
    stateManager.preTick();
    stateManager.tick();
    ((MiniGamePlayerWaitForAttackOptionInput*)stateManager.mpCurState)->postTick(stateManager.mpCurState->mData.getCharacter()->mCombatMovementManager.getActionRef(0));
    stateManager.postTick();

    // player wait for attack tile input
    stateManager.preTick();
    stateManager.tick();
    CombatCharacter prevCharacter2 = *stateManager.mpCurState->mData.getCharacter();
    ((MiniGamePlayerWaitForAttackTileInput*)stateManager.mpCurState)->selectTile(grid.findTile(1, 4));
    stateManager.postTick();

    stateManager.preTick();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_PLAYER_COMPLETE_ACTION_ATTACK);
    stateManager.undo();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_PLAYER_WAIT_FOR_ATTACK_TILE_INPUT);
    ASSERT_EQ(prevCharacter2, *stateManager.mpCurState->mData.getCharacter());

    // player wait for attack tile input
    stateManager.preTick();
    stateManager.tick();
    ((MiniGamePlayerWaitForAttackTileInput*)stateManager.mpCurState)->selectTile(grid.findTile(1, 4));
    stateManager.postTick();

    // player complete attack
    stateManager.preTick();
    CombatCharacter enemyCharacter = *stateManager.mWorldData.getStage()->mCombatManager.getFromAllCharacters(1);
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_PLAYER_COMPLETE_ACTION_ATTACK);
    for (int i = 0; i <= stateManager.mData.mStateData.mTicksBeforeAction; i++)
    {
        stateManager.tick();
    }
    stateManager.postTick();

    // buffer
    stateManager.preTick();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_BUFFER);
    for (int i = 0; i <= stateManager.mData.mStateData.mTicksBeforeAction * 2; i++)
    {
        stateManager.tick();
    }
    stateManager.postTick();

    // enemy stun
    stateManager.preTick();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_CHARACTER_STUNNED);
    ASSERT_EQ(stateManager.mpCurState->mData.getCharacter(), stateManager.mWorldData.getStage()->mCombatManager.getFromAllCharacters(1));
    for (int i = 0; i <= stateManager.mData.mStateData.mTicksBeforeAction; i++)
    {
        stateManager.tick();
    }
    stateManager.postTick();

    // buffer
    stateManager.preTick();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_BUFFER);
    for (int i = 0; i <= stateManager.mData.mStateData.mTicksBeforeAction * 2; i++)
    {
        stateManager.tick();
    }
    stateManager.postTick();

    // player wait for move input
    stateManager.preTick();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_PLAYER_WAIT_FOR_MOVE_INPUT);
    stateManager.undo();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_PLAYER_WAIT_FOR_ATTACK_TILE_INPUT);
    ASSERT_EQ(prevCharacter2, *stateManager.mpCurState->mData.getCharacter());
    ASSERT_EQ(enemyCharacter, *stateManager.mWorldData.getStage()->mCombatManager.getFromAllCharacters(1));

    stateManager.preTick();
    stateManager.undo();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_PLAYER_WAIT_FOR_ATTACK_OPTION_INPUT);
    ASSERT_EQ(prevCharacter, *stateManager.mpCurState->mData.getCharacter());
}

TEST(MiniGameUndoTest, TestPlayerAttackDirectionUndo)
{
    MiniGameWorldData mgWorldData = MiniGameWorldData(levelManager);
    MiniGameStateManager stateManager = MiniGameStateManager(keyboardData, mgWorldData, levelManager);

    setUpStage(mgWorldData);
    CombatManager& combatManager = mgWorldData.getStage()->mCombatManager;
    Grid& grid = mgWorldData.getStage()->mGrid;
    grid.createGrid(8, 8);
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(1, 1), mgLotusPreset));
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(1, 4), mgRatPreset));
    grid.createPatternLookup(vPatternsInPlay);
    stateManager.start();

    ((MiniGamePlayerWaitForMoveInput*)stateManager.mpCurState)->moveToTile(*grid.findTile(1, 3));
    stateManager.preTick();
    stateManager.tick();
    stateManager.postTick();

    // player move state
    stateManager.preTick();
    stateManager.tick();
    stateManager.postTick();

    // player wait for action input
    stateManager.preTick();
    stateManager.tick();
    ((MiniGamePlayerWaitForActionInput*)stateManager.mpCurState)->postTick(EMiniGameState_PLAYER_WAIT_FOR_ATTACK_OPTION_INPUT);
    stateManager.postTick();

    // player wait for attack option input
    stateManager.preTick();
    CombatCharacter prevCharacter = *stateManager.mpCurState->mData.getCharacter();
    stateManager.tick();
    ((MiniGamePlayerWaitForAttackOptionInput*)stateManager.mpCurState)->postTick(stateManager.mpCurState->mData.getCharacter()->mCombatMovementManager.getActionRef(2));
    stateManager.postTick();

    // player wait for attack direction input
    stateManager.preTick();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_PLAYER_WAIT_FOR_ATTACK_DIRECTION_INPUT);
    stateManager.tick();
    ((MiniGamePlayerWaitForAttackDirectionInput*)stateManager.mpCurState)->postTick(EDirection_RIGHT);
    stateManager.postTick();

    stateManager.preTick();
    CombatCharacter enemyCharacter = *stateManager.mWorldData.getStage()->mCombatManager.getFromAllCharacters(1);
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_PLAYER_COMPLETE_ACTION_ATTACK);
    stateManager.undo();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_PLAYER_WAIT_FOR_ATTACK_DIRECTION_INPUT);
    ASSERT_EQ(prevCharacter, *stateManager.mpCurState->mData.getCharacter());

    // player wait for attack direction input
    stateManager.preTick();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_PLAYER_WAIT_FOR_ATTACK_DIRECTION_INPUT);
    stateManager.tick();
    ((MiniGamePlayerWaitForAttackDirectionInput*)stateManager.mpCurState)->postTick(EDirection_RIGHT);
    stateManager.postTick();

    // player complete attack
    stateManager.preTick();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_PLAYER_COMPLETE_ACTION_ATTACK);
    for (int i = 0; i <= stateManager.mData.mStateData.mTicksBeforeAction; i++)
    {
        stateManager.tick();
    }
    stateManager.postTick();

    // buffer
    stateManager.preTick();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_BUFFER);
    for (int i = 0; i <= stateManager.mData.mStateData.mTicksBeforeAction * 2; i++)
    {
        stateManager.tick();
    }
    stateManager.postTick();

    // enemy move character
    stateManager.preTick();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_ENEMY_MOVE_CHARACTER);
    ASSERT_EQ(stateManager.mData.mStateData.getCharacter(), stateManager.mWorldData.getStage()->mCombatManager.getFromAllCharacters(1));
    for (int i = 0; i <= stateManager.mData.mStateData.mTicksBeforeAction; i++)
    {
        stateManager.tick();
    }
    stateManager.postTick();

    // enemy take action
    stateManager.preTick();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_ENEMY_TAKE_ACTION);
    for (int i = 0; i <= stateManager.mData.mStateData.mTicksBeforeAction; i++)
    {
        stateManager.tick();
    }
    stateManager.postTick();

    // buffer
    stateManager.preTick();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_BUFFER);
    for (int i = 0; i <= stateManager.mData.mStateData.mTicksBeforeAction * 2; i++)
    {
        stateManager.tick();
    }
    stateManager.postTick();

    // player wait for move input
    stateManager.preTick();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_PLAYER_WAIT_FOR_MOVE_INPUT);
    stateManager.undo();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_PLAYER_WAIT_FOR_ATTACK_DIRECTION_INPUT);
    ASSERT_EQ(prevCharacter, *stateManager.mpCurState->mData.getCharacter());
    ASSERT_EQ(enemyCharacter, *stateManager.mWorldData.getStage()->mCombatManager.getFromAllCharacters(1));
}

TEST(MiniGameUndoTest, TestPlayerAttackSingleCharacterUndo)
{
    MiniGameWorldData mgWorldData = MiniGameWorldData(levelManager);
    MiniGameStateManager stateManager = MiniGameStateManager(keyboardData, mgWorldData, levelManager);

    setUpStage(mgWorldData);
    CombatManager& combatManager = mgWorldData.getStage()->mCombatManager;
    Grid& grid = mgWorldData.getStage()->mGrid;
    grid.createGrid(8, 8);
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(5, 4), mgEzraPreset));
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(1, 1), mgLotusPreset));
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(1, 4), mgRatPreset));
    grid.createPatternLookup(vPatternsInPlay);
    stateManager.start();

    ((MiniGamePlayerWaitForMoveInput*)stateManager.mpCurState)->moveToTile(*grid.findTile(5, 1));
    stateManager.preTick();
    stateManager.tick();
    stateManager.postTick();

    // player move state
    stateManager.preTick();
    stateManager.tick();
    stateManager.postTick();

    // player wait for action input
    stateManager.preTick();
    stateManager.tick();
    ((MiniGamePlayerWaitForActionInput*)stateManager.mpCurState)->postTick(EMiniGameState_PLAYER_WAIT_FOR_ATTACK_OPTION_INPUT);
    stateManager.postTick();

    // player wait for attack option input
    stateManager.preTick();
    stateManager.tick();
    CombatCharacter prevCharacter = *stateManager.mData.mStateData.getCharacter();
    ((MiniGamePlayerWaitForAttackOptionInput*)stateManager.mpCurState)->postTick(stateManager.mpCurState->mData.getCharacter()->mCombatMovementManager.getActionRef(3));
    stateManager.postTick();

    // player wait for attack character target input
    stateManager.preTick();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_PLAYER_WAIT_FOR_ATTACK_CHARACTER_INPUT);
    CombatCharacter prevLotus = *stateManager.mWorldData.getStage()->mCombatManager.getFromAllCharacters(1);
    stateManager.tick();
    ((MiniGamePlayerWaitForAttackCharacterInput*)stateManager.mpCurState)->postTick(stateManager.mWorldData.getStage()->mCombatManager.getFromAllCharacters(1));
    stateManager.postTick();

    // player complete attack
    stateManager.preTick();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_PLAYER_COMPLETE_ACTION_ATTACK);
    for (int i = 0; i <= stateManager.mData.mStateData.mTicksBeforeAction; i++)
    {
        stateManager.tick();
    }
    stateManager.postTick();

    // buffer
    stateManager.preTick();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_BUFFER);
    for (int i = 0; i <= stateManager.mData.mStateData.mTicksBeforeAction * 2; i++)
    {
        stateManager.tick();
    }
    stateManager.postTick();

    // player move character
    stateManager.preTick();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_PLAYER_WAIT_FOR_MOVE_INPUT);
    stateManager.undo();

    stateManager.preTick();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_PLAYER_WAIT_FOR_ATTACK_CHARACTER_INPUT);
    ASSERT_EQ(stateManager.mData.mStateData.getCharacter(), stateManager.mWorldData.getStage()->mCombatManager.getFromAllCharacters(0));
    ASSERT_EQ(*stateManager.mData.mStateData.getCharacter(), prevCharacter);
    ASSERT_EQ(prevLotus, *stateManager.mWorldData.getStage()->mCombatManager.getFromAllCharacters(1));

    stateManager.preTick();
    stateManager.undo();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_PLAYER_WAIT_FOR_ATTACK_OPTION_INPUT);
}

TEST(MiniGameUndoTest, TestPlayerAttackAllTilesUndo)
{
    MiniGameWorldData mgWorldData = MiniGameWorldData(levelManager);
    MiniGameStateManager stateManager = MiniGameStateManager(keyboardData, mgWorldData, levelManager);

    setUpStage(mgWorldData);
    CombatManager& combatManager = mgWorldData.getStage()->mCombatManager;
    Grid& grid = mgWorldData.getStage()->mGrid;
    grid.createGrid(8, 8);
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(5, 4), mgEzraPreset));
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(1, 1), mgLotusPreset));
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(1, 4), mgRatPreset));
    grid.createPatternLookup(vPatternsInPlay);
    stateManager.start();

    ((MiniGamePlayerWaitForMoveInput*)stateManager.mpCurState)->moveToTile(*grid.findTile(5, 1));
    stateManager.preTick();
    stateManager.tick();
    stateManager.postTick();

    // player move state
    stateManager.preTick();
    stateManager.tick();
    stateManager.postTick();

    // player wait for action input
    stateManager.preTick();
    stateManager.tick();
    ((MiniGamePlayerWaitForActionInput*)stateManager.mpCurState)->postTick(EMiniGameState_PLAYER_WAIT_FOR_ATTACK_OPTION_INPUT);
    stateManager.postTick();

    // player wait for attack option input
    stateManager.preTick();
    stateManager.tick();
    CombatCharacter prevCharacter = *stateManager.mData.mStateData.getCharacter();
    ((MiniGamePlayerWaitForAttackOptionInput*)stateManager.mpCurState)->postTick(stateManager.mpCurState->mData.getCharacter()->mCombatMovementManager.getActionRef(4));
    stateManager.postTick();

    // player complete attack
    stateManager.preTick();
    CombatCharacter enemyCharacter = *stateManager.mWorldData.getStage()->mCombatManager.getFromAllCharacters(1);
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_PLAYER_COMPLETE_ACTION_ATTACK);
    for (int i = 0; i <= stateManager.mData.mStateData.mTicksBeforeAction; i++)
    {
        stateManager.tick();
    }
    stateManager.postTick();

    // buffer
    stateManager.preTick();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_BUFFER);
    for (int i = 0; i <= stateManager.mData.mStateData.mTicksBeforeAction * 2; i++)
    {
        stateManager.tick();
    }
    stateManager.postTick();

    // player move character
    stateManager.preTick();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_PLAYER_WAIT_FOR_MOVE_INPUT);
    stateManager.undo();

    stateManager.preTick();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_PLAYER_WAIT_FOR_ATTACK_OPTION_INPUT);
    ASSERT_EQ(stateManager.mData.mStateData.getCharacter(), stateManager.mWorldData.getStage()->mCombatManager.getFromAllCharacters(0));
    ASSERT_EQ(*stateManager.mData.mStateData.getCharacter(), prevCharacter);
    ASSERT_EQ(enemyCharacter, *stateManager.mWorldData.getStage()->mCombatManager.getFromAllCharacters(1));
}

TEST(MiniGameUndoTest, TestStatusEffectUndo)
{
    MiniGameWorldData mgWorldData = MiniGameWorldData(levelManager);
    MiniGameStateManager stateManager = MiniGameStateManager(keyboardData, mgWorldData, levelManager);

    setUpStage(mgWorldData);
    CombatManager& combatManager = mgWorldData.getStage()->mCombatManager;
    Grid& grid = mgWorldData.getStage()->mGrid;
    grid.createGrid(8, 8);
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(1, 1), mgEzraPreset));
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(1, 4), mgStatusRatPrest));
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(4, 4), mgStatusRatPrest));
    grid.createPatternLookup(vPatternsInPlay);
    stateManager.start();

    ((MiniGamePlayerWaitForMoveInput*)stateManager.mpCurState)->moveToTile(*grid.findTile(1, 3));
    stateManager.preTick();
    stateManager.tick();
    stateManager.postTick();

    // player move state
    stateManager.preTick();
    stateManager.tick();
    stateManager.postTick();

    // player wait for action input
    stateManager.preTick();
    stateManager.tick();
    ((MiniGamePlayerWaitForActionInput*)stateManager.mpCurState)->postTick(EMiniGameState_PLAYER_WAIT_FOR_ATTACK_OPTION_INPUT);
    stateManager.postTick();

    // player wait for attack option input
    stateManager.preTick();
    stateManager.tick();
    CombatCharacter prevCharacter = *stateManager.mData.mStateData.getCharacter();
    ((MiniGamePlayerWaitForAttackOptionInput*)stateManager.mpCurState)->postTick(stateManager.mpCurState->mData.getCharacter()->mCombatMovementManager.getActionRef(0)); // attack up
    stateManager.postTick();

    // player complete attack
    stateManager.preTick();
    CombatCharacter enemyCharacter = *stateManager.mWorldData.getStage()->mCombatManager.getFromAllCharacters(1);
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_PLAYER_COMPLETE_ACTION_ATTACK);
    for (int i = 0; i <= stateManager.mData.mStateData.mTicksBeforeAction; i++)
    {
        stateManager.tick();
    }
    stateManager.postTick();
    ASSERT_EQ(stateManager.mWorldData.getStage()->mCombatManager.getFromAllCharacters(0)->getSnapshot().mBaseAttackDamageChange, 2);

    // buffer
    stateManager.preTick();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_BUFFER);
    for (int i = 0; i <= stateManager.mData.mStateData.mTicksBeforeAction * 2; i++)
    {
        stateManager.tick();
    }
    stateManager.postTick();

    // enemy move character
    stateManager.preTick();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_ENEMY_MOVE_CHARACTER);
    stateManager.undo();

    stateManager.preTick();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_PLAYER_WAIT_FOR_ATTACK_OPTION_INPUT);
    ASSERT_EQ(stateManager.mpCurState->mData.getCharacter()->getSnapshot().mBaseAttackDamageChange, 0);
    ASSERT_EQ(stateManager.mData.mStateData.getCharacter(), stateManager.mWorldData.getStage()->mCombatManager.getFromAllCharacters(0));
    ASSERT_EQ(*stateManager.mData.mStateData.getCharacter(), prevCharacter);
    ASSERT_EQ(enemyCharacter, *stateManager.mWorldData.getStage()->mCombatManager.getFromAllCharacters(1));


    // player wait for attack option input
    stateManager.preTick();
    stateManager.tick();
    CombatCharacter prevCharacter2 = *stateManager.mData.mStateData.getCharacter();
    ((MiniGamePlayerWaitForAttackOptionInput*)stateManager.mpCurState)->postTick(stateManager.mpCurState->mData.getCharacter()->mCombatMovementManager.getActionRef(0)); // attack up
    stateManager.postTick();

    // player complete attack
    stateManager.preTick();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_PLAYER_COMPLETE_ACTION_ATTACK);
    for (int i = 0; i <= stateManager.mData.mStateData.mTicksBeforeAction; i++)
    {
        stateManager.tick();
    }
    stateManager.postTick();
    ASSERT_EQ(stateManager.mWorldData.getStage()->mCombatManager.getFromAllCharacters(0)->getSnapshot().mBaseAttackDamageChange, 2);

    // buffer
    stateManager.preTick();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_BUFFER);
    for (int i = 0; i <= stateManager.mData.mStateData.mTicksBeforeAction * 2; i++)
    {
        stateManager.tick();
    }
    stateManager.postTick();

    // enemy move character
    stateManager.preTick();
    CombatCharacter enemyCharacter2 = *stateManager.mWorldData.getStage()->mCombatManager.getFromAllCharacters(1);
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_ENEMY_MOVE_CHARACTER);
    for (int i = 0; i <= stateManager.mData.mStateData.mTicksBeforeAction; i++)
    {
        stateManager.tick();
    }
    stateManager.postTick();


    // enemy take action
    stateManager.preTick();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_ENEMY_TAKE_ACTION);
    for (int i = 0; i <= stateManager.mData.mStateData.mTicksBeforeAction; i++)
    {
        stateManager.tick();
    }
    ASSERT_EQ(stateManager.mWorldData.getStage()->mCombatManager.getFromAllCharacters(1)->getSnapshot().getAttackDamageModifierChange(8), 2);
    ASSERT_EQ(stateManager.mWorldData.getStage()->mCombatManager.getFromAllCharacters(1)->getCurDamage(), 10);
    stateManager.postTick();

    stateManager.preTick();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_BUFFER);
    stateManager.undo();
    ASSERT_EQ(stateManager.mData.mCurStateEnum, EMiniGameState_PLAYER_WAIT_FOR_ATTACK_OPTION_INPUT);
    ASSERT_EQ(*stateManager.mpCurState->mData.getCharacter(), prevCharacter2);
    ASSERT_EQ(*stateManager.mWorldData.getStage()->mCombatManager.getFromAllCharacters(1), enemyCharacter2);
}