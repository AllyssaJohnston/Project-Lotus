#include "miniGameStatePlayerWaitForActionInput.h"

MiniGamePlayerWaitForActionInput::MiniGamePlayerWaitForActionInput(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, mouseObjects, levelManager) { ; }

void MiniGamePlayerWaitForActionInput::postTick(const EMiniGameState nextStateEnum)
{
	if (nextStateEnum == EMiniGameState_BUFFER)
	{
		setUpForBufferState();
	}
	mData.mNextMiniGameState = nextStateEnum;
}



MiniGamePlayerWaitForAttackOptionInput::MiniGamePlayerWaitForAttackOptionInput(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, mouseObjects, levelManager) { ; }

void MiniGamePlayerWaitForAttackOptionInput::postTick(Action& attack)
{
	mData.mpCurAttack = &attack;
	switch (attack.mNumTilesAffected)
	{
	case ECombatNumTilesRange_ALL:
		mData.mCurAttackDirection = EDirection_ALL;
		mData.mNextMiniGameState = EMiniGameState_PLAYER_COMPLETE_ACTION_ATTACK;
		break;
	case ECombatNumTilesRange_DIRECTION:
		mData.mNextMiniGameState = EMiniGameState_PLAYER_WAIT_FOR_ATTACK_DIRECTION_INPUT;
		break;
	case ECombatNumTilesRange_ONE:
		if (attack.mPattern.mPatternType == ECombatActionGridPattern_WHOLE_GRID)
		{
			mData.mNextMiniGameState = EMiniGameState_PLAYER_WAIT_FOR_ATTACK_CHARACTER_INPUT;
			mData.mTargetCharacterType = mData.mpCurAttack->mActionTargetType;
		}
		else
		{
			mData.mCurAttackDirection = EDirection_ALL;
			mData.mNextMiniGameState = EMiniGameState_PLAYER_WAIT_FOR_ATTACK_TILE_INPUT;
		}
	}
}



MiniGamePlayerWaitForAttackDirectionInput::MiniGamePlayerWaitForAttackDirectionInput(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, mouseObjects, levelManager) { ; }

void MiniGamePlayerWaitForAttackDirectionInput::postTick(const EDirection curAttackDirection)
{
	mData.mCurAttackDirection = curAttackDirection;
	mData.mNextMiniGameState = EMiniGameState_PLAYER_COMPLETE_ACTION_ATTACK;
}


MiniGamePlayerWaitForAttackTileInput::MiniGamePlayerWaitForAttackTileInput(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, mouseObjects, levelManager) { ; }

void MiniGamePlayerWaitForAttackTileInput::selectTile(Tile* pTile)
{
	Grid& grid = mWorldData.getStage()->mGrid;
	CombatMovementManager& movementManager = mData.getCharacter()->mCombatMovementManager;
	if (pTile != nullptr && grid.withinPattern(*movementManager.getCurTile(), *pTile, mData.mpCurAttack->mPattern, mData.mCurAttackDirection))
	{
		pTile->setMode(ECombatTileMode_SELECTED);
		mData.mvpTilesToAttack = { pTile };
		postTick();
	}
	pTile = nullptr;
}

void MiniGamePlayerWaitForAttackTileInput::postTick() { mData.mNextMiniGameState = EMiniGameState_PLAYER_COMPLETE_ACTION_ATTACK; }


MiniGamePlayerWaitForAttackCharacterInput::MiniGamePlayerWaitForAttackCharacterInput(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, mouseObjects, levelManager) { ; }

void MiniGamePlayerWaitForAttackCharacterInput::postTick(CombatCharacter* pTarget)
{
	if (pTarget->mType == mData.mTargetCharacterType)
	{
		mData.mpTargetCharacter = pTarget;
		mData.mNextMiniGameState = EMiniGameState_PLAYER_COMPLETE_ACTION_ATTACK;
	}
}
