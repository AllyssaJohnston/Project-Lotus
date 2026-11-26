#include <gtest/gtest.h>
#include "miniGameStateManager.h"
#include "miniGameWorldData.h"

const static LotusCombatPreset		mgLotusPreset = LotusCombatPreset();
const static RatCombatPreset		mgRatPreset = RatCombatPreset();
const static HidingRatCombatPreset  mgHidingRatPreset = HidingRatCombatPreset();

static KeyboardData keyboardData = KeyboardData();
static LevelManager levelManager = LevelManager();

static std::set<Pattern> vPatternsInPlay = {    Pattern(ECombatActionGridPattern_CROSS, 2, 0),
                                                Pattern(ECombatActionGridPattern_CROSS, 1, 0),
                                                Pattern(ECombatActionGridPattern_SQUARE, 1, 0),
                                                Pattern(ECombatActionGridPattern_SQUARE, 2, 0),
                                                Pattern(ECombatActionGridPattern_CROSS, 3, 1),
                                                Pattern(ECombatActionGridPattern_CIRCLE, 6, 0),
                                                Pattern(ECombatActionGridPattern_WHOLE_GRID, 0, 0)};

static void setUpStage(MiniGameWorldData& worldData)
{
    worldData.mvpMiniGameWorlds.push_back(new MiniGameWorld(0));
    worldData.mvpMiniGameWorlds[0]->mvpLevels.push_back(new MiniGameLevel(0));
    worldData.mvpMiniGameWorlds[0]->mvpLevels[0]->mvpStages.clear();
    worldData.mvpMiniGameWorlds[0]->mvpLevels[0]->mvpStages.push_back(new MiniGameStage(LevelData(0, 0, 0), LevelData(0, 0, 1)));
}

static void setUpState(MiniGameStateManager& stateManager, CombatCharacter* pEnemy)
{
    Grid& grid = stateManager.mWorldData.getStage()->mGrid;
    grid.createPatternLookup(vPatternsInPlay);
    stateManager.start();
    stateManager.updateCurState(EMiniGameState_ENEMY_MOVE_CHARACTER);
    stateManager.mpCurState->mData.setCharacter(pEnemy, 1);
}

TEST(MiniGameEnemyMoveCharacterTest, GetMostAggressiveTile)
{
    MiniGameWorldData mgWorldData = MiniGameWorldData(levelManager);
    MiniGameStateManager stateManager = MiniGameStateManager(keyboardData, mgWorldData, levelManager);
    
    setUpStage(mgWorldData);
    CombatManager& combatManager = mgWorldData.getStage()->mCombatManager;
    Grid& grid = mgWorldData.getStage()->mGrid;
    grid.createGrid(8, 8);
    CombatCharacter* pEnemy = new CombatCharacter(*grid.findTile(1, 5), mgRatPreset);
    combatManager.addCharacter(0, pEnemy);
    setUpState(stateManager, pEnemy);
    MiniGameEnemyMoveCharacter* pState = (MiniGameEnemyMoveCharacter*)stateManager.mpCurState;
    EnemyMovementSystemManagerResults results{};
   
    // find tile that can attack the player from
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(1, 1), mgLotusPreset));
    combatManager.createCurCharacterLists();
    Tile* pTile = pState->mEnemyMovementSystemManager.aggressiveMeleeMove(*pEnemy, getPlayableMoveTiles(*pEnemy, grid, combatManager), results);
    ASSERT_EQ(pTile, grid.findTile(1, 3));

    // find tile that can attack most players from
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(4, 5), mgLotusPreset));
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(5, 5), mgLotusPreset));
    combatManager.createCurCharacterLists();
    pTile = pState->mEnemyMovementSystemManager.aggressiveMeleeMove(*pEnemy, getPlayableMoveTiles(*pEnemy, grid, combatManager), results);
    ASSERT_EQ(pTile, grid.findTile(3, 5));

    pTile = nullptr;
    pEnemy = nullptr;
    pState = nullptr;
}

