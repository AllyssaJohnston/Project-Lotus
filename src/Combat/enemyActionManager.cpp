#include "enemyActionManager.h"

EnemyActionManagerResults::~EnemyActionManagerResults()
{
	mpCurAttack = nullptr;
	mvpTilesToAttack.clear();
}


EMiniGameStateAction EnemyActionManager::planAction(CombatCharacter& curEnemy, const Grid& grid, const CombatManager& combatManager, EnemyActionManagerResults& results)
{
	switch (curEnemy.mCombatMovementManager.getCurActionBehavior())
	{
	case EActionBehavior_AGGRESSIVE_MELEE:
	case EActionBehavior_AGGRESSIVE_RANGED:
		return planAggressiveAction(curEnemy, grid, combatManager, results);
	case EActionBehavior_DEFENSIVE_MELEE:
	case EActionBehavior_DEFENSIVE_RANGED:
		return planDefensiveAction(curEnemy, grid, combatManager, results);
	case EActionBehavior_PACT_TACTICS:
	case EActionBehavior_SUPPORTIVE:
		return planSupportiveAction(curEnemy, grid, combatManager, results);
	case EActionBehavior_CURIOUS:
		return planUltraDefensiveAction(curEnemy, grid, combatManager, results);
	case EActionBehavior_LONER:
		return planUltraAggressiveAction(curEnemy, grid, combatManager, results);
	default:
		SDL_assert(false);
		return EMiniGameStateAction_DEFEND;
	}
}

bool EnemyActionManager::shouldAction(CombatCharacter& curEnemy, const Grid& grid, const CombatManager& combatManager, EnemyActionManagerResults& results, const std::vector<Action*>& actions, float damageMultipler, float goodEffectsMultipler, float badEffectsMultipler)
{
	const CombatMovementManager& movementManager = curEnemy.mCombatMovementManager;

	Action* pBestAction = nullptr;
	std::vector<Tile*> vpBestTilesToAction;
	EDirection actionDir = EDirection_NONE;
	float bestActionScore = 0.0f;

	// figure out if enemy can attack any characters
	// choose the attack with the highest damage output
	for (Action* pAction : actions)
	{
		if (!pAction->canUse())
		{
			continue;
		}
		EDirection curBestDirection = EDirection_INVALID;
		std::vector <Tile*> vpTilesToActionWithCharacters = getActionTiles(combatManager, grid, *movementManager.getCurTile(), *pAction, curBestDirection, movementManager.mVisionPattern);

		PreAttackResults results{ PreAttackResults() };
		combatManager.preAttackMultipleTiles(curEnemy, vpTilesToActionWithCharacters, *pAction, results);

		const float curActionScore = (float)results.mDamageOutput * damageMultipler + (float)results.mGoodSpecialEffectBonus * goodEffectsMultipler - (float)results.mBadSpecialEffectPenalty * badEffectsMultipler;
		if (curActionScore > bestActionScore)
		{
			bestActionScore = curActionScore;
			vpBestTilesToAction = vpTilesToActionWithCharacters;
			pBestAction = pAction;
			actionDir = curBestDirection;
		}
		vpTilesToActionWithCharacters.clear();
	}

	if (vpBestTilesToAction.size() == 0 || pBestAction == nullptr)
	{
		return false;
	}

	results.mpCurAttack = pBestAction;
	results.mvpTilesToAttack = vpBestTilesToAction;
	results.mCurAttackDirection = actionDir;
	pBestAction = nullptr;
	vpBestTilesToAction.clear();
	return true;
}

bool EnemyActionManager::shouldAttack(CombatCharacter& curEnemy, const Grid& grid, const CombatManager& combatManager, EnemyActionManagerResults& results)  { return shouldAction(curEnemy, grid, combatManager, results, curEnemy.mCombatMovementManager.getAttacks(),  2.0f, 1.0f, 1.0f); }

bool EnemyActionManager::shouldSupport(CombatCharacter& curEnemy, const Grid& grid, const CombatManager& combatManager, EnemyActionManagerResults& results) { return shouldAction(curEnemy, grid, combatManager, results, curEnemy.mCombatMovementManager.getSupports(), 1.0f, 2.0f, 1.5f); }

bool EnemyActionManager::shouldDefend(const CombatCharacter& curEnemy, const Grid& grid, const CombatManager& combatManager) { return !(onSafeTile(combatManager.getCurAlivePlayers(), curEnemy, *curEnemy.mCombatMovementManager.getCurTile(), grid)); }

// can only heal if heal amount is greater than zero
bool EnemyActionManager::shouldHeal(const CombatCharacter& curEnemy, const Grid& grid, const CombatManager& combatManager) { return curEnemy.getHealAmount() > 0 && curEnemy.returnIsLowHealth(); }


EMiniGameStateAction EnemyActionManager::planUltraAggressiveAction(CombatCharacter& curEnemy, const Grid& grid, const CombatManager& combatManager, EnemyActionManagerResults& results)
{
	if (shouldAttack(curEnemy, grid, combatManager, results))
	{
		return EMiniGameStateAction_ATTACK;
	}
	else if (shouldDefend(curEnemy, grid, combatManager))
	{
		return EMiniGameStateAction_DEFEND;
	}
	else if (shouldHeal(curEnemy, grid, combatManager))
	{
		return EMiniGameStateAction_HEAL;
	}
	else if (shouldSupport(curEnemy, grid, combatManager, results))
	{
		return EMiniGameStateAction_ATTACK;
	}
	else
	{
		return EMiniGameStateAction_PASS;
	}
}

EMiniGameStateAction EnemyActionManager::planUltraDefensiveAction(CombatCharacter& curEnemy, const Grid& grid, const CombatManager& combatManager, EnemyActionManagerResults& results)
{
	if (shouldDefend(curEnemy, grid, combatManager))
	{
		return EMiniGameStateAction_DEFEND;
	}
	else if (shouldHeal(curEnemy, grid, combatManager))
	{
		return EMiniGameStateAction_HEAL;
	}
	else if (shouldAttack(curEnemy, grid, combatManager, results))
	{
		return EMiniGameStateAction_ATTACK;
	}
	else if (shouldSupport(curEnemy, grid, combatManager, results))
	{
		return EMiniGameStateAction_ATTACK;
	}
	else
	{
		return EMiniGameStateAction_PASS;
	}
}

EMiniGameStateAction EnemyActionManager::planAggressiveAction(CombatCharacter& curEnemy, const Grid& grid, const CombatManager& combatManager, EnemyActionManagerResults& results)
{
	if (shouldHeal(curEnemy, grid, combatManager))
	{
		return EMiniGameStateAction_HEAL;
	}
	else if (shouldAttack(curEnemy, grid, combatManager, results))
	{
		return EMiniGameStateAction_ATTACK;
	}
	else if (shouldDefend(curEnemy, grid, combatManager))
	{
		return EMiniGameStateAction_DEFEND;
	}
	else if (shouldSupport(curEnemy, grid, combatManager, results))
	{
		return EMiniGameStateAction_ATTACK;
	}
	else
	{
		return EMiniGameStateAction_PASS;
	}
}

EMiniGameStateAction EnemyActionManager::planDefensiveAction(CombatCharacter& curEnemy, const Grid& grid, const CombatManager& combatManager, EnemyActionManagerResults& results)
{
	if (shouldHeal(curEnemy, grid, combatManager))
	{
		return EMiniGameStateAction_HEAL;
	}
	else if (shouldDefend(curEnemy, grid, combatManager))
	{
		return EMiniGameStateAction_DEFEND;
	}
	else if (shouldAttack(curEnemy, grid, combatManager, results))
	{
		return EMiniGameStateAction_ATTACK;
	}
	else if (shouldSupport(curEnemy, grid, combatManager, results))
	{
		return EMiniGameStateAction_ATTACK;
	}
	else
	{
		return EMiniGameStateAction_PASS;
	}
}

EMiniGameStateAction EnemyActionManager::planSupportiveAction(CombatCharacter& curEnemy, const Grid& grid, const CombatManager& combatManager, EnemyActionManagerResults& results)
{
	if (shouldSupport(curEnemy, grid, combatManager, results))
	{
		return EMiniGameStateAction_ATTACK;
	}
	else if (shouldHeal(curEnemy, grid, combatManager))
	{
		return EMiniGameStateAction_HEAL;
	}
	else if (shouldDefend(curEnemy, grid, combatManager))
	{
		return EMiniGameStateAction_DEFEND;
	}
	else if (shouldAttack(curEnemy, grid, combatManager, results))
	{
		return EMiniGameStateAction_ATTACK;
	}
	else
	{
		return EMiniGameStateAction_PASS;
	}
}