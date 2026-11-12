#include "gameInstance.h"

GameInstance::GameInstance()
{
	mWorldData.createLevelChunk();
}

void GameInstance::start()
{
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_SYSTEM, "Game start");
	mAudioManager.start();
	mMenuManager.setAudio(&mAudioManager);
	mAudioManager.preload(mGameStateManager.mvpStates[EGameState_PLAY]->mCurBackgroundMusicDetails.mPath);
}



void GameInstance::preTick()  { mGameStateManager.preTick(); }

void GameInstance::tick() { mGameStateManager.tick(); }

void GameInstance::postTick()
{
	SettingsManager::lastTextScale = SettingsManager::textScale;
	mGameStateManager.postTick();
	mAudioManager.pump();
	LoggingManager::get().writeToFile();
}

void GameInstance::exit()
{
	mAudioManager.shutdown();
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_SYSTEM, "Game exit");
}