TEST(MiniGameEnemyMoveCharacterTest, GetMostAggressiveMeleeTileWithUnreachablePlayers)
{
    MiniGameWorldData mgWorldData = MiniGameWorldData(levelManager);
    MiniGameStateManager stateManager = MiniGameStateManager(keyboardData, mgWorldData, levelManager);

    setUpStage(mgWorldData);
    CombatManager& combatManager = mgWorldData.getStage()->mCombatManager;
    Grid& grid = mgWorldData.getStage()->mGrid;
    grid.createGrid(8, 8);
    CombatCharacter* pEnemy = new CombatCharacter(*grid.findTile(1, 5), mgRatPreset);
    combatManager.addCharacter(0, pEnemy);
    setUpState(stateManager, pEnemy);
    MiniGameEnemyMoveCharacter* pState = (MiniGameEnemyMoveCharacter*)stateManager.mpCurState;
    EnemyMovementSystemManagerResults results{};

    // can't attack player from any move tiles, move closer to player
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(5, 2), mgLotusPreset)); // unreachable player
    combatManager.createCurCharacterLists();
    Tile* pTile = pState->mEnemyMovementSystemManager.aggressiveMeleeMove(*pEnemy, getPlayableMoveTiles(*pEnemy, grid, combatManager), results);
    ASSERT_EQ(pTile, grid.findTile(3, 5));

    // can't attack players from any move tiles, move closer to closest player
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(1, 0), mgLotusPreset)); // unreachable player
    combatManager.createCurCharacterLists();
    pTile = pState->mEnemyMovementSystemManager.aggressiveMeleeMove(*pEnemy, getPlayableMoveTiles(*pEnemy, grid, combatManager), results);
    ASSERT_EQ(pTile, grid.findTile(1, 3));

    pTile = nullptr;
    pEnemy = nullptr;
    pState = nullptr;
}

TEST(MiniGameEnemyMoveCharacterTest, GetMostAggressiveRangedTileWithUnreachablePlayers)
{
    MiniGameWorldData mgWorldData = MiniGameWorldData(levelManager);
    MiniGameStateManager stateManager = MiniGameStateManager(keyboardData, mgWorldData, levelManager);

    setUpStage(mgWorldData);
    CombatManager& combatManager = mgWorldData.getStage()->mCombatManager;
    Grid& grid = mgWorldData.getStage()->mGrid;
    grid.createGrid(8, 8);
    CombatCharacter* pEnemy = new CombatCharacter(*grid.findTile(1, 5), mgRatPreset);
    combatManager.addCharacter(0, pEnemy);
    setUpState(stateManager, pEnemy);
    MiniGameEnemyMoveCharacter* pState = (MiniGameEnemyMoveCharacter*)stateManager.mpCurState;
    EnemyMovementSystemManagerResults results{};

    // can't attack player from any move tiles, move further from player
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(5, 2), mgLotusPreset)); // unreachable player
    combatManager.createCurCharacterLists();
    Tile* pTile = pState->mEnemyMovementSystemManager.aggressiveRangedMove(*pEnemy, getPlayableMoveTiles(*pEnemy, grid, combatManager), results);
    ASSERT_EQ(pTile, grid.findTile(1, 7));


    // can't attack player from any move tiles, move further from closest player
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(6, 5), mgLotusPreset)); // unreachable player
    combatManager.createCurCharacterLists();
    pTile = pState->mEnemyMovementSystemManager.aggressiveRangedMove(*pEnemy, getPlayableMoveTiles(*pEnemy, grid, combatManager), results);
    ASSERT_EQ(pTile, grid.findTile(2, 5));

    pTile = nullptr;
    pEnemy = nullptr;
    pState = nullptr;
}

TEST(MiniGameEnemyMoveCharacterTest, GetAggressiveExploreTile)
{
    MiniGameWorldData mgWorldData = MiniGameWorldData(levelManager);
    MiniGameStateManager stateManager = MiniGameStateManager(keyboardData, mgWorldData, levelManager);

    setUpStage(mgWorldData);
    CombatManager& combatManager = mgWorldData.getStage()->mCombatManager;
    Grid& grid = mgWorldData.getStage()->mGrid;
    grid.createGrid(15, 15);
    CombatCharacter* pEnemy = new CombatCharacter(*grid.findTile(1, 5), mgRatPreset);
    combatManager.addCharacter(0, pEnemy);
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(7, 0), mgLotusPreset)); // unreachable unvisible player
    setUpState(stateManager, pEnemy);
    MiniGameEnemyMoveCharacter* pState = (MiniGameEnemyMoveCharacter*)stateManager.mpCurState;
    EnemyMovementSystemManagerResults results{};

    // melee
    // can't see player, move towards furthest chunk
    std::vector<int> chunkMem = { 0, 0, 1,  0, 0, 0,  0, 0, 1 };
    pEnemy->mCombatCharacterChunkMemory.setChunkMemory(chunkMem);

    bool playerInRange = pState->mEnemyMovementSystemManager.playersInSight(*pEnemy);
    ASSERT_FALSE(playerInRange);
    Tile* pTile = pState->mEnemyMovementSystemManager.exploreAggressiveMelee(*pEnemy, getPlayableMoveTiles(*pEnemy, grid, combatManager));
    ASSERT_EQ(pTile, grid.findTile(3, 5));

    // can't see player, move towards furthest chunk
    pTile = pState->mEnemyMovementSystemManager.exploreAggressiveRanged(*pEnemy, getPlayableMoveTiles(*pEnemy, grid, combatManager));
    ASSERT_EQ(pTile, grid.findTile(1, 7));

    chunkMem = { 0, 0, 0,  0, 0, 0,  0, 0, 1 };
    pEnemy->mCombatCharacterChunkMemory.setChunkMemory(chunkMem);
    // can't see player, move towards furthest chunk
    pTile = pState->mEnemyMovementSystemManager.exploreAggressiveRanged(*pEnemy, getPlayableMoveTiles(*pEnemy, grid, combatManager));
    ASSERT_EQ(pTile, grid.findTile(1, 7));

    chunkMem = { 0, 0, 0,  0, 1, 0,  0, 0, 0 };
    pEnemy->mCombatCharacterChunkMemory.setChunkMemory(chunkMem);
    // can't see player, move towards furthest chunk
    pTile = pState->mEnemyMovementSystemManager.exploreAggressiveRanged(*pEnemy, getPlayableMoveTiles(*pEnemy, grid, combatManager));
    ASSERT_EQ(pTile, grid.findTile(1, 7));
}


