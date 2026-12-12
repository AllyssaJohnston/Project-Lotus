#include "gameState.h"
#include "pixEvents.h"

// GAME STATE
GameState::GameState(GameStateData& gameStateData, KeyboardData& keyboardData, MenuManager& menuManager, MenuDataController& menuController, ScreenObject& screen)
		: mGameStateData(gameStateData), mKeyboardData(keyboardData), mMenuManager(menuManager), mMenuDataController(menuController), mScreen(screen)  {  }

void GameState::preTick() { mMenuManager.preTick(); }

void GameState::getInput() { mKeyboardData.getInput(); }

// for menu and mini game (mini game also processes extra input)
void GameState::useInput(GameStateManagerData& gameStateManagerData)
{
	for (int countEvent = 0; countEvent < mKeyboardData.mNumKeys; countEvent++)
	{
		if (mKeyboardData.mKeyState[countEvent])
		{
			const EKeyboardInput& curKey = static_cast<EKeyboardInput>(countEvent);
			switch (curKey)
			{
			case SettingsManager::mainMenu:					
				mGameStateData.mNextGameState = EGameState_MENU;	
				mMenuManager.setCurMenuPage(mMenuManager.mvpMenuPages[int(EMenuPageType_MAIN_MENU)]);
				break;
			case SettingsManager::switchTo2XTextScale:		SettingsManager::textScale = 2.0f; break;
			case SettingsManager::switchToNormalTextScale:	SettingsManager::textScale = 1.0f; break;
			case EKeyboardInput_UP:
			case EKeyboardInput_W:
				if (mTicksSinceInput > mTicksBeforeUseInput)
				{
					mMenuManager.mpCurMenuPage->goToPreviousBox();
					mTicksSinceInput = 0;
				}
				break;

			case EKeyboardInput_DOWN:
			case EKeyboardInput_S:
				if (mTicksSinceInput > mTicksBeforeUseInput)
				{
					mMenuManager.mpCurMenuPage->goToNextBox();
					mTicksSinceInput = 0;
				}
				break;

			case EKeyboardInput_ENTER:
				if (mTicksSinceInput > mTicksBeforeUseInput)
				{
					mMenuManager.mpCurMenuPage->setCurSelectedTextBox(mMenuManager.mpCurMenuPage->getCurTextBox());
					mTicksSinceInput = 0;
				}
				break;

			case EKeyboardInput_MOUSE_LEFT:
				if (mTicksSinceInput > mTicksBeforeUseInput)
				{
					mMenuManager.mpCurMenuPage->setSelectedMouseTextbox(mMouseHitbox);
					mTicksSinceInput = 0;
				}
				break;

			case SettingsManager::toggleRushMode:	
				if (!mKeyboardData.mLastFrameKeyState[countEvent])
				{
					SettingsManager::miniGameRushMode = !SettingsManager::miniGameRushMode;
					std::string str = (SettingsManager::miniGameRushMode ? "true" : "false");
					LoggingManager::get().Log(ELogType_INFO, ELogCategory_KEYBOARD, "mini game rush mode" + str);
				}
				break;
			case SettingsManager::toggleVisionMode:
				if (!mKeyboardData.mLastFrameKeyState[countEvent])
				{
					SettingsManager::miniGamePlayerVisionMode = !SettingsManager::miniGamePlayerVisionMode;
					std::string str = (SettingsManager::miniGamePlayerVisionMode ? "true" : "false");
					LoggingManager::get().Log(ELogType_INFO, ELogCategory_KEYBOARD, "mini game player vision mode" + str);
				}
				break;
			case SettingsManager::toggleAudioMute:
				if (!mKeyboardData.mLastFrameKeyState[countEvent])
				{
					SettingsManager::audioMute = !SettingsManager::audioMute;
					std::string str = (SettingsManager::audioMute ? "true" : "false");
					LoggingManager::get().Log(ELogType_INFO, ELogCategory_KEYBOARD, "audio muted: " + str);
				}
				break;
			case EKeyboardInput_DELETE: gameStateManagerData.mRunGame = false; break;
			default: 
				break;
			}
		}
	}
	mMenuManager.mpCurMenuPage->scroll(mKeyboardData.mMouseScroll, std::chrono::duration_cast<std::chrono::nanoseconds>(mKeyboardData.mLastMouseScrollTime - mKeyboardData.mStartMouseScrollTime));
}

