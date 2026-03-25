#include "gameStateManager.h"

// GAME STATE MANAGER
GameStateManager::GameStateManager(KeyboardData& keyboardData, WorldData& worldData, MenuManager& menuManager, MenuDataController& menuDataController,
	CollisionManager& collisionManager, SlashManager& slashManager, MiniGameStateManager& miniGameStateManager) : mMiniGameStateManager(miniGameStateManager), mWorldData(worldData)
{
	mGameStateData = GameStateData();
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
	const LevelData* pNextLevelData = mpCurState->mGameStateData.getNextLevelData();
	switch (nextStateEnum) 
	{
	case EGameState_PLAY:
		mpCurState->mMenuManager.setCurMenuPage(mpCurState->mMenuManager.mvpMenuPages[int(EMenuPageType_MAIN_GAME_MENU)]);
		
		if (pNextLevelData != nullptr)
		{
			((GameStatePlay*)mpCurState)->mWorldData.setNextLevel(pNextLevelData->mWorldNumber, pNextLevelData->mLevelNumber);
			mpCurState->mGameStateData.resetNextLevelData();
		}
		pNextLevelData = nullptr;
		if (mGameStateData.mCleanNextState)
		{
			((GameStatePlay*)mpCurState)->mWorldData.resetStats();
		}
		break;

	case EGameState_PLAY_MINI_GAME:
		/*if (previousState == EGameState_PLAY)
		{
			if (mWorldData.mGoToNextLevel)
			{
				((GameStatePlayMiniGame*)mpCurState)->mMiniGameStateManager.mWorldData.setNextLevel(mWorldData.mpNextLevelData->mWorldNumber, mWorldData.mpNextLevelData->mLevelNumber, mWorldData.mpNextLevelData->mStageNumber);
				switchToMiniGame();
				((GameStatePlayMiniGame*)mpCurState)->mMiniGameStateManager.start();	
			}
			mWorldData.mGoToNextLevel = false;
			mWorldData.mpNextLevelData = nullptr;
		}*/
		if (pNextLevelData != nullptr)
		{
			// start new mini game level
			((GameStatePlayMiniGame*)mpCurState)->mMiniGameStateManager.mWorldData.setNextLevel(pNextLevelData->mWorldNumber, pNextLevelData->mLevelNumber, pNextLevelData->mStageNumber);
			mpCurState->mGameStateData.resetNextLevelData();
			switchToMiniGame();
		}
		else
		{
			// flip back to whatever level left off on
			mpCurState->mMenuManager.setCurMenuPage(mpCurState->mMenuManager.mvpMenuPages[int(EMenuPageType_MINI_GAME_MENU)]);
		}
		break;

	case EGameState_MENU:
		mpCurState->mMenuManager.setCurMenuPage(mpCurState->mMenuManager.mvpMenuPages[int(EMenuPageType_MAIN_MENU)]);
		break;

	default:
		break;
	}
	mGameStateData.mCleanNextState = false;
}

void GameStateManager::postTick()
{
	mpCurState->postTick(mData, mMiniGameStateManager);
	
	const LevelData* pNextLevelData = mGameStateData.getNextLevelData();
	if (mGameStateData.mNextGameState != EGameState_INVALID)
	{
		
		if (mGameStateData.mNextGameState != mData.mCurStateEnum) 
		{
			updateCurState(mGameStateData.mNextGameState);
		}
		mGameStateData.mNextGameState = EGameState_INVALID;
		return;
	}

	if (pNextLevelData != nullptr)
	{
		if (mData.mCurStateEnum == EGameState_PLAY)
		{
			((GameStatePlay*)mpCurState)->mWorldData.setNextLevel(pNextLevelData->mWorldNumber, pNextLevelData->mLevelNumber);
			mpCurState->mGameStateData.resetNextLevelData();
			return;
		}
	}
	if (mMiniGameStateManager.mData.mCurStateEnum == EMiniGameState_GO_TO_NEXT_LEVEL)
	{
		const LevelData& nextLevelData = *mMiniGameStateManager.mWorldData.getNextLevelData();
		if (nextLevelData.mType == ELevelType_MINI_GAME)
		{
			if (SettingsManager::miniGameRushMode)
			{
				mMiniGameStateManager.mWorldData.goToNextLevel(); // next mini game level
			}
			else
			{
				// follow level order
				mMiniGameStateManager.mWorldData.setNextLevel(nextLevelData.mWorldNumber, nextLevelData.mLevelNumber, nextLevelData.mStageNumber);
			}
			switchToMiniGame(); // to build next level's menus
			mMiniGameStateManager.updateCurState(EMiniGameState_PLAYER_WAIT_FOR_MOVE_INPUT);
		}
		else
		{
			mMiniGameStateManager.mpCurState->mData.mNextMiniGameState = EMiniGameState_EXIT;
		}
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
	((GameStatePlayMiniGame*)mpCurState)->setUp();
	((GameStatePlayMiniGame*)mpCurState)->mMiniGameStateManager.start();
}