TEST(MiniGameEnemyMoveCharacterTest, GetMostDefensiveTile)
{
    MiniGameWorldData mgWorldData = MiniGameWorldData(levelManager);
    MiniGameStateManager stateManager = MiniGameStateManager(keyboardData, mgWorldData, levelManager);

    setUpStage(mgWorldData);
    CombatManager& combatManager = mgWorldData.getStage()->mCombatManager;
    Grid& grid = mgWorldData.getStage()->mGrid;
    grid.createGrid(8, 8);
    CombatCharacter* pEnemy = new CombatCharacter(*grid.findTile(1, 5), mgRatPreset);
    combatManager.addCharacter(0, pEnemy);
    setUpState(stateManager, pEnemy);
    MiniGameEnemyMoveCharacter* pState = (MiniGameEnemyMoveCharacter*)stateManager.mpCurState;
    EnemyMovementSystemManagerResults results{};

    // valid defensive tiles
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(1, 0), mgLotusPreset));
    combatManager.createCurCharacterLists();
    Tile* pTile = pState->mEnemyMovementSystemManager.defensiveMeleeMove(*pEnemy, getPlayableMoveTiles(*pEnemy, grid, combatManager), results);
    ASSERT_EQ(pTile, grid.findTile(1, 3));

    pTile = pState->mEnemyMovementSystemManager.defensiveRangedMove(*pEnemy, getPlayableMoveTiles(*pEnemy, grid, combatManager), results);
    ASSERT_EQ(pTile, grid.findTile(1, 7));

    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(4, 5), mgLotusPreset));
    combatManager.createCurCharacterLists();
    pTile = pState->mEnemyMovementSystemManager.defensiveMeleeMove(*pEnemy, getPlayableMoveTiles(*pEnemy, grid, combatManager), results);
    ASSERT_EQ(pTile, grid.findTile(2, 5));

    pTile = pState->mEnemyMovementSystemManager.defensiveRangedMove(*pEnemy, getPlayableMoveTiles(*pEnemy, grid, combatManager), results);
    ASSERT_EQ(pTile, grid.findTile(0, 5));

    pTile = nullptr;
    pEnemy = nullptr;
    pState = nullptr;
}

TEST(MiniGameEnemyMoveCharacterTest, GetMostDefensiveTileWhenNoSafeTiles)
{
    MiniGameWorldData mgWorldData = MiniGameWorldData(levelManager);
    MiniGameStateManager stateManager = MiniGameStateManager(keyboardData, mgWorldData, levelManager);

    setUpStage(mgWorldData);
    CombatManager& combatManager = mgWorldData.getStage()->mCombatManager;
    Grid& grid = mgWorldData.getStage()->mGrid;
    grid.createGrid(8, 8);
    CombatCharacter* pEnemy = new CombatCharacter(*grid.findTile(3, 3), mgRatPreset);
    combatManager.addCharacter(0, pEnemy);
    setUpState(stateManager, pEnemy);
    MiniGameEnemyMoveCharacter* pState = (MiniGameEnemyMoveCharacter*)stateManager.mpCurState;
    EnemyMovementSystemManagerResults results{};

    // no safe tile to move to, move towards closest player
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(1, 2), mgLotusPreset));
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(4, 2), mgLotusPreset));
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(4, 5), mgLotusPreset));
    combatManager.createCurCharacterLists();
    Tile* pTile = pState->mEnemyMovementSystemManager.defensiveMeleeMove(*pEnemy, getPlayableMoveTiles(*pEnemy, grid, combatManager), results);
    ASSERT_EQ(pTile, grid.findTile(3, 2));

    // no safe tile to move to, move away from closest player
    pTile = pState->mEnemyMovementSystemManager.defensiveRangedMove(*pEnemy, getPlayableMoveTiles(*pEnemy, grid, combatManager), results);
    ASSERT_EQ(pTile, grid.findTile(1, 3));


    pTile = nullptr;
    pEnemy = nullptr;
    pState = nullptr;
}