void GameState::useMouseCursor()
{
	float rawX;
	float rawY;
	SDL_GetMouseState(&rawX, &rawY);
	int x1 = std::max(int((rawX - 5.0f) / mScreen.mGameScreenToGameLevelChunkRatio), 0);
	int x2 =		  int((rawX + 5.0f) / mScreen.mGameScreenToGameLevelChunkRatio);
	int y1 = std::max(int((rawY - 5.0f) / mScreen.mGameScreenToGameLevelChunkRatio), 0);
	int y2 =		  int((rawY + 5.0f) / mScreen.mGameScreenToGameLevelChunkRatio);

	mMouseHitbox = Hitbox(x1, x2, y1, y2);
	mMenuManager.mpCurMenuPage->setMouseTextbox(mMouseHitbox);
	mMenuManager.mpCurMenuPage->setMouseScrollBlock(mMouseHitbox);
}

void GameState::takeMenuAction(MiniGameStateManager& miniStateManager)
{
	TextBox* pCurSelectedTextBox = mMenuManager.mpCurMenuPage->getCurSelectedTextBox();
	MiniGameState* pCurState = miniStateManager.mpCurState;
	Action* pAttack = nullptr;
	if (pCurSelectedTextBox == nullptr)
	{
		return;
	}

	switch (pCurSelectedTextBox->mFunction)
	{
	case ETextBoxFunction_NO_FUNCTION: break;
	case ETextBoxFunction_PLAY_GAME_BOX:
		mMenuManager.setCurMenuPage(mMenuManager.mvpMenuPages[int(EMenuPageType_MAIN_GAME_MENU)]);
		mGameStateData.mNextGameState = EGameState_PLAY;
		break;
	case ETextBoxFunction_GO_TO_MAIN_MENU_BOX:
		mMenuManager.setCurMenuPage(mMenuManager.mvpMenuPages[int(EMenuPageType_MAIN_MENU)]);
		mGameStateData.mNextGameState = EGameState_MENU;
		break;
	case ETextBoxFunction_GO_TO_LEVEL_SELECTION_BOX:
		mMenuManager.setCurMenuPage(mMenuManager.mvpMenuPages[int(EMenuPageType_LEVEL_SELECTION_MENU)]);
		mGameStateData.mNextGameState = EGameState_MENU;
		break;
	case ETextBoxFunction_GO_TO_KEYBOARD_MAPPING_MENU_BOX:
		mMenuManager.setCurMenuPage(mMenuManager.mvpMenuPages[int(EMenuPageType_KEYBOARD_MAPPING_MENU)]);
		mGameStateData.mNextGameState = EGameState_MENU;
		break;
	case ETextBoxFunction_GO_TO_TEST_MENU_BOX:
		mMenuManager.setCurMenuPage(mMenuManager.mvpMenuPages[int(EMenuPageType_TEST_MENU)]);
		mGameStateData.mNextGameState = EGameState_MENU;
		break;
	case ETextBoxFunction_QUIT_GAME_BOX:
		mGameStateData.mExit = true;
		break;
	case ETextBoxFunction_PLAY_LEVEL_BOX:
		mMenuManager.setCurMenuPage(mMenuManager.mvpMenuPages[int(EMenuPageType_MAIN_GAME_MENU)]);
		mGameStateData.mLevelManager.mpNextLevelData = &pCurSelectedTextBox->mData.mLevelData;
		break;
	case ETextBoxFunction_PLAY_MINI_GAME_BOX:
		mMenuManager.setCurMenuPage(mMenuManager.mvpMenuPages[int(EMenuPageType_MINI_GAME_MENU)]);
		mGameStateData.mLevelManager.mpNextLevelData = miniStateManager.mWorldData.mpCheatLevelData;
		break;
	case ETextBoxFunction_ATTACK_CUR_COMBAT_CHARACTER_BOX:
		if (miniStateManager.mData.mCurStateEnum == EMiniGameState_PLAYER_WAIT_FOR_ACTION_INPUT)
		{
			miniStateManager.mData.mStateData.mActionCategory = ECombatActionCategoryType_ATTACK;
			MiniGamePlayerWaitForActionInput* pSpecificCurState = (MiniGamePlayerWaitForActionInput*)pCurState;
			pSpecificCurState->postTick(EMiniGameState_PLAYER_WAIT_FOR_ATTACK_OPTION_INPUT);
			pSpecificCurState = nullptr;
		}
		break;
	case ETextBoxFunction_SUPPORT_CUR_COMBAT_CHARACTER_BOX:
		if (miniStateManager.mData.mCurStateEnum == EMiniGameState_PLAYER_WAIT_FOR_ACTION_INPUT)
		{
			miniStateManager.mData.mStateData.mActionCategory = ECombatActionCategoryType_SUPPORT;
			MiniGamePlayerWaitForActionInput* pSpecificCurState = (MiniGamePlayerWaitForActionInput*)pCurState;
			pSpecificCurState->postTick(EMiniGameState_PLAYER_WAIT_FOR_ATTACK_OPTION_INPUT);
			pSpecificCurState = nullptr;
		}
		break;
	case ETextBoxFunction_DEFEND_CUR_COMBAT_CHARACTER_BOX:
		if (miniStateManager.mData.mCurStateEnum == EMiniGameState_PLAYER_WAIT_FOR_ACTION_INPUT)
		{
			MiniGamePlayerWaitForActionInput* pSpecificCurState = (MiniGamePlayerWaitForActionInput*)pCurState;
			pSpecificCurState->postTick(EMiniGameState_PLAYER_COMPLETE_ACTION_DEFEND);
			pSpecificCurState = nullptr;
		}
		break;
	case ETextBoxFunction_HEAL_CUR_COMBAT_CHARACTER_BOX:
		if (miniStateManager.mData.mCurStateEnum == EMiniGameState_PLAYER_WAIT_FOR_ACTION_INPUT)
		{
			MiniGamePlayerWaitForActionInput* pSpecificCurState = (MiniGamePlayerWaitForActionInput*)pCurState;
			pSpecificCurState->postTick(EMiniGameState_PLAYER_COMPLETE_ACTION_HEAL);
			pSpecificCurState = nullptr;
		}
		break;
	case ETextBoxFunction_PASS_CUR_COMBAT_CHARACTER_TURN_BOX:
		if (miniStateManager.mData.mCurStateEnum == EMiniGameState_PLAYER_WAIT_FOR_ACTION_INPUT)
		{
			MiniGamePlayerWaitForActionInput* pSpecificCurState = (MiniGamePlayerWaitForActionInput*)pCurState;
			pSpecificCurState->postTick(EMiniGameState_BUFFER);
			pSpecificCurState = nullptr;
		}
		break;
	case ETextBoxFunction_ATTACK_STYLE_BOX:
		if (miniStateManager.mData.mCurStateEnum == EMiniGameState_PLAYER_WAIT_FOR_ATTACK_OPTION_INPUT)
		{
			MiniGamePlayerWaitForAttackOptionInput* pSpecificCurState = (MiniGamePlayerWaitForAttackOptionInput*)pCurState;
			pAttack = &miniStateManager.mData.mStateData.getCharacter()->mCombatMovementManager.getActionRef(pCurSelectedTextBox->mData.mActionNum);
			if (pAttack->canUse())
			{
				pSpecificCurState->postTick(*pAttack);
			}
			pAttack = nullptr;
			pSpecificCurState = nullptr;
		}
		break;
	case ETextBoxFunction_ATTACK_DIRECTION_BOX:
		if (miniStateManager.mData.mCurStateEnum == EMiniGameState_PLAYER_WAIT_FOR_ATTACK_DIRECTION_INPUT)
		{
			MiniGamePlayerWaitForAttackDirectionInput* pSpecificCurState = (MiniGamePlayerWaitForAttackDirectionInput*)pCurState;
			pSpecificCurState->postTick(pCurSelectedTextBox->mData.mActionDirection);
			pSpecificCurState = nullptr;
		}
		break;
	case ETextBoxFunction_ATTACK_CHARACTER_BOX:
		if (miniStateManager.mData.mCurStateEnum == EMiniGameState_PLAYER_WAIT_FOR_ATTACK_CHARACTER_INPUT)
		{
			MiniGamePlayerWaitForAttackCharacterInput* pSpecificCurState = (MiniGamePlayerWaitForAttackCharacterInput*)pCurState;
			pSpecificCurState->postTick(miniStateManager.mWorldData.getStage()->mCombatManager.getFromAllCharacters(pCurSelectedTextBox->mData.mCombatCharacterIndex));
			pSpecificCurState = nullptr;
		}
		break;

	case ETextBoxFunction_MINI_GAME_RESET_BOX:
		miniStateManager.resetStats();
		break;
	case ETextBoxFunction_MINI_GAME_UNDO_BOX:
		miniStateManager.undo();
		break;
	default:
		SDL_assert(false);
	}

	pCurState = nullptr;
	pCurSelectedTextBox = nullptr;

	mMenuManager.mpCurMenuPage->setCurSelectedTextBox(nullptr);
}



