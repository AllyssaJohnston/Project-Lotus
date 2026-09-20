#include <gtest/gtest.h>
#include "miniGameStateHelpers.h"
#include "miniGameWorldData.h"

const static LotusCombatPreset		mgLotusPreset = LotusCombatPreset();
const static RatCombatPreset		mgRatPreset = RatCombatPreset();

TEST(MiniGameStateHelpersTest, GetClosestCharacterType)
{
    CombatManager combatManager = CombatManager();
    Grid grid = Grid();
    grid.createGrid(8, 8);
    CombatCharacter* pEnemy = new CombatCharacter(*grid.findTile(1, 5), mgRatPreset);
    combatManager.addCharacter(0, pEnemy);

    // find player
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(1, 0), mgLotusPreset));
    combatManager.createCurAliveCharacterList();
    float outDist;
    CombatCharacter* pCharacter = getClosestCharacterType(combatManager, *pEnemy->mCombatMovementManager.getCurTile(), ECombatCharacterType_PLAYER, outDist);
    ASSERT_EQ(pCharacter, combatManager.getFromAllCharacters(1));

    // find closer player
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(1, 1), mgLotusPreset));
    combatManager.createCurAliveCharacterList();
    pCharacter = pCharacter = getClosestCharacterType(combatManager, *pEnemy->mCombatMovementManager.getCurTile(), ECombatCharacterType_PLAYER, outDist);
    ASSERT_EQ(pCharacter, combatManager.getFromAllCharacters(2));

    // find closest player
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(2, 5), mgLotusPreset));
    combatManager.addCharacter(0, new CombatCharacter(*grid.findTile(1, 3), mgLotusPreset));
    combatManager.createCurAliveCharacterList();
    pCharacter = pCharacter = getClosestCharacterType(combatManager, *pEnemy->mCombatMovementManager.getCurTile(), ECombatCharacterType_PLAYER, outDist);
    ASSERT_EQ(pCharacter, combatManager.getFromAllCharacters(3));

    pCharacter = nullptr;
    pEnemy = nullptr;
}