TEST(MiniGameEnemyMoveCharacterTest, GetDefenseExploreTile)
{
    MiniGameWorldData mgWorldData = MiniGameWorldData(levelManager);
    MiniGameStateManager stateManager = MiniGameStateManager(keyboardData, mgWorldData, levelManager);

    setUpStage(mgWorldData);
    CombatManager& combatManager = mgWorldData.getStage()->mCombatManager;
    Grid& grid = mgWorldData.getStage()->mGrid;
    grid.createGrid(8, 8);
    CombatCharacter* pEnemy = new CombatCharacter(*grid.findTile(1, 5), mgRatPreset);
    combatManager.addCharacter(0, pEnemy);
    setUpState(stateManager, pEnemy);
    MiniGameEnemyMoveCharacter* pState = (MiniGameEnemyMoveCharacter*)stateManager.mpCurState;
    EnemyMovementSystemManagerResults results{};

    // melee
    // can't see player, move towards furthest chunk
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(7, 0), mgLotusPreset)); // unreachable unvisible player
    combatManager.createCurCharacterLists();
    bool playerInRange = pState->mEnemyMovementSystemManager.playersInSight(*pEnemy);
    ASSERT_FALSE(playerInRange);
    Tile* pTile = pState->mEnemyMovementSystemManager.exploreDefensiveMelee(*pEnemy, getPlayableMoveTiles(*pEnemy, grid, combatManager));
    ASSERT_EQ(pTile, grid.findTile(1, 3));

    // can't see player, move towards furthest chunk
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(7, 0), mgLotusPreset)); // unreachable unvisible player
    combatManager.createCurCharacterLists();
    pTile = pState->mEnemyMovementSystemManager.exploreDefensiveRanged(*pEnemy, getPlayableMoveTiles(*pEnemy, grid, combatManager));
    ASSERT_EQ(pTile, grid.findTile(1, 3));
}


TEST(MiniGameEnemyMoveCharacterTest, GetMostSupportiveTile)
{
    MiniGameWorldData mgWorldData = MiniGameWorldData(levelManager);
    MiniGameStateManager stateManager = MiniGameStateManager(keyboardData, mgWorldData, levelManager);

    setUpStage(mgWorldData);
    CombatManager& combatManager = mgWorldData.getStage()->mCombatManager;
    Grid& grid = mgWorldData.getStage()->mGrid;
    grid.createGrid(8, 8);
    CombatCharacter* pEnemy = new CombatCharacter(*grid.findTile(1, 5), mgRatPreset);
    combatManager.addCharacter(0, pEnemy);
    setUpState(stateManager, pEnemy);
    MiniGameEnemyMoveCharacter* pState = (MiniGameEnemyMoveCharacter*)stateManager.mpCurState;
    EnemyMovementSystemManagerResults results{};

    // find tile that can support from
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(1, 1), mgLotusPreset));
    combatManager.createCurCharacterLists();
    Tile* pTile = pState->mEnemyMovementSystemManager.supportiveMove(*pEnemy, getPlayableMoveTiles(*pEnemy, grid, combatManager), results);
    ASSERT_EQ(pTile, grid.findTile(1, 7));

    // find tile that can suport from
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(4, 5), mgLotusPreset));
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(5, 5), mgLotusPreset));
    combatManager.createCurCharacterLists();
    pTile = pState->mEnemyMovementSystemManager.supportiveMove(*pEnemy, getPlayableMoveTiles(*pEnemy, grid, combatManager), results);
    ASSERT_EQ(pTile, grid.findTile(0, 5));

    pTile = nullptr;
    pEnemy = nullptr;
    pState = nullptr;
}

