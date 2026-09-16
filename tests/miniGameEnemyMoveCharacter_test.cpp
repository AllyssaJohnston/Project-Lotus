#include <gtest/gtest.h>
#include "gameInstance.h"
#include "miniGameWorldData.h"

/*
* FRIEND_TEST(MiniGameEnemyMoveCharacterTest, GetMostAggressiveTile);
    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, GetMostDefensiveTile);
    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, GetPactTacticsTile);
    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, GetMostSupportiveTile);
    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, GetMostDamageTile);
    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, MoveCloserToCharacterType);
    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, MoveAwayFromCharacterType);
    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, FindPlayerTarget);
    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, ReturnEncirclingTiles);
    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, FindEncirclingPackMembers);
    FRIEND_TEST(MiniGameEnemyMoveCharacterTest, GetBestEncircleTile);
*/

const static LotusCombatPreset		mgLotusPreset = LotusCombatPreset();
const static RatCombatPreset		mgRatPreset = RatCombatPreset();

const static ImpassableTilePreset mgImpassiblePreset = ImpassableTilePreset();

static KeyboardData keyboardData = KeyboardData();
static LevelManager levelManager = LevelManager();

static void setUpStage(MiniGameWorldData& worldData)
{
    worldData.mvpMiniGameWorlds.push_back(new MiniGameWorld(0));
    worldData.mvpMiniGameWorlds[0]->mvpLevels.push_back(new MiniGameLevel(0));
    worldData.mvpMiniGameWorlds[0]->mvpLevels[0]->mvpStages.clear();
    worldData.mvpMiniGameWorlds[0]->mvpLevels[0]->mvpStages.push_back(new MiniGameStage(0, LevelData(0, 0, 0), LevelData(0, 0, 1)));
}

static void setUpState(MiniGameStateManager& stateManager, CombatCharacter* pEnemy)
{
    stateManager.start();
    stateManager.updateCurState(EMiniGameState_ENEMY_MOVE_CHARACTER);
    stateManager.mpCurState->mData.setCharacter(pEnemy, 1);
    pEnemy->mCombatMovementManager.setMoveTiles();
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
   
    // find tile that can attack the player from
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(1, 1), mgLotusPreset));
    combatManager.createCurAliveCharacterList();
    Tile* pTile = pState->getMostAggressiveTile(getPlayableTiles(*pEnemy, grid, combatManager), true);
    ASSERT_EQ(pTile, grid.findTile(1, 3));

    // find tile that can attack most players from
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(4, 5), mgLotusPreset));
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(5, 5), mgLotusPreset));
    combatManager.createCurAliveCharacterList();
    pTile = pState->getMostAggressiveTile(getPlayableTiles(*pEnemy, grid, combatManager), true);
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

    // can't attack player from any move tiles, move closer to player
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(7, 0), mgLotusPreset)); // unreachable player
    combatManager.createCurAliveCharacterList();
    Tile* pTile = pState->getMostAggressiveTile(getPlayableTiles(*pEnemy, grid, combatManager), true);
    ASSERT_EQ(pTile, grid.findTile(3, 5));

    // can't attack players from any move tiles, move closer to closest player
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(1, 0), mgLotusPreset)); // unreachable player
    combatManager.createCurAliveCharacterList();
    pTile = pState->getMostAggressiveTile(getPlayableTiles(*pEnemy, grid, combatManager), true);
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

    // can't attack player from any move tiles, move further from player
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(7, 0), mgLotusPreset)); // unreachable player
    combatManager.createCurAliveCharacterList();
    Tile* pTile = pState->getMostAggressiveTile(getPlayableTiles(*pEnemy, grid, combatManager), false);
    ASSERT_EQ(pTile, grid.findTile(1, 7));

    // can't attack player from any move tiles, move further from closest player
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(0, 0), mgLotusPreset)); // unreachable player
    combatManager.createCurAliveCharacterList();
    pTile = pState->getMostAggressiveTile(getPlayableTiles(*pEnemy, grid, combatManager), false);
    ASSERT_EQ(pTile, grid.findTile(1, 7));

    pTile = nullptr;
    pEnemy = nullptr;
    pState = nullptr;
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

    // valid defensive tiles
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(1, 0), mgLotusPreset));
    combatManager.createCurAliveCharacterList();
    Tile* pTile = pState->getMostDefensiveTile(getPlayableTiles(*pEnemy, grid, combatManager), true);
    ASSERT_EQ(pTile, grid.findTile(1, 3));

    pTile = pState->getMostDefensiveTile(getPlayableTiles(*pEnemy, grid, combatManager), false);
    ASSERT_EQ(pTile, grid.findTile(1, 7));

    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(4, 5), mgLotusPreset));
    combatManager.createCurAliveCharacterList();
    pTile = pState->getMostDefensiveTile(getPlayableTiles(*pEnemy, grid, combatManager), true);
    ASSERT_EQ(pTile, grid.findTile(2, 5));

    pTile = pState->getMostDefensiveTile(getPlayableTiles(*pEnemy, grid, combatManager), false);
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

    // no safe tile to move to, move towards closest player
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(1, 2), mgLotusPreset));
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(4, 2), mgLotusPreset));
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(4, 5), mgLotusPreset));
    combatManager.createCurAliveCharacterList();
    Tile* pTile = pState->getMostDefensiveTile(getPlayableTiles(*pEnemy, grid, combatManager), true);
    ASSERT_EQ(pTile, grid.findTile(3, 2));

    // no safe tile to move to, move away from closest player
    combatManager.createCurAliveCharacterList();
    pTile = pState->getMostDefensiveTile(getPlayableTiles(*pEnemy, grid, combatManager), false);
    ASSERT_EQ(pTile, grid.findTile(3, 5));


    pTile = nullptr;
    pEnemy = nullptr;
    pState = nullptr;
}

