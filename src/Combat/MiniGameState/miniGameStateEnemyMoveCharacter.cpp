#include "miniGameStateEnemyMoveCharacter.h"

MiniGameEnemyMoveCharacter::MiniGameEnemyMoveCharacter(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, mouseObjects, levelManager), mEnemyMovementSystemManager(worldData) { ; }

void MiniGameEnemyMoveCharacter::tick()
{
	MiniGameState::tick();
	if (mData.mTicks <= 0)
	{
		EnemyMovementSystemManagerResults results = EnemyMovementSystemManagerResults();
		mData.mpTileToMoveTo = mEnemyMovementSystemManager.getTileToMoveTo(*mData.getCharacter(), results);
		mData.mpTargetCharacter = results.mpTargetCharacter;
	}

	if (mData.mTicks < mData.mTicksBeforeAction)
	{
		mData.mTicks += 1;
	}
	else
	{
		mData.getCharacter()->mCombatMovementManager.setCurTile(mData.mpTileToMoveTo);
		mData.mTicks = 0;
		postTick();
	}
}

void MiniGameEnemyMoveCharacter::postTick()
{
	mData.mNextMiniGameState = EMiniGameState_ENEMY_TAKE_ACTION;
	mData.mpTileLastMovedTo = mData.mpTileToMoveTo;
	mData.mpTileToMoveTo = nullptr;
}