TEST(MiniGameEnemyMoveCharacterTest, GetMostSupportiveTileWithUnreachablePlayers)
{
    MiniGameWorldData mgWorldData = MiniGameWorldData(levelManager);
    MiniGameStateManager stateManager = MiniGameStateManager(keyboardData, mgWorldData, levelManager);

    setUpStage(mgWorldData);
    CombatManager& combatManager = mgWorldData.getStage()->mCombatManager;
    Grid& grid = mgWorldData.getStage()->mGrid;
    grid.createGrid(8, 8);
    CombatCharacter* pEnemy = new CombatCharacter(*grid.findTile(1, 5), mgRatPreset);
    combatManager.addCharacter(0, pEnemy);
    setUpState(stateManager, pEnemy);
    MiniGameEnemyMoveCharacter* pState = (MiniGameEnemyMoveCharacter*)stateManager.mpCurState;
    EnemyMovementSystemManagerResults results{};

    // can't attack player from any move tiles, move closer to player
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(5, 2), mgLotusPreset)); // unreachable player
    combatManager.createCurCharacterLists();
    Tile* pTile = pState->mEnemyMovementSystemManager.aggressiveMeleeMove(*pEnemy, getPlayableMoveTiles(*pEnemy, grid, combatManager), results);
    ASSERT_EQ(pTile, grid.findTile(3, 5));

    // can't attack players from any move tiles, move closer to closest player
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(1, 0), mgLotusPreset)); // unreachable player
    combatManager.createCurCharacterLists();
    pTile = pState->mEnemyMovementSystemManager.aggressiveMeleeMove(*pEnemy, getPlayableMoveTiles(*pEnemy, grid, combatManager), results);
    ASSERT_EQ(pTile, grid.findTile(1, 3));

    pTile = nullptr;
    pEnemy = nullptr;
    pState = nullptr;
}

TEST(MiniGameEnemyMoveCharacterTest, GetSupportiveExploreTile)
{
    MiniGameWorldData mgWorldData = MiniGameWorldData(levelManager);
    MiniGameStateManager stateManager = MiniGameStateManager(keyboardData, mgWorldData, levelManager);

    setUpStage(mgWorldData);
    CombatManager& combatManager = mgWorldData.getStage()->mCombatManager;
    Grid& grid = mgWorldData.getStage()->mGrid;
    grid.createGrid(8, 8);
    CombatCharacter* pEnemy = new CombatCharacter(*grid.findTile(1, 5), mgRatPreset);
    combatManager.addCharacter(0, pEnemy);
    setUpState(stateManager, pEnemy);
    MiniGameEnemyMoveCharacter* pState = (MiniGameEnemyMoveCharacter*)stateManager.mpCurState;
    EnemyMovementSystemManagerResults results{};


    // can't attack player from any move tiles, can't see player move towards furthest chunk
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(7, 0), mgLotusPreset)); // unreachable unvisible player
    combatManager.createCurCharacterLists();
    bool playerInRange = pState->mEnemyMovementSystemManager.playersInSight(*pEnemy);
    ASSERT_FALSE(playerInRange);
    Tile* pTile = pState->mEnemyMovementSystemManager.exploreSupportive(*pEnemy, getPlayableMoveTiles(*pEnemy, grid, combatManager));
    ASSERT_EQ(pTile, grid.findTile(1, 3));
}


TEST(MiniGameEnemyMoveCharacterTest, GetMaxActionDist)
{
    MiniGameWorldData mgWorldData = MiniGameWorldData(levelManager);
    MiniGameStateManager stateManager = MiniGameStateManager(keyboardData, mgWorldData, levelManager);

    setUpStage(mgWorldData);
    CombatManager& combatManager = mgWorldData.getStage()->mCombatManager;
    Grid& grid = mgWorldData.getStage()->mGrid;
    grid.createGrid(8, 8);
    CombatCharacter* pEnemy = new CombatCharacter(*grid.findTile(2, 5), mgRatPreset);
    combatManager.addCharacter(0, pEnemy);
    setUpState(stateManager, pEnemy);
    MiniGameEnemyMoveCharacter* pState = (MiniGameEnemyMoveCharacter*)stateManager.mpCurState;

    // find no tiles for target too far away
    float maxActionDist = pState->mEnemyMovementSystemManager.getMaxActionDist(*pEnemy);
    float expectedMaxActionDist = FLT_MAX;
    ASSERT_TRUE(std::abs(maxActionDist - expectedMaxActionDist) < .05f);

    pEnemy = new CombatCharacter(*grid.findTile(2, 6), mgHidingRatPreset);
    combatManager.addCharacter(0, pEnemy);
    pState->mData.setCharacter(pEnemy, 1);

    // different enemy with different action ranges
    maxActionDist = pState->mEnemyMovementSystemManager.getMaxActionDist(*pEnemy);
    expectedMaxActionDist = 2.0f;
    ASSERT_TRUE(std::abs(maxActionDist - expectedMaxActionDist) < .05f);

    // ignore actions that aren't usuable
    pEnemy->mCombatMovementManager.getActionRef(0).use();
    maxActionDist = pState->mEnemyMovementSystemManager.getMaxActionDist(*pEnemy);
    expectedMaxActionDist = 1.0f;
    ASSERT_TRUE(std::abs(maxActionDist - expectedMaxActionDist) < .05f);

    pEnemy = nullptr;
    pState = nullptr;
}

