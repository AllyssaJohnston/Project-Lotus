#pragma once
#include <vector>
#include "screen.h"
#include "loggingManager.h"
#include "collisionManager.h"
#include "styleManager.h"
#include "settingsManager.h"
#include "keyboard.h"
#include "slashManager.h"
#include "menuDataController.h"
#include "menuManager.h"
#include "worldData.h"
#include "miniGameWorldData.h"
#include "gameStateManager.h"
#include "gameStateHelpers.h"
#include "miniGameStateManager.h"
#include "audioManager.h"


struct GameInstance 
{

	ScreenObject					mScreen;
	AudioManager					mAudioManager;
	LevelManager					mLevelManager;

	// MAIN GAME
	CollisionManager				mCollisionManager   = CollisionManager();
	SlashManager					mSlashManager		= SlashManager();
	WorldData						mWorldData			= WorldData(mScreen, mSlashManager, mCollisionManager, mLevelManager);
	

	// INPUT
	KeyboardData					mKeyboardData		= KeyboardData();

	// MINI GAME
	MiniGameWorldData				mMiniGameWorldData		= MiniGameWorldData(mLevelManager);
	MiniGameStateManager			mMiniGameStateManager	= MiniGameStateManager(mKeyboardData, mMiniGameWorldData, mLevelManager);

	// MANAGERS
	FontSizeChart					mFontSizeChart = FontSizeChart();

	MenuManager						mMenuManager		= MenuManager(mScreen, mFontSizeChart, mAudioManager);
	MenuDataController				mMenuDataController = MenuDataController(mMenuManager, mWorldData, mMiniGameStateManager.mData, mMiniGameWorldData, mScreen, mKeyboardData);

	GameStateManager				mGameStateManager	= GameStateManager(mLevelManager, mKeyboardData, mWorldData, mMenuManager, mMenuDataController, 
																		 mCollisionManager, mSlashManager, mAudioManager, mMiniGameStateManager);
	
	SoundHandle						mPlayMusic;
	EGameState						mPlayMusicState = EGameState_INVALID;

	GameInstance();
	~GameInstance() { ; }

	void start();
	void preTick();
	void tick();
	void postTick();
	void exit();
};