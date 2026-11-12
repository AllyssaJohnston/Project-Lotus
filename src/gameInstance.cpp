#include "gameInstance.h"

namespace
{
	const char* kPlayMusicPath = "./Audio/playMusic.wav";
	const int kPlayMusicPriority = 0;
	const float kPlayMusicVolume = 0.6f;
}

GameInstance::GameInstance()
{
	mWorldData.createLevelChunk();
}

void GameInstance::start()
{
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_SYSTEM, "Game start");
	mAudio.start();
	mMenuManager.setAudio(&mAudio);
	mAudio.preload(kPlayMusicPath);
	syncPlayMusic();
	mPlayMusicState = mGameStateManager.mData.mCurStateEnum;
}

void GameInstance::syncPlayMusic()
{
	const bool inPlay = mGameStateManager.mData.mCurStateEnum == EGameState_PLAY;
	if (inPlay)
	{
		if (!mPlayMusic.isValid())
		{
			mPlayMusic = mAudio.play(kPlayMusicPath, kPlayMusicPriority, true, kPlayMusicVolume);
		}
	}
	else if (mPlayMusic.isValid())
	{
		mAudio.stop(mPlayMusic);
		mPlayMusic = {};
	}
}

void GameInstance::preTick()  { mGameStateManager.preTick(); }

void GameInstance::tick() { mGameStateManager.tick(); }

void GameInstance::postTick()
{
	SettingsManager::lastTextScale = SettingsManager::textScale;
	mGameStateManager.postTick();
	if (mGameStateManager.mData.mCurStateEnum != mPlayMusicState)
	{
		syncPlayMusic();
		mPlayMusicState = mGameStateManager.mData.mCurStateEnum;
	}
	mAudio.pump();
	LoggingManager::get().writeToFile();
}

void GameInstance::exit()
{
	mAudio.shutdown();
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_SYSTEM, "Game exit");
}