TEST(MiniGameEnemyMoveCharacterTest, ReturnEncirclingTiles)
{
    MiniGameWorldData mgWorldData = MiniGameWorldData(levelManager);
    MiniGameStateManager stateManager = MiniGameStateManager(keyboardData, mgWorldData, levelManager);

    setUpStage(mgWorldData);
    CombatManager& combatManager = mgWorldData.getStage()->mCombatManager;
    Grid& grid = mgWorldData.getStage()->mGrid;
    grid.createGrid(8, 12);
    CombatCharacter* pEnemy     = new CombatCharacter(*grid.findTile(2, 4), mgRatPreset);
    combatManager.addCharacter(0, pEnemy);
    CombatCharacter* pTarget    = new CombatCharacter(*grid.findTile(2, 7), mgLotusPreset);
    combatManager.addCharacter(0, pTarget);
    setUpState(stateManager, pEnemy);
    MiniGameEnemyMoveCharacter* pState = (MiniGameEnemyMoveCharacter*)stateManager.mpCurState;

    // find tiles 4.5 units from the target
    std::vector<Tile*> vpCircleTiles = pState->mEnemyMovementSystemManager.returnEncirclingTiles(*pEnemy, *pTarget, getPlayableMoveTiles(*pEnemy, grid, combatManager));
    std::vector<Tile*> vpExpectedTiles = { grid.findTile(0, 4), grid.findTile(2, 3), grid.findTile(4, 4)};
    ASSERT_EQ(vpCircleTiles, vpExpectedTiles);

    // find no tiles for target too far away
    pEnemy->mCombatMovementManager.setCurTile(grid.findTile(2, 0));
    vpCircleTiles = pState->mEnemyMovementSystemManager.returnEncirclingTiles(*pEnemy, *pTarget, getPlayableMoveTiles(*pEnemy, grid, combatManager));
    vpExpectedTiles.clear();
    ASSERT_EQ(vpCircleTiles, vpExpectedTiles);

    pTarget = nullptr;
    pEnemy = nullptr;
    pState = nullptr;
}

TEST(MiniGameEnemyMoveCharacterTest, FindEncirclingPackMembers)
{
    MiniGameWorldData mgWorldData = MiniGameWorldData(levelManager);
    MiniGameStateManager stateManager = MiniGameStateManager(keyboardData, mgWorldData, levelManager);

    setUpStage(mgWorldData);
    CombatManager& combatManager = mgWorldData.getStage()->mCombatManager;
    Grid& grid = mgWorldData.getStage()->mGrid;
    grid.createGrid(8, 12);
    CombatCharacter* pEnemy = new CombatCharacter(*grid.findTile(2, 4), mgRatPreset);
    combatManager.addCharacter(0, pEnemy);
    CombatCharacter* pTarget = new CombatCharacter(*grid.findTile(2, 7), mgLotusPreset);
    combatManager.addCharacter(0, pTarget);
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(2, 10), mgRatPreset));
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(5, 0), mgRatPreset));
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(6, 7), mgRatPreset));
    setUpState(stateManager, pEnemy);
    MiniGameEnemyMoveCharacter* pState = (MiniGameEnemyMoveCharacter*)stateManager.mpCurState;

    // find encircling pack members
    std::vector<CombatCharacter*> vpPackMembers = pState->mEnemyMovementSystemManager.findEncirclingPackMembers(*pEnemy, *pTarget);
    std::vector<CombatCharacter*> vpExpectedPackMembers = { combatManager.getFromAllCharacters(2), combatManager.getFromAllCharacters(4) };
    ASSERT_EQ(vpPackMembers, vpExpectedPackMembers);

    pTarget = nullptr;
    pEnemy = nullptr;
    pState = nullptr;
}

TEST(MiniGameEnemyMoveCharacterTest, GetBestEncircleTile)
{
    MiniGameWorldData mgWorldData = MiniGameWorldData(levelManager);
    MiniGameStateManager stateManager = MiniGameStateManager(keyboardData, mgWorldData, levelManager);

    setUpStage(mgWorldData);
    CombatManager& combatManager = mgWorldData.getStage()->mCombatManager;
    Grid& grid = mgWorldData.getStage()->mGrid;
    grid.createGrid(8, 12);
    CombatCharacter* pEnemy = new CombatCharacter(*grid.findTile(2, 4), mgRatPreset);
    combatManager.addCharacter(0, pEnemy);
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(2, 7), mgLotusPreset));
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(2, 11), mgRatPreset));
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(6, 7), mgRatPreset));
    setUpState(stateManager, pEnemy);
    MiniGameEnemyMoveCharacter* pState = (MiniGameEnemyMoveCharacter*)stateManager.mpCurState;

    std::vector<Tile*> vpCircleTiles = { grid.findTile(2, 3), grid.findTile(0, 4), grid.findTile(4, 4) };
    std::vector<CombatCharacter*> vpPackMembers = { combatManager.getFromAllCharacters(2), combatManager.getFromAllCharacters(3) };

    Tile* pEncircleTile = pState->mEnemyMovementSystemManager.getBestEncircleTile(*pEnemy, vpCircleTiles, vpPackMembers);
    Tile* pExpectedEncircleTile = grid.findTile(2, 3);
    ASSERT_EQ(pEncircleTile, pExpectedEncircleTile);
   
    pEnemy = nullptr;
    pState = nullptr;
}

