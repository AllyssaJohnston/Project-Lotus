#include <SDL3/SDL.h>
#include <SDL3/SDL_ttf.h>
#include <stdio.h>
#include <iostream>
#include <cstdlib>
#include <windows.h>
#include <thread>
#include <chrono>

#include "globals.h"
#include "gLevels.h"
#include "player.h"
#include "image.h"
#include "screen.h"
#include "gameInstance.h"
#include "world.h"
#include "gameStateManager.h"
#include "pixEvents.h"

#if DEMO == 0
#include "lotusAdventureLevels.h"
#else 
#include "lotusAdventureLevelsDemo.h"
#endif

#include "lotusAdventureMenus.h"


void setUpAllTextures(GameInstance& gameInstance)
{
	Player& player = gameInstance.mWorldData.mPlayer;
	ScreenObject& screen = gameInstance.mScreen;

	//Player
	player.setUpAllTextures(screen.mpRenderer);

	// Levels
	for (World* pWorld : gameInstance.mWorldData.mvpWorlds)
	{
		for (Level* pLevel : pWorld->mvpLevels)
		{
			//Platforms
			for (Platform* pPlatform : pLevel->mvpPlatforms)
			{
				pPlatform->setUpAllTextures(screen.mpRenderer);
			}
			for (Platform* pPlatform : pLevel->mvpAllNonStaticPlatforms)
			{
				pPlatform->setUpAllTextures(screen.mpRenderer);
			}
			for (AreaEffectPlatform* pPlatform : pLevel->mvpAreaEffectPlatforms)
			{
				pPlatform->setUpAllTextures(screen.mpRenderer);
			}

			//enemies
			for (Enemy* pEnemy : pLevel->mvpAllEnemies)
			{
				pEnemy->setUpAllTextures(screen.mpRenderer);
			}

			//collectibles
			for (Collectible* pCollectible : pLevel->mvpAllCollectibles)
			{
				pCollectible->setUpAllTextures(screen.mpRenderer);
			}
		}
	}

	//MiniGame Levels
	for (MiniGameWorld* pWorld : gameInstance.mMiniGameWorldData.mvpMiniGameWorlds)
	{
		for (MiniGameLevel* pLevel : pWorld->mvpLevels)
		{
			for (MiniGameStage* pStage : pLevel->mvpStages)
			{
				//Characters
				for (CombatCharacter* pCharacter : pStage->mCombatManager.getAllCharacters())
				{
					pCharacter->mModel.setUpTexture(screen.mpRenderer);
				}
			}
		}
	}

	MenuManager& menuManager = gameInstance.mMenuManager;
	for (MenuPage* pMenuPage : menuManager.mvpMenuPages)
	{
		for (UIElement* pElem : pMenuPage->mvpElems)
		{
			pElem->setUpTexture(screen.mpRenderer);
		}
	}

	gameInstance.mSlashManager.setUpAllTextures(screen.mpRenderer);
	gameInstance.mMiniGameStateManager.mTileImageManager.setUpAllTextures(screen.mpRenderer);
}

void preLoadBackgroundMusic(GameInstance& gameInstance)
{
	// Levels
	for (World* pWorld : gameInstance.mWorldData.mvpWorlds)
	{
		for (Level* pLevel : pWorld->mvpLevels)
		{
			gameInstance.mAudioManager.preload(pLevel->mAudioDetails.mPath);
		}
	}
}

int main(int argc, char* args[]) 
{
	// Construct after CRT static init so lib globals (AssetManager list, SettingsManager
	// vectors, font chart, ...) are already constructed. A process-lifetime GameInstance
	// in this TU can run before those .lib objects when they live in a static library.
	GameInstance gameInstance = {};
	Player& player = gameInstance.mWorldData.mPlayer;

	gameInstance.start();
	gameInstance.mWorldData.mCurWorldNumber = START_WORLD;
	gameInstance.mWorldData.mCurLevelNumber = START_LEVEL;
	gameInstance.mMiniGameWorldData.mpCheatLevelData = new LevelData(CHEAT_MINI_WORLD, CHEAT_MINI_LEVEL, CHEAT_MINI_STAGE);

	const std::string basePath = SDL_GetBasePath();
	bool runGame = true;

	int initReturn = TTF_Init(); //Can't start without UI
	SDL_assert(initReturn >= 0);

	createLevels(gameInstance.mWorldData, gameInstance.mMiniGameWorldData, gameInstance.mScreen); // PLATFORMING + MINI GAME
	setUpFontSizeChart(gameInstance.mFontSizeChart, gameInstance.mScreen.mpRenderer);
	createMenus(gameInstance.mMenuManager, gameInstance.mScreen, gameInstance.mWorldData, gameInstance.mMiniGameWorldData);
	setUpAllTextures(gameInstance);
	preLoadBackgroundMusic(gameInstance);

	player.mMovementManager.setStartPosition(gameInstance.mWorldData.mvpWorlds[gameInstance.mWorldData.mCurWorldNumber]->mvpLevels[gameInstance.mWorldData.mCurLevelNumber]->mPlayerStartingPosition);
	gameInstance.mWorldData.resetStats();
	gameInstance.mWorldData.syncPhysicsWorld();
	


	static std::chrono::time_point<std::chrono::steady_clock> frameStart;
	static std::chrono::time_point<std::chrono::steady_clock> frameEnd;
	
	while (gameInstance.mGameStateManager.mData.mRunGame)
	{
		LOTUS_PIX_EVENT(PixColors::Frame, "Frame");
		frameStart = std::chrono::high_resolution_clock::now();
		{
			LOTUS_PIX_EVENT(PixColors::PreTick, "PreTick");
			gameInstance.preTick();
		}

		{
			LOTUS_PIX_EVENT(PixColors::RenderClear, "RenderClear");
			SDL_RenderClear(gameInstance.mScreen.mpRenderer);
		}
		{
			LOTUS_PIX_EVENT(PixColors::Tick, "Tick");
			gameInstance.tick();
		}

		{
			LOTUS_PIX_EVENT(PixColors::RenderPresent, "RenderPresent");
			SDL_RenderPresent(gameInstance.mScreen.mpRenderer);
		}

		{
			LOTUS_PIX_EVENT(PixColors::PostTick, "PostTick");
			gameInstance.postTick();
		}

		frameEnd = std::chrono::high_resolution_clock::now();

		const auto deltaTime = std::chrono::duration_cast<std::chrono::nanoseconds>(frameEnd - frameStart);
		if ((int)deltaTime.count() / (1000 * 1000) < 16)
		{
			LOTUS_PIX_EVENT(PixColors::FrameLimit, "FrameLimit");
			//We running faster than 60fps, sleep till we hit 16ms.
			int sleepTime = 16 - (int)deltaTime.count() / (1000 * 1000);
			std::this_thread::sleep_for(std::chrono::milliseconds(sleepTime));
		}
	}
	AssetManager::destroyAssets();
	TTF_Quit();
	gameInstance.exit();
	return 0;
}
