#pragma once
#include <vector>
#include "Attack/combatAttack.h"
#include "Character/combatCharacter.h"
#include "grid.h"
#include "combatManager.h"
#include "miniGameStateHelpers.h"

struct EnemyActionManagerResults
{
    Action* mpCurAttack = nullptr;
    std::vector<Tile*> mvpTilesToAttack{};
    EDirection mCurAttackDirection = EDirection_INVALID;

    ~EnemyActionManagerResults();
};

class EnemyActionManager
{
public:
    EMiniGameStateAction planAction(CombatCharacter& curEnemy, const Grid& grid, const CombatManager& combatManager, EnemyActionManagerResults& results);

private:
    EMiniGameStateAction planUltraAggressiveAction(CombatCharacter& curEnemy, const Grid& grid, const CombatManager& combatManager, EnemyActionManagerResults& results);

    EMiniGameStateAction planUltraDefensiveAction(CombatCharacter& curEnemy, const Grid& grid, const CombatManager& combatManager, EnemyActionManagerResults& results);

    EMiniGameStateAction planAggressiveAction(CombatCharacter& curEnemy, const Grid& grid, const CombatManager& combatManager, EnemyActionManagerResults& results);

    EMiniGameStateAction planDefensiveAction(CombatCharacter& curEnemy, const Grid& grid, const CombatManager& combatManager, EnemyActionManagerResults& results);

    EMiniGameStateAction planSupportiveAction(CombatCharacter& curEnemy, const Grid& grid, const CombatManager& combatManager, EnemyActionManagerResults& results);

    bool shouldAction(CombatCharacter& curEnemy, const Grid& grid, const CombatManager& combatManager, EnemyActionManagerResults& results, const std::vector<Action*>& actions, float damageMultipler, float goodEffectsMultipler, float badEffectsMultipler);

    bool shouldAttack(CombatCharacter& curEnemy, const Grid& grid, const CombatManager& combatManager, EnemyActionManagerResults& results);

    bool shouldSupport(CombatCharacter& curEnemy, const Grid& grid, const CombatManager& combatManager, EnemyActionManagerResults& results);

    bool shouldDefend(const CombatCharacter& curEnemy, const Grid& grid, const CombatManager& combatManager);

    bool shouldHeal(const CombatCharacter& curEnemy, const Grid& grid, const CombatManager& combatManager);
};