#include "gameInstance.h"

GameInstance::GameInstance()
{
	mWorldData.createLevelChunk();
}

void GameInstance::preTick()  { mGameStateManager.preTick(); }

void GameInstance::tick() { mGameStateManager.tick(); }

void GameInstance::postTick()
{
	mSettingsManager.mLastTextScale = mSettingsManager.mTextScale;
	mGameStateManager.postTick();
}


