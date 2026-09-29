#include <gtest/gtest.h>
#include "miniGameStateManager.h"
#include "miniGameWorldData.h"

const static LotusCombatPreset		mgLotusPreset = LotusCombatPreset();
const static RatCombatPreset		mgRatPreset = RatCombatPreset();
const static HidingRatCombatPreset  mgHidingRatPreset = HidingRatCombatPreset();

static KeyboardData keyboardData = KeyboardData();
static LevelManager levelManager = LevelManager();

static std::set<Pattern> vPatternsInPlay = { Pattern(ECombatActionGridPattern_CROSS, 2, 0),
                                             Pattern(ECombatActionGridPattern_CROSS, 1, 0),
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

TEST(MiniGameUndoTest, TestUndo)
{
    MiniGameWorldData mgWorldData = MiniGameWorldData(levelManager);
    MiniGameStateManager stateManager = MiniGameStateManager(keyboardData, mgWorldData, levelManager);

    setUpStage(mgWorldData);
    CombatManager& combatManager = mgWorldData.getStage()->mCombatManager;
    Grid& grid = mgWorldData.getStage()->mGrid;
    grid.createGrid(8, 8);
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(1, 1), mgLotusPreset));
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(1, 5), mgRatPreset));
    grid.createPatternLookup(vPatternsInPlay);
    stateManager.start();
    MiniGameEnemyMoveCharacter* pState = (MiniGameEnemyMoveCharacter*)stateManager.mpCurState;

    CombatCharacter prevCharacter = *pState->mData.getCharacter();
    ((MiniGamePlayerWaitForMoveInput*)pState)->moveToTile(*grid.findTile(1, 3));
    stateManager.preTick();
    stateManager.tick();
    stateManager.postTick();

    stateManager.preTick();
    stateManager.tick();
    stateManager.postTick();

    stateManager.preTick();
    stateManager.undo();
    ASSERT_EQ(prevCharacter, *pState->mData.getCharacter());

    pState = nullptr;
}