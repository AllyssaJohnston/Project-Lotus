#include "miniGameStateCharacterStunned.h"

MiniGameCharacterStunned::MiniGameCharacterStunned(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, mouseObjects, levelManager) { ; }

void MiniGameCharacterStunned::tick()
{
	MiniGameState::tick();
	if (mData.mTicks < mData.mTicksBeforeAction)
	{
		mData.mTicks++;
	}
	else
	{
		postTick();
	}
}

void MiniGameCharacterStunned::postTick() { setUpForBufferState(); }