TEST(MiniGameEnemyMoveCharacterTest, GetPackTacticsTile)
{
    MiniGameWorldData mgWorldData = MiniGameWorldData(levelManager);
    MiniGameStateManager stateManager = MiniGameStateManager(keyboardData, mgWorldData, levelManager);

    setUpStage(mgWorldData);
    CombatManager& combatManager = mgWorldData.getStage()->mCombatManager;
    Grid& grid = mgWorldData.getStage()->mGrid;
    grid.createGrid(8, 12);
    CombatCharacter* pEnemy = new CombatCharacter(*grid.findTile(2, 4), mgRatPreset);
    combatManager.addCharacter(0, pEnemy);
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(2, 7), mgLotusPreset));
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(2, 11), mgRatPreset));
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(6, 7), mgRatPreset));
    setUpState(stateManager, pEnemy);
    MiniGameEnemyMoveCharacter* pState = (MiniGameEnemyMoveCharacter*)stateManager.mpCurState;
    EnemyMovementSystemManagerResults results{};

    Tile* pEncircleTile = pState->mEnemyMovementSystemManager.getPackTacticsTile(*pEnemy, getPlayableMoveTiles(*pEnemy, grid, combatManager), results);
    Tile* pExpectedEncircleTile = grid.findTile(2, 3);
    ASSERT_EQ(pEncircleTile, pExpectedEncircleTile);

    pEnemy = nullptr;
    pState = nullptr;
}

TEST(MiniGameEnemyMoveCharacterTest, GetPackTacticsTileWithUnreachablePlayers)
{
    MiniGameWorldData mgWorldData = MiniGameWorldData(levelManager);
    MiniGameStateManager stateManager = MiniGameStateManager(keyboardData, mgWorldData, levelManager);

    setUpStage(mgWorldData);
    CombatManager& combatManager = mgWorldData.getStage()->mCombatManager;
    Grid& grid = mgWorldData.getStage()->mGrid;
    grid.createGrid(8, 8);
    CombatCharacter* pEnemy = new CombatCharacter(*grid.findTile(2, 0), mgHidingRatPreset);
    combatManager.addCharacter(0, pEnemy);
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(2, 6), mgLotusPreset));
    setUpState(stateManager, pEnemy);
    MiniGameEnemyMoveCharacter* pState = (MiniGameEnemyMoveCharacter*)stateManager.mpCurState;
    EnemyMovementSystemManagerResults results{};

    // can't encircle player, so move closer to it
    Tile* pEncircleTile = pState->mEnemyMovementSystemManager.getPackTacticsTile(*pEnemy, getPlayableMoveTiles(*pEnemy, grid, combatManager), results);
    ASSERT_EQ(pEncircleTile, grid.findTile(2, 1));

    pEnemy = nullptr;
    pState = nullptr;
}

TEST(MiniGameEnemyMoveCharacterTest, GetPackTacticsTileWhenNoPackMembers)
{
    MiniGameWorldData mgWorldData = MiniGameWorldData(levelManager);
    MiniGameStateManager stateManager = MiniGameStateManager(keyboardData, mgWorldData, levelManager);

    setUpStage(mgWorldData);
    CombatManager& combatManager = mgWorldData.getStage()->mCombatManager;
    Grid& grid = mgWorldData.getStage()->mGrid;
    grid.createGrid(8, 8);
    CombatCharacter* pEnemy = new CombatCharacter(*grid.findTile(2, 2), mgRatPreset);
    combatManager.addCharacter(0, pEnemy);
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(2, 5), mgLotusPreset));
    setUpState(stateManager, pEnemy);
    MiniGameEnemyMoveCharacter* pState = (MiniGameEnemyMoveCharacter*)stateManager.mpCurState;
    EnemyMovementSystemManagerResults results{};

    // no pack members to encircle with, so pick closest encircling tile
    Tile* pEncircleTile = pState->mEnemyMovementSystemManager.getPackTacticsTile(*pEnemy, getPlayableMoveTiles(*pEnemy, grid, combatManager), results);
    Tile* pExpectedEncircleTile = grid.findTile(2, 1);
    ASSERT_EQ(pEncircleTile, pExpectedEncircleTile);

    pEnemy = nullptr;
    pState = nullptr;
}

