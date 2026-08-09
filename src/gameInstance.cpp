#include "gameInstance.h"

GameInstance::GameInstance()
{
	mWorldData.createLevelChunk();
}

void GameInstance::start()
{
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_SYSTEM, "Game start");
}

void GameInstance::preTick()  { mGameStateManager.preTick(); }

void GameInstance::tick() { mGameStateManager.tick(); }

void GameInstance::postTick()
{
	SettingsManager::lastTextScale = SettingsManager::textScale;
	mGameStateManager.postTick();
	LoggingManager::get().writeToFile();
}

void GameInstance::exit()
{
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_SYSTEM, "Game exit");
}