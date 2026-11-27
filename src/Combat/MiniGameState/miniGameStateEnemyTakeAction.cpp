#include "miniGameStateEnemyTakeAction.h"


MiniGameEnemyTakeAction::MiniGameEnemyTakeAction(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, mouseObjects, levelManager) { ; }

void MiniGameEnemyTakeAction::tick()
{
	if (mData.mTicks < mData.mTicksBeforeAction)
	{
		mData.mTicks += 1;
		if (mData.mTicks == int(mData.mTicksBeforeAction / 2))
		{
			planAction();
		}
	}
	else
	{
		performAction();
		postTick();
	}
}

void MiniGameEnemyTakeAction::planAction()
{
	switch (mData.getCharacter()->mCombatMovementManager.getCurActionBehavior())
	{
	case EActionBehavior_AGGRESSIVE_MELEE:
	case EActionBehavior_AGGRESSIVE_RANGED:
		planAggressiveAction();
		break;
	case EActionBehavior_DEFENSIVE_MELEE:
	case EActionBehavior_DEFENSIVE_RANGED:
		planDefensiveAction();
		break;
	case EActionBehavior_PACT_TACTICS:
	case EActionBehavior_SUPPORTIVE:
		planSupportiveAction();
		break;
	case EActionBehavior_CURIOUS:
		planUltraDefensiveAction();
		break;
	case EActionBehavior_LONER:
		planUltraAggressiveAction();
		break;
	default:
		SDL_assert(false);
		break;
	}
}

bool MiniGameEnemyTakeAction::shouldAction(const std::vector<Action*>& actions, float damageMultipler, float goodEffectsMultipler, float badEffectsMultipler)
{
	const CombatManager& combatManager = mWorldData.getStage()->mCombatManager;
	const Grid& grid = mWorldData.getStage()->mGrid;
	CombatMovementManager& movementManager = mData.getCharacter()->mCombatMovementManager;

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
		combatManager.preAttackMultipleTiles(*mData.getCharacter(), vpTilesToActionWithCharacters, *pAction, results);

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

	mData.mpCurAttack = pBestAction;
	mData.mvpTilesToAttack = vpBestTilesToAction;
	mData.mCurAttackDirection = actionDir;
	pBestAction = nullptr;
	vpBestTilesToAction.clear();
	return true;
}

bool MiniGameEnemyTakeAction::shouldAttack() { return shouldAction(mData.getCharacter()->mCombatMovementManager.getAttacks(), 2.0f, 1.0f, 1.0f); }

bool MiniGameEnemyTakeAction::shouldSupport() { return shouldAction(mData.getCharacter()->mCombatMovementManager.getSupports(), 1.0f, 2.0f, 1.5f); }

bool MiniGameEnemyTakeAction::shouldDefend()
{
	MiniGameStage* pStage = mWorldData.getStage();
	const Grid& grid = pStage->mGrid;
	const CombatManager& combatManager = pStage->mCombatManager;
	return !(onSafeTile(combatManager.getCurAlivePlayers(), *mData.getCharacter(), *mData.getCharacter()->mCombatMovementManager.getCurTile(), grid));
}

// can only heal if heal amount is greater than zero
bool MiniGameEnemyTakeAction::shouldHeal() { return mData.getCharacter()->getHealAmount() > 0 && mData.getCharacter()->returnIsLowHealth(); }


void MiniGameEnemyTakeAction::planUltraAggressiveAction()
{
	if (shouldAttack())
	{
		mData.mActionPlan = EMiniGameStateAction_ATTACK;
	}
	else if (shouldDefend())
	{
		mData.mActionPlan = EMiniGameStateAction_DEFEND;
	}
	else if (shouldHeal())
	{
		mData.mActionPlan = EMiniGameStateAction_HEAL;
	}
	else if (shouldSupport())
	{
		mData.mActionPlan = EMiniGameStateAction_ATTACK;
	}
	else
	{
		mData.mActionPlan = EMiniGameStateAction_PASS;
	}
}

void MiniGameEnemyTakeAction::planUltraDefensiveAction()
{
	if (shouldDefend())
	{
		mData.mActionPlan = EMiniGameStateAction_DEFEND;
	}
	else if (shouldHeal())
	{
		mData.mActionPlan = EMiniGameStateAction_HEAL;
	}
	else if (shouldAttack())
	{
		mData.mActionPlan = EMiniGameStateAction_ATTACK;
	}
	else if (shouldSupport())
	{
		mData.mActionPlan = EMiniGameStateAction_ATTACK;
	}
	else
	{
		mData.mActionPlan = EMiniGameStateAction_PASS;
	}
}

void MiniGameEnemyTakeAction::planAggressiveAction()
{
	if (shouldHeal())
	{
		mData.mActionPlan = EMiniGameStateAction_HEAL;
	}
	else if (shouldAttack())
	{
		mData.mActionPlan = EMiniGameStateAction_ATTACK;
	}
	else if (shouldDefend())
	{
		mData.mActionPlan = EMiniGameStateAction_DEFEND;
	}
	else if (shouldSupport())
	{
		mData.mActionPlan = EMiniGameStateAction_ATTACK;
	}
	else
	{
		mData.mActionPlan = EMiniGameStateAction_PASS;
	}
}

void MiniGameEnemyTakeAction::planDefensiveAction()
{
	if (shouldHeal())
	{
		mData.mActionPlan = EMiniGameStateAction_HEAL;
	}
	else if (shouldDefend())
	{
		mData.mActionPlan = EMiniGameStateAction_DEFEND;
	}
	else if (shouldAttack())
	{
		mData.mActionPlan = EMiniGameStateAction_ATTACK;
	}
	else if (shouldSupport())
	{
		mData.mActionPlan = EMiniGameStateAction_ATTACK;
	}
	else
	{
		mData.mActionPlan = EMiniGameStateAction_PASS;
	}
}

void MiniGameEnemyTakeAction::planSupportiveAction()
{
	if (shouldSupport())
	{
		mData.mActionPlan = EMiniGameStateAction_ATTACK;
	}
	else if (shouldHeal())
	{
		mData.mActionPlan = EMiniGameStateAction_HEAL;
	}
	else if (shouldDefend())
	{
		mData.mActionPlan = EMiniGameStateAction_DEFEND;
	}
	else if (shouldAttack())
	{
		mData.mActionPlan = EMiniGameStateAction_ATTACK;
	}
	else
	{
		mData.mActionPlan = EMiniGameStateAction_PASS;
	}
}

void MiniGameEnemyTakeAction::performAction()
{
	switch (mData.mActionPlan)
	{
	case EMiniGameStateAction_ATTACK:	performAttack();													break;
	case EMiniGameStateAction_DEFEND:	mData.getCharacter()->defend();										break;
	case EMiniGameStateAction_HEAL:		mData.getCharacter()->heal(mData.getCharacter()->getHealAmount());	break;
	case EMiniGameStateAction_PASS:		/*pass*/															break;
	default:
		SDL_assert(false);
	}
}

void MiniGameEnemyTakeAction::performAttack() { mWorldData.getStage()->mCombatManager.attackMultipleTiles(*mData.getCharacter(), mData.mvpTilesToAttack, *mData.mpCurAttack); }

void MiniGameEnemyTakeAction::postTick()
{
	mData.mpTileLastMovedTo = nullptr;
	mData.getCharacter()->mCombatMovementManager.cycleActionBehavior();
	setUpForBufferState();
}
