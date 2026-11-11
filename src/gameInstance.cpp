#include "gameInstance.h"

GameInstance::GameInstance()
{
	mWorldData.createLevelChunk();
}

void GameInstance::start()
{
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_SYSTEM, "Game start");
	mAudio.start();
	mMenuManager.setAudio(&mAudio);
}

void GameInstance::preTick()  { mGameStateManager.preTick(); }

void GameInstance::tick() { mGameStateManager.tick(); }

void GameInstance::postTick()
{
	SettingsManager::lastTextScale = SettingsManager::textScale;
	mGameStateManager.postTick();
	mAudio.pump();
	LoggingManager::get().writeToFile();
}

void GameInstance::exit()
{
	mAudio.shutdown();
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_SYSTEM, "Game exit");
}