// GAME PLAY
GameStatePlay::GameStatePlay(GameStateData& gameStateData, KeyboardData& keyboardData, WorldData& worldData, MenuManager& menuManager, MenuDataController& menuController, 
	CollisionManager& collisionManager, SlashManager& slashManager) : GameState(gameStateData, keyboardData, menuManager, menuController, worldData.mScreen),
	mWorldData(worldData), mCollisionManager(collisionManager), mSlashManager(slashManager)  { }

void GameStatePlay::tick(GameStateManagerData& gameStateManagerData, MiniGameStateManager& miniGameStateManager)
{
	mTicksSinceInput += 1;
	{
		LOTUS_PIX_EVENT(PixColors::PlayTick, "PlayTick");
		mWorldData.updateCurLevelChunk();
	}

	const bool stepThisFrame = !SettingsManager::singleSteppingMode or (SettingsManager::singleSteppingMode and SettingsManager::frameStepInputRequest);

	{
		LOTUS_PIX_EVENT(PixColors::Input, "Input");
		SDL_PumpEvents();
		getInput();

		if (stepThisFrame)
		{	// don't tick if in single step mode and there's no input this frame.
			useMouseCursor();
			useInput(gameStateManagerData);
		}
	}

	if (stepThisFrame)
	{
		{
			LOTUS_PIX_EVENT(PixColors::Movement, "Movement");
			mWorldData.entityPreTickCalcMovement();
		}

		{
			LOTUS_PIX_EVENT(PixColors::Collisions, "Collisions");
			mWorldData.entityCollisions();
		}
		SettingsManager::frameStepInputRequest = false;
	}

	{
		LOTUS_PIX_EVENT(PixColors::Render, "Render");
		render(gameStateManagerData.mCurStateEnum);
	}

	{
		LOTUS_PIX_EVENT(PixColors::PlayPost, "PlayPost");
		mWorldData.entityPostTick();
		mCollisionManager.postTick();
		mWorldData.clearDeadProjectiles();
		mWorldData.updatePermanentCollectibles();
		mWorldData.updateBackgroundEffects();
	}
}

