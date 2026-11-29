#include "miniGameStateBuffer.h"

MiniGameBuffer::MiniGameBuffer(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, mouseObjects, levelManager) { ; }

void MiniGameBuffer::tick()
{
	if (mData.mTicks < (mData.mTicksBeforeAction * 2))
	{
		mData.mTicks++;
	}
	else
	{
		postTick();
	}
}

void MiniGameBuffer::postTick()
{
	mData.mTicks = 0;

	mData.mActionPlan = EMiniGameStateAction_INVALID;

	mData.mpCurAttack = nullptr;
	mData.mvpTilesToAttack.clear();
	mData.mpTargetCharacter = nullptr;
	mData.mCurAttackDirection = EDirection_NONE;

	// check if game is over
	const MiniGameLevel& level = *mWorldData.getLevel();
	MiniGameStage& stage = *mWorldData.getStage();
	const GameOverStats& stats = stage.mCombatManager.getGameOverStats();

	if (stats.mGameOver)
	{
		mData.mNextMiniGameState = EMiniGameState_EXIT;
		if (!stats.mWonGame)
		{
			mData.mNeedToReset = true;
		}
		else
		{
			mLevelManager.mpNextLevelData = mWorldData.getNextLevelData(); // get next level
		}
		stage.resetStats();
	}
	else
	{
		mData.mNextMiniGameState = mData.mPostBufferGameState;
		changeGridFocalPoint(stage.mCombatManager, stage.mGrid, *mData.getCharacter(), mData.mvpCombinedCharacterVisionRangeTiles);
	}
	// continue game / set up for next time
	mData.mPostBufferGameState = EMiniGameState_INVALID;
}