TEST(MiniGameEnemyMoveCharacterTest, FindPlayerTarget)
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

    // find player
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(1, 0), mgLotusPreset));
    combatManager.createCurAliveCharacterList();
    float outDist;
    CombatCharacter* pCharacter = getClosestCharacterType(combatManager, pEnemy->mCombatMovementManager.getCurTile(), ECombatCharacterType_PLAYER, outDist);
    ASSERT_EQ(pCharacter, combatManager.getFromAllCharacters(1));

    // find closer player
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(1, 1), mgLotusPreset));
    combatManager.createCurAliveCharacterList();
    pCharacter = pCharacter = getClosestCharacterType(combatManager, pEnemy->mCombatMovementManager.getCurTile(), ECombatCharacterType_PLAYER, outDist);
    ASSERT_EQ(pCharacter, combatManager.getFromAllCharacters(2));

    // find closest player
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(2, 5), mgLotusPreset));
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(1, 3), mgLotusPreset));
    combatManager.createCurAliveCharacterList();
    pCharacter = pCharacter = getClosestCharacterType(combatManager, pEnemy->mCombatMovementManager.getCurTile(), ECombatCharacterType_PLAYER, outDist);
    ASSERT_EQ(pCharacter, combatManager.getFromAllCharacters(3));

    pCharacter = nullptr;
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
    grid.createGrid(8, 8);
    CombatCharacter* pEnemy     = new CombatCharacter(*grid.findTile(2, 5), mgRatPreset);
    combatManager.addCharacter(0, pEnemy);
    CombatCharacter* pTarget    = new CombatCharacter(*grid.findTile(2, 4), mgLotusPreset);
    combatManager.addCharacter(0, pTarget);
    setUpState(stateManager, pEnemy);
    MiniGameEnemyMoveCharacter* pState = (MiniGameEnemyMoveCharacter*)stateManager.mpCurState;

    // find tiles 2.5 units from the target
    std::vector<Tile*> vpCircleTiles = pState->returnEncirclingTiles(*pTarget, getPlayableTiles(*pEnemy, grid, combatManager));
    std::vector<Tile*> vpExpectedTiles = { grid.findTile(2, 6), grid.findTile(0, 5), grid.findTile(4, 5)};
    ASSERT_EQ(vpCircleTiles, vpExpectedTiles);

    // find no tiles for target too far away
    pTarget = new CombatCharacter(*grid.findTile(2, 0), mgLotusPreset);
    combatManager.addCharacter(0, pTarget);
    combatManager.createCurAliveCharacterList();
    vpCircleTiles = pState->returnEncirclingTiles(*pTarget, getPlayableTiles(*pEnemy, grid, combatManager));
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
    grid.createGrid(8, 8);
    CombatCharacter* pEnemy = new CombatCharacter(*grid.findTile(2, 5), mgRatPreset);
    combatManager.addCharacter(0, pEnemy);
    CombatCharacter* pTarget = new CombatCharacter(*grid.findTile(2, 4), mgLotusPreset);
    combatManager.addCharacter(0, pTarget);
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(2, 6), mgRatPreset));
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(4, 4), mgRatPreset));
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(1, 7), mgRatPreset));
    setUpState(stateManager, pEnemy);
    MiniGameEnemyMoveCharacter* pState = (MiniGameEnemyMoveCharacter*)stateManager.mpCurState;

    // find encircling pack members
    std::vector<CombatCharacter*> vpPackMembers = pState->findEncirclingPackMembers(*pTarget);
    std::vector<CombatCharacter*> vpExpectedPackMembers = { combatManager.getFromAllCharacters(2), combatManager.getFromAllCharacters(3) };
    ASSERT_EQ(vpPackMembers, vpExpectedPackMembers);

    pTarget = nullptr;
    pEnemy = nullptr;
    pState = nullptr;
}