#include "miniGameStateEnemyTakeAction.h"


MiniGameEnemyTakeAction::MiniGameEnemyTakeAction(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, mouseObjects, levelManager) { ; }

void MiniGameEnemyTakeAction::tick()
{
	MiniGameState::tick();
	if (mData.mTicks < mData.mTicksBeforeAction)
	{
		mData.mTicks += 1;
		if (mData.mTicks == int(mData.mTicksBeforeAction / 2))
		{	
			EnemyActionManagerResults results{ EnemyActionManagerResults()};
			mData.mActionPlan = mEnemyActionManager.planAction(*mData.getCharacter(), mWorldData.getStage()->mGrid, mWorldData.getStage()->mCombatManager, results);
			mData.mpCurAttack = results.mpCurAttack;
			mData.mvpTilesToAttack = results.mvpTilesToAttack;
			mData.mCurAttackDirection = results.mCurAttackDirection;
		}
	}
	else
	{
		performAction();
		postTick();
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