TEST(MiniGameEnemyMoveCharacterTest, GetPackTacticsTileWhenNoSpacing)
{
    MiniGameWorldData mgWorldData = MiniGameWorldData(levelManager);
    MiniGameStateManager stateManager = MiniGameStateManager(keyboardData, mgWorldData, levelManager);

    setUpStage(mgWorldData);
    CombatManager& combatManager = mgWorldData.getStage()->mCombatManager;
    Grid& grid = mgWorldData.getStage()->mGrid;
    grid.createGrid(8, 18);
    CombatCharacter* pEnemy = new CombatCharacter(*grid.findTile(4, 2), mgRatPreset);
    combatManager.addCharacter(0, pEnemy);
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(5, 6), mgLotusPreset));
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(3, 3), mgRatPreset));
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(1, 6), mgRatPreset));
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(5, 11), mgRatPreset));
    setUpState(stateManager, pEnemy);
    MiniGameEnemyMoveCharacter* pState = (MiniGameEnemyMoveCharacter*)stateManager.mpCurState;
    EnemyMovementSystemManagerResults results{};

    // can't space between all pack members, so move further away from closest one to attempt to space out
    Tile* pEncircleTile = pState->mEnemyMovementSystemManager.getPackTacticsTile(*pEnemy, getPlayableMoveTiles(*pEnemy, grid, combatManager), results);
    Tile* pExpectedEncircleTile = grid.findTile(5, 2);
    ASSERT_EQ(pEncircleTile, pExpectedEncircleTile);

    pEnemy = nullptr;
    pState = nullptr;
}

TEST(MiniGameEnemyMoveCharacterTest, GetPackTacticsExploreTile)
{
    MiniGameWorldData mgWorldData = MiniGameWorldData(levelManager);
    MiniGameStateManager stateManager = MiniGameStateManager(keyboardData, mgWorldData, levelManager);

    setUpStage(mgWorldData);
    CombatManager& combatManager = mgWorldData.getStage()->mCombatManager;
    Grid& grid = mgWorldData.getStage()->mGrid;
    grid.createGrid(8, 8);
    CombatCharacter* pEnemy = new CombatCharacter(*grid.findTile(2, 0), mgHidingRatPreset);
    combatManager.addCharacter(0, pEnemy);
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(2, 7), mgLotusPreset));
    setUpState(stateManager, pEnemy);
    MiniGameEnemyMoveCharacter* pState = (MiniGameEnemyMoveCharacter*)stateManager.mpCurState;
    EnemyMovementSystemManagerResults results{};

    // can't encircle player, and can't see player so towards futhest chunk
    Tile* pEncircleTile = pState->mEnemyMovementSystemManager.explorePackTactics(*pEnemy, getPlayableMoveTiles(*pEnemy, grid, combatManager));
    ASSERT_EQ(pEncircleTile, grid.findTile(3, 1));
}


TEST(MiniGameEnemyMoveCharacterTest, GetExplorationTiles)
{
    MiniGameWorldData mgWorldData = MiniGameWorldData(levelManager);
    MiniGameStateManager stateManager = MiniGameStateManager(keyboardData, mgWorldData, levelManager);

    setUpStage(mgWorldData);
    CombatManager& combatManager = mgWorldData.getStage()->mCombatManager;
    Grid& grid = mgWorldData.getStage()->mGrid;
    grid.createGrid(25, 25);
    CombatCharacter* pEnemy = new CombatCharacter(*grid.findTile(1, 8), mgRatPreset);
    combatManager.addCharacter(0, pEnemy);
    setUpState(stateManager, pEnemy);
    MiniGameEnemyMoveCharacter* pState = (MiniGameEnemyMoveCharacter*)stateManager.mpCurState;


    std::vector<int> chunkMem = { 0, 0, 0, 1, 1,  0, 0, 0, 1, 1,  0, 0, 0, 0, 0,  0, 0, 0, 0, 0,  0, 0, 0, 1, 1 };
    pEnemy->mCombatCharacterChunkMemory.setChunkMemory(chunkMem);

    Tile* pTile = pState->mEnemyMovementSystemManager.getBestExploreTile(*pEnemy, getPlayableMoveTiles(*pEnemy, grid, combatManager)); // move towards furthest chunk
    ASSERT_EQ(pTile, grid.findTile(3, 8));
    pEnemy->mCombatMovementManager.setCurTile(pTile);
 
    pTile = nullptr;
    pEnemy = nullptr;
    pState = nullptr;
}