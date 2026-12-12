#include "miniGameStatePlayerCompleteAction.h"

MiniGamePlayerCompleteActionAttack::MiniGamePlayerCompleteActionAttack(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, mouseObjects, levelManager) { ; }

void MiniGamePlayerCompleteActionAttack::tick()
{
	MiniGameState::tick();
	if (mData.mTicks < mData.mTicksBeforeAction)
	{
		mData.mTicks += 1;
	}
	else
	{
		attackTiles();
	}
}

void MiniGamePlayerCompleteActionAttack::attackTiles()
{
	CombatManager& combatManager = mWorldData.getStage()->mCombatManager;
	if (mData.mpTargetCharacter != nullptr)
	{
		combatManager.attack(*mData.getCharacter(), *mData.mpTargetCharacter, *mData.mpCurAttack);
	}
	else
	{
		const Grid& grid = mWorldData.getStage()->mGrid;
		CombatMovementManager& movementManager = mData.getCharacter()->mCombatMovementManager;
		std::vector <Tile* > vpTilesToAttack;
		if (mData.mvpTilesToAttack.size() > 0)
		{
			vpTilesToAttack = mData.mvpTilesToAttack;
		}
		else
		{
			vpTilesToAttack = grid.getPatternTiles(*movementManager.getCurTile(), mData.mpCurAttack->mPattern, mData.mCurAttackDirection);
		}
		combatManager.attackMultipleTiles(*mData.getCharacter(), vpTilesToAttack, *mData.mpCurAttack);
	}
	postTick();
}

void MiniGamePlayerCompleteActionAttack::postTick()
{
	setUpForBufferState();
	mData.mActionPlan = EMiniGameStateAction_ATTACK;
}


MiniGamePlayerCompleteActionDefend::MiniGamePlayerCompleteActionDefend(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, mouseObjects, levelManager) { ; }

void MiniGamePlayerCompleteActionDefend::tick()
{
	mData.getCharacter()->defend();
	postTick();
}

void MiniGamePlayerCompleteActionDefend::postTick()
{
	setUpForBufferState();
	mData.mActionPlan = EMiniGameStateAction_DEFEND;
}


MiniGamePlayerCompleteActionHeal::MiniGamePlayerCompleteActionHeal(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, mouseObjects, levelManager) { ; }

void MiniGamePlayerCompleteActionHeal::tick()
{
	// self heal
	mData.getCharacter()->heal(mData.getCharacter()->getHealAmount());
	postTick();
}

void MiniGamePlayerCompleteActionHeal::postTick()
{
	setUpForBufferState();
	mData.mActionPlan = EMiniGameStateAction_HEAL;
}
