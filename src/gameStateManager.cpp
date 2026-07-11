#include "gameStateManager.h"

// GAME STATE MANAGER
GameStateManager::GameStateManager(LevelManager& levelManager, KeyboardData& keyboardData, WorldData& worldData, MenuManager& menuManager, 
	MenuDataController& menuDataController, CollisionManager& collisionManager, SlashManager& slashManager, MiniGameStateManager& miniGameStateManager) 
	: mMiniGameStateManager(miniGameStateManager), mWorldData(worldData), mGameStateData(levelManager)
{	
	mvpStates = { new GameStatePlay(mGameStateData, keyboardData, worldData, menuManager, menuDataController, collisionManager, slashManager),
				  new GameStatePlayMiniGame(mGameStateData, keyboardData, miniGameStateManager, menuManager, menuDataController, worldData.mScreen),
				  new GameStateMenu(mGameStateData, keyboardData, menuManager, menuDataController, worldData) };
	mData.mCurStateEnum			= EGameState_PLAY;
	mData.mLastFrameStateEnum	= EGameState_INVALID;
	mpCurState = mvpStates[mData.mCurStateEnum];
}

GameStateManager::~GameStateManager()
{
	for (GameState* pState : mvpStates)
	{
		delete pState;
	}
	mvpStates.clear();
	mpCurState = nullptr;
}

void GameStateManager::preTick()
{
	mData.mLastFrameStateEnum = mData.mCurStateEnum;
	mpCurState->preTick();
}

void GameStateManager::tick() { mpCurState->tick(mData, mMiniGameStateManager); }

void GameStateManager::updateCurState(EGameState nextStateEnum)
{
	mData.mCurStateEnum = nextStateEnum;
	mpCurState = mvpStates[nextStateEnum];
	switch (nextStateEnum) 
	{
	case EGameState_PLAY:
		mpCurState->mMenuManager.setCurMenuPage(mpCurState->mMenuManager.mvpMenuPages[int(EMenuPageType_MAIN_GAME_MENU)]);
		break;

	case EGameState_PLAY_MINI_GAME:
		switchToMiniGame();
		break;

	case EGameState_MENU:
		mpCurState->mMenuManager.setCurMenuPage(mpCurState->mMenuManager.mvpMenuPages[int(EMenuPageType_MAIN_MENU)]);
		break;

	default:
		break;
	}
}

void GameStateManager::updateCurLevel()
{
	switch (mGameStateData.mLevelManager.mpNextLevelData->mType)
	{
	case ELevelType_PLATFORMING:
		// set main game level
		((GameStatePlay*)mvpStates[EGameState_PLAY])->mWorldData.setNextLevel();
		mGameStateData.mNextGameState = EGameState_PLAY;
		break;

	case ELevelType_MINI_GAME:
		// start new mini game level
		((GameStatePlayMiniGame*)mvpStates[EGameState_PLAY_MINI_GAME])->mMiniGameStateManager.mWorldData.setNextLevel();
		mGameStateData.mNextGameState = EGameState_PLAY_MINI_GAME;
		break;
	}
}

void GameStateManager::postTick()
{
	if (mGameStateData.mExit)
	{
		mData.mRunGame = false;
	}
	mpCurState->postTick(mData, mMiniGameStateManager);
	if (mGameStateData.mLevelManager.mpNextLevelData != nullptr)
	{
		bool reset = mGameStateData.mLevelManager.mpNextLevelData->mRestart;
		updateCurLevel();
		updateCurState(mGameStateData.mNextGameState);
		if (reset)
		{
			switch (mData.mCurStateEnum)
			{
			case EGameState_PLAY:
				((GameStatePlay*)mpCurState)->mWorldData.resetStats();
				break;
			case EGameState_PLAY_MINI_GAME:
				((GameStatePlayMiniGame*)mpCurState)->setUp();
				((GameStatePlayMiniGame*)mpCurState)->mMiniGameStateManager.start();
				break;
			}
		}
		mGameStateData.mNextGameState = EGameState_INVALID;
		return;
	}
	if (mGameStateData.mNextGameState != EGameState_INVALID)
	{
		if (mGameStateData.mNextGameState != mData.mCurStateEnum) 
		{
			updateCurState(mGameStateData.mNextGameState);
		}
		mGameStateData.mNextGameState = EGameState_INVALID;
	}
}

void GameStateManager::switchToMiniGame()
{
	mpCurState->mMenuManager.setCurMenuPage(mpCurState->mMenuManager.mvpMenuPages[int(EMenuPageType_MINI_GAME_MENU)]);
	createMiniGameCharacterStatsMenu(mpCurState->mMenuManager, mpCurState->mScreen, mMiniGameStateManager.mWorldData);
	createMiniGameCharacterAttackPanel(mpCurState->mMenuManager, mpCurState->mScreen, mMiniGameStateManager.mWorldData);
	createMiniGameCharacterSelectionMenu(mpCurState->mMenuManager, mpCurState->mScreen, mMiniGameStateManager.mWorldData);
	createCharacterHover(mpCurState->mMenuManager, mpCurState->mScreen, mMiniGameStateManager.mWorldData);
	mpCurState->mMenuManager.mpCurMenuPage->mSetUp = false;
}