void GameStatePlay::useInput(GameStateManagerData& gameStateManagerData)
{
	std::vector<KeyData> vEventVect;
	for (int countEvent = 0; countEvent < mKeyboardData.mNumKeys; countEvent++)
	{
		if (mKeyboardData.mKeyState[countEvent])
		{
			const EKeyboardInput& curKey = static_cast<EKeyboardInput>(countEvent);
			const bool repeat = mKeyboardData.mLastFrameKeyState[countEvent];
			bool found = true;
			switch (curKey)
			{
			case SettingsManager::mainMenu:					mGameStateData.mNextGameState = EGameState_MENU;	break;
			case SettingsManager::switchTo2XTextScale:		SettingsManager::textScale = 2.0f;					break;
			case SettingsManager::switchToNormalTextScale:	SettingsManager::textScale = 1.0f;					break;
			case SettingsManager::skipLevel:
				if (!repeat)
				{
					LoggingManager::get().Log(ELogType_INFO, ELogCategory_KEYBOARD, "skip level");
					mGameStateData.mLevelManager.mpNextLevelData = &mWorldData.mvpWorlds[mWorldData.mCurWorldNumber]->mvpLevels[mWorldData.mCurLevelNumber]->mNextLevelData;
				}
				break;
			case SettingsManager::toggleRushMode:
				if (!repeat)
				{
					SettingsManager::miniGameRushMode = !SettingsManager::miniGameRushMode;
					std::string str = (SettingsManager::miniGameRushMode ? "true" : "false");
					LoggingManager::get().Log(ELogType_INFO, ELogCategory_KEYBOARD, "rush mode: " + str);
				}
				break;
			case SettingsManager::toggleAudioMute:
				if (!mKeyboardData.mLastFrameKeyState[countEvent])
				{
					SettingsManager::audioMute = !SettingsManager::audioMute;
					std::string str = (SettingsManager::audioMute ? "true" : "false");
					LoggingManager::get().Log(ELogType_INFO, ELogCategory_KEYBOARD, "audio muted: " + str);
				}
				break;
			case EKeyboardInput_DELETE: gameStateManagerData.mRunGame = false;			break;
			default:
				found = false;
				break;
			}

			if (found)
			{
				// done
			}
			else if (curKey == SettingsManager::resetLevel)
			{
				mWorldData.resetStats();
			}
			else if (curKey == SettingsManager::resetCheckpoint)
			{
				mWorldData.resetToCheckpoint();
			}
			else if (curKey == SettingsManager::shootProjectileHorizontal	and !repeat)
			{
				mWorldData.playerShootProjectile(EEntityMovementPath_HORIZONTAL);
			}
			else if (curKey == SettingsManager::shootProjectileVertical		and !repeat)
			{
				mWorldData.playerShootProjectile(EEntityMovementPath_VERTICAL);
			}
			else if (curKey == SettingsManager::slash						and !repeat)
			{
				mWorldData.playerSwordSlash();
			}
			else
			{
				// some other key input to send to player movement manager
				vEventVect.push_back(KeyData(countEvent, mKeyboardData.mKeyStateRepeat[countEvent]));
			}
		}
	}
	mWorldData.mPlayer.useInput(vEventVect);
}

void GameStatePlay::render(EGameState curState)
{
	Level* pCurLevel = mWorldData.mvpWorlds[mWorldData.mCurWorldNumber]->mvpLevels[mWorldData.mCurLevelNumber];
	SDL_SetRenderDrawColor(mWorldData.mScreen.mpRenderer, 0, 0, 0, 1);
	SDL_FRect screenRect{ 0.0, 0.0, (float)mWorldData.mScreen.mGameScreenWidth, (float)mWorldData.mScreen.mGameScreenHeight };
	SDL_RenderFillRect(mWorldData.mScreen.mpRenderer, &screenRect);
	mWorldData.renderBackgrounds();
	mWorldData.renderBackgroundEffects();


	// platforms
	// standard platforms
	for (Platform* pPlatform : pCurLevel->mvpPlatforms)
	{
		if (pPlatform->mImageRendering == EImageRendering_CHUNK_IMAGES)
		{
			mWorldData.renderEntityViaChunk(*pPlatform);
		}
		else if (pPlatform->mImageRendering == EImageRendering_SPLICE)
		{
			mWorldData.renderEntityViaSplice(*pPlatform);
		}
		else
		{
			mWorldData.renderEntity(*pPlatform);
		}
	}
	// non static
	for (Platform* pPlatform : pCurLevel->mvpActiveNonStaticPlatforms)
	{
		if (pPlatform->mImageRendering == EImageRendering_CHUNK_IMAGES)
		{
			mWorldData.renderEntityViaChunk(*pPlatform);
		}
		else if (pPlatform->mImageRendering == EImageRendering_SPLICE)
		{
			mWorldData.renderEntityViaSplice(*pPlatform);
		}
		else
		{
			mWorldData.renderEntity(*pPlatform);
		}
	}
	// area effect
	for (AreaEffectPlatform* pPlatform : pCurLevel->mvpAreaEffectPlatforms)
	{
		if (pPlatform->mIsVisible)
		{
			const AnimationManager& animationManager = pPlatform->mAreaEffectAnimationManager;
			const ImageObject& curImageObject = *pPlatform->mAreaEffectAnimationManager.getCurImage();
			const EDirection imageDirection = pPlatform->mMovementManager.getCurFacingDirection();
			const EImageOffset imageOffsetType = EImageOffset_MIDDLE;
			const Hitbox& hitbox = pPlatform->mAreaEffectHitbox;

			if (pPlatform->mImageRendering == EImageRendering_CHUNK_IMAGES)
			{
				mWorldData.renderEntityViaChunk(*pPlatform);
				mWorldData.renderEntityViaChunk(curImageObject, hitbox);
			}
			else if (pPlatform->mImageRendering == EImageRendering_SPLICE)
			{
				mWorldData.renderEntityViaSplice(*pPlatform);
				mWorldData.renderEntityViaSplice(animationManager, hitbox);
			}
			else
			{
				mWorldData.renderEntity(*pPlatform);
				mWorldData.renderEntity(curImageObject, imageOffsetType, imageDirection, hitbox);
			}
		}
	}

	// collectibles
	for (Collectible* pCollectible : pCurLevel->mvpActiveCollectibles)
	{
		mWorldData.renderEntity(*pCollectible);
	}

	// enemies
	for (Enemy* pEnemy : pCurLevel->mvpActiveEnemies)
	{
		mWorldData.renderEntity(*pEnemy);
	}

	// projectiles
	for (Projectile* pProjectile : mWorldData.mvpProjectiles)
	{
		mWorldData.renderEntity(*pProjectile);
	}

	// slash
	if (mSlashManager.mCurSlash)
	{
		const Vect2 topLeft = mSlashManager.mCenterOfRotation - Vect2(mSlashManager.mHitbox.getWidth() / 2, mSlashManager.mHitbox.getHeight() / 2);
		const Hitbox slashImageHitbox = Hitbox(topLeft, mSlashManager.mAnimationManager.getCurImage()->mIdealImageWidth, mSlashManager.mAnimationManager.getCurImage()->mIdealImageHeight);
		
		EImageOffset offsetType = EImageOffset_LEFT_X_MIDDLE_Y;
		bool rotating = true;
		// sword hitbox
		mWorldData.renderEntityWithHitbox(*mSlashManager.mAnimationManager.getCurImage(), mSlashManager.mHitboxImage.getTexture(), offsetType,
				mSlashManager.mCurSlashDirection, slashImageHitbox, rotating, degreesToImageRotationDegrees(mSlashManager.mImageRotation, mSlashManager.mCurRotation));
		if (DEBUG)
		{
			// slash tip hitbox
			offsetType = EImageOffset_PRINT_TOP_LEFT;
			rotating = false;
			const float rotation = 0;
			const Vect2 hitboxOffset = Vect2(0, slashImageHitbox.getHeight() / 2);
			mWorldData.renderTexture(mSlashManager.mTipHitboxImage.getTexture(), mSlashManager.mHitbox, offsetType, hitboxOffset, mSlashManager.mCurSlashDirection, rotating, 0.0);
		}
	}


	// PLAYER
	mWorldData.renderEntity(mWorldData.mPlayer);
	mMenuDataController.updateUIElements();
	mMenuManager.setCurMenuPage(mMenuManager.mvpMenuPages[int(EMenuPageType_MAIN_GAME_MENU)]);

	mMenuDataController.getUpdatedMenuBoxes(curState, false);
	mMenuManager.renderMenus();
}

AudioDetails GameStatePlay::getAudioDetails() 
{ 
	return mWorldData.mvpWorlds[mWorldData.mCurWorldNumber]->mvpLevels[mWorldData.mCurLevelNumber]->mAudioDetails; 
}



// GAME MINI GAME
GameStatePlayMiniGame::GameStatePlayMiniGame(GameStateData& gameStateData, KeyboardData& keyboardData, MiniGameStateManager& miniGameStateManager, 
	MenuManager& menuManager, MenuDataController& menuController, ScreenObject& screen) : GameState(gameStateData, keyboardData, menuManager, menuController, screen),
	mMiniGameStateManager(miniGameStateManager) { ; }

void GameStatePlayMiniGame::setUp() { mTicks = 0; }

void GameStatePlayMiniGame::tick(GameStateManagerData& gameStateManagerData, MiniGameStateManager& miniGameStateManager)
{
	mTicks += 1;
	mTicksSinceInput += 1;

	// setup
	const int numChars = (int)mMiniGameStateManager.mWorldData.getStage()->mCombatManager.getAllCharacters().size();
	SDL_assert(numChars > 0);
	if (numChars == 0)
	{
		mMiniGameStateManager.start();
	}

	{
		// input
		LOTUS_PIX_EVENT(PixColors::MiniGameInput, "MiniGameInput");
		SDL_PumpEvents();	
		getInput();
		useMouseCursor();
		useInput(gameStateManagerData);
		mMiniGameStateManager.mpCurState->useInput(mMiniGameStateManager.mData.mCurStateEnum, mScreen);
		takeMenuAction(miniGameStateManager);
	}

	{
		// tick
		LOTUS_PIX_EVENT(PixColors::MiniGameUpdate, "MiniGameUpdate");
		mMiniGameStateManager.preTick();
		mMiniGameStateManager.tick();
		mMiniGameStateManager.postTick();
		if (mMiniGameStateManager.mData.mCurStateEnum == EMiniGameState_EXIT)
		{
			mGameStateData.mNextGameState = EGameState_PLAY; // go back to main game next
		}
	}

	{
		//render
		LOTUS_PIX_EVENT(PixColors::MiniGameRender, "MiniGameRender");
		render(gameStateManagerData.mCurStateEnum);
	}
}

void GameStatePlayMiniGame::useInput(GameStateManagerData& gameStateManagerData)
{
	GameState::useInput(gameStateManagerData);
	if (mKeyboardData.mKeyState[int(SettingsManager::skipLevel)] && !mKeyboardData.mLastFrameKeyState[int(SettingsManager::skipLevel)])
	{
		LoggingManager::get().Log(ELogType_INFO, ELogCategory_KEYBOARD, "skip level");
		mMiniGameStateManager.mWorldData.mLevelManager.mpNextLevelData = mMiniGameStateManager.mWorldData.getNextLevelData();
	}
	if (mKeyboardData.mKeyState[int(SettingsManager::resetLevel)] && !mKeyboardData.mLastFrameKeyState[int(SettingsManager::resetLevel)])
	{
		LoggingManager::get().Log(ELogType_INFO, ELogCategory_KEYBOARD, "reset combat level");
		mMiniGameStateManager.resetStats();
	}
	if (mKeyboardData.mKeyState[int(SettingsManager::resetCheckpoint)] && !mKeyboardData.mLastFrameKeyState[int(SettingsManager::resetCheckpoint)])
	{
		LoggingManager::get().Log(ELogType_INFO, ELogCategory_KEYBOARD, "undo in combat level");
		mMiniGameStateManager.undo();
	}
}

void GameStatePlayMiniGame::useMouseCursor() 
{
	GameState::useMouseCursor();

	Grid& grid = mMiniGameStateManager.mWorldData.getStage()->mGrid;
	Tile* pPrevMouseTile = mMiniGameStateManager.mMouseObjects.mpMouseTile;
	mMiniGameStateManager.mMouseObjects.mpMouseTile = grid.useMouseInput(mMouseHitbox.getCenter().getX(), mMouseHitbox.getCenter().getY());

	int outIndex = -1;
	CombatCharacter* pMouseCharacter = mMiniGameStateManager.mWorldData.getStage()->mCombatManager.returnMouseCharacter(mMouseHitbox, outIndex);
	if (pMouseCharacter != nullptr)
	{
		const bool inVisionRange = SettingsManager::miniGamePlayerVisionMode || inPlayerVisionRange(*pMouseCharacter, mMiniGameStateManager.mWorldData.getStage()->mCombatManager, mMiniGameStateManager.mWorldData.getStage()->mGrid);
		if (inVisionRange)
		{
			mMiniGameStateManager.mMouseObjects.mpTooltipTile = pMouseCharacter->mCombatMovementManager.getCurTile();
			if (pMouseCharacter != mMiniGameStateManager.mMouseObjects.mpMouseCharacter)
			{
				mMiniGameStateManager.mMouseObjects.mCharacterEnter = std::chrono::high_resolution_clock::now(); // changed characters
				mMiniGameStateManager.mMouseObjects.mpMouseCharacter = pMouseCharacter;
			}
			if (isPlayerState(mMiniGameStateManager.mData.mCurStateEnum) || (mMiniGameStateManager.mData.mCurStateEnum == EMiniGameState_BUFFER && isPlayerState(mMiniGameStateManager.mData.mStateData.mNextMiniGameState)))
			{
				TimeInfo timeInfo = TimeInfo(mMiniGameStateManager.mMouseObjects.mCharacterEnter);
				if (pMouseCharacter != nullptr && pMouseCharacter != mMiniGameStateManager.mMouseObjects.mpLastValidMouseCharacter && timerDone(timeInfo.mDuration, .25f))
				{
					mMiniGameStateManager.mMouseObjects.mpLastValidMouseCharacter = pMouseCharacter;
					mMiniGameStateManager.mMouseObjects.mLastValidCharacterEnter = mMiniGameStateManager.mMouseObjects.mCharacterEnter; // changed characters
				}
			}
			else
			{
				mMiniGameStateManager.mMouseObjects.mpLastValidMouseCharacter = nullptr;
			}

			Vect2 tooltipVect2 = Vect2();
			if (pMouseCharacter != nullptr)
			{
				tooltipVect2 = Vect2(pMouseCharacter->mCombatMovementManager.mHitbox.getBottomRight().getX(), pMouseCharacter->mCombatMovementManager.mHitbox.getTopLeft().getY());
			}
			mMenuManager.mpCurMenuPage->setToolTip(outIndex + 1, tooltipVect2);
		}
	}	
	else if (mMiniGameStateManager.mMouseObjects.mpMouseTile != nullptr)
	{
		std::vector<Tile*>& vpCombinedVisionRangeTiles = mMiniGameStateManager.mpCurState->mData.mvpCombinedCharacterVisionRangeTiles;
		Tile* pTile = mMiniGameStateManager.mMouseObjects.mpMouseTile;
		const bool inVisionRange = SettingsManager::miniGamePlayerVisionMode || find(vpCombinedVisionRangeTiles.begin(), vpCombinedVisionRangeTiles.end(), pTile) != vpCombinedVisionRangeTiles.end();
		if (inVisionRange)
		{
			if (pTile != pPrevMouseTile)
			{
				mMiniGameStateManager.mMouseObjects.mTileEnter = std::chrono::high_resolution_clock::now(); // changed characters
				mMiniGameStateManager.mMouseObjects.mpTooltipTile = pTile;
			}
			if (isPlayerState(mMiniGameStateManager.mData.mCurStateEnum) || (mMiniGameStateManager.mData.mCurStateEnum == EMiniGameState_BUFFER && isPlayerState(mMiniGameStateManager.mData.mStateData.mNextMiniGameState)))
			{
				TimeInfo timeInfo = TimeInfo(mMiniGameStateManager.mMouseObjects.mTileEnter);
				if (pTile != nullptr && pTile != mMiniGameStateManager.mMouseObjects.mpLastValidTile && timerDone(timeInfo.mDuration, .25f))
				{
					mMiniGameStateManager.mMouseObjects.mpLastValidTile = pTile;
					mMiniGameStateManager.mMouseObjects.mLastValidTileEnter = mMiniGameStateManager.mMouseObjects.mTileEnter; // changed characters
				}
			}
			else
			{
				mMiniGameStateManager.mMouseObjects.mpLastValidTile = nullptr;
			}

			Vect2 tooltipVect2 = { pTile->mHitbox.getBottomRight().getX(), pTile->mHitbox.getTopLeft().getY() };
			mMenuManager.mpCurMenuPage->setToolTip(0, tooltipVect2);
		}

	}
	else
	{
		mMenuManager.mpCurMenuPage->setToolTip(-1, Vect2());
	}

}

void GameStatePlayMiniGame::render(EGameState curState)
{
	SDL_SetRenderDrawColor(mScreen.mpRenderer, 0, 0, 0, 1);
	SDL_FRect screenRect{ 0.0f, 0.0f, float(mScreen.mGameScreenWidth), float(mScreen.mGameScreenHeight) };
	SDL_RenderFillRect(mScreen.mpRenderer, &screenRect);
	mMiniGameStateManager.render(mScreen);

	mMenuDataController.getUpdatedMenuBoxes(curState, mTicks <= 1);
	mMenuManager.renderMenus();

	SDL_SetRenderDrawColor(mScreen.mpRenderer, 50, 50, 50, 1);
	float rawX;
	float rawY;
	SDL_GetMouseState(&rawX, &rawY);
	SDL_FRect rect{ rawX - 10.0f, rawY - 10.0f, 20.0f, 20.0f };
	SDL_RenderFillRect(mScreen.mpRenderer, &rect);
}

AudioDetails GameStatePlayMiniGame::getAudioDetails() 
{ 
	return AudioDetails(); 
}


// GAME MENU
GameStateMenu::GameStateMenu(GameStateData& gameStateData, KeyboardData& keyboardData, MenuManager& menuManager, MenuDataController& menuController, WorldData& worldData)
	: GameState(gameStateData, keyboardData, menuManager, menuController, worldData.mScreen) { ; }

void GameStateMenu::tick(GameStateManagerData& gameStateManagerData, MiniGameStateManager& miniGameStateManager)
{
	mTicksSinceInput += 1;

	{
		LOTUS_PIX_EVENT(PixColors::MenuInput, "MenuInput");
		SDL_PumpEvents();
		mMenuManager.preTick();
		getInput();
		useMouseCursor();
		useInput(gameStateManagerData);
		takeMenuAction(miniGameStateManager);
	}

	{
		LOTUS_PIX_EVENT(PixColors::MenuRender, "MenuRender");
		render(gameStateManagerData.mCurStateEnum);
	}
}

void GameStateMenu::render(EGameState curState)
{
	SDL_SetRenderDrawColor(mScreen.mpRenderer, 10, 10, 10, 1);
	SDL_FRect box = { 0.0f, 0.0f, (float)mScreen.mGameScreenWidth, (float)mScreen.mGameScreenHeight };
	SDL_RenderFillRect(mScreen.mpRenderer, &box);

	mMenuDataController.getUpdatedMenuBoxes(curState, false);
	mMenuManager.renderMenus();

	SDL_SetRenderDrawColor(mScreen.mpRenderer, 50, 50, 50, 1);
	float rawX;
	float rawY;
	SDL_GetMouseState(&rawX, &rawY);
	SDL_FRect rect{ rawX - 10.0f, rawY - 10.0f, 20.0f, 20.0f };
	SDL_RenderFillRect(mScreen.mpRenderer, &rect);
}

AudioDetails GameStateMenu::getAudioDetails() 
{ 
	return mMenuManager.mpCurMenuPage->getSoundtrack(); 
}