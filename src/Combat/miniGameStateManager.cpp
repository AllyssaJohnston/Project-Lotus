#include "miniGameStateManager.h"

MiniGameStateManager::MiniGameStateManager(KeyboardData& keyboardData, MiniGameWorldData& miniGameWorldData, LevelManager& levelManager) : mWorldData(miniGameWorldData)
{
	mvpStates = { new MiniGamePlayerWaitForMoveInput(keyboardData, mData.mStateData, mWorldData, mMouseObjects, levelManager),
				new MiniGamePlayerMoveCharacter(keyboardData, mData.mStateData, mWorldData, mMouseObjects,levelManager),
				new MiniGamePlayerWaitForActionInput(keyboardData, mData.mStateData, mWorldData,  mMouseObjects,levelManager),
				new MiniGamePlayerWaitForAttackOptionInput(keyboardData, mData.mStateData, mWorldData, mMouseObjects, levelManager),
				new MiniGamePlayerWaitForAttackDirectionInput(keyboardData, mData.mStateData, mWorldData, mMouseObjects, levelManager),
				new MiniGamePlayerWaitForAttackTileInput(keyboardData, mData.mStateData, mWorldData, mMouseObjects, levelManager),
				new MiniGamePlayerWaitForAttackCharacterInput(keyboardData, mData.mStateData, mWorldData, mMouseObjects, levelManager),
				new MiniGamePlayerCompleteActionAttack(keyboardData, mData.mStateData, mWorldData, mMouseObjects, levelManager),
				new MiniGamePlayerCompleteActionDefend(keyboardData, mData.mStateData, mWorldData, mMouseObjects, levelManager),
				new MiniGamePlayerCompleteActionHeal(keyboardData, mData.mStateData, mWorldData, mMouseObjects, levelManager),
				new MiniGameEnemyMoveCharacter(keyboardData, mData.mStateData, mWorldData, mMouseObjects, levelManager),
				new MiniGameEnemyTakeAction(keyboardData, mData.mStateData, mWorldData, mMouseObjects, levelManager),
				new MiniGameCharacterStunned(keyboardData, mData.mStateData, mWorldData, mMouseObjects, levelManager),
				new MiniGameBuffer(keyboardData, mData.mStateData, mWorldData, mMouseObjects, levelManager),
				new MiniGameExit(keyboardData, mData.mStateData, mWorldData, mMouseObjects, levelManager)
	};
	mData.mCurStateEnum = EMiniGameState_PLAYER_WAIT_FOR_MOVE_INPUT;

	mpCurState = mvpStates[mData.mCurStateEnum];
}

MiniGameStateManager::~MiniGameStateManager()
{
	for (int i = (int)mvpStates.size() - 1; i > -1; i--)
	{
		delete mvpStates[i];
	}
	mvpStates.clear();
	mpCurState = nullptr;
}

void MiniGameStateManager::start()
{
	mData.mStateData.reset();
	mWorldData.resetStage();
	mMouseObjects.reset();
	CombatManager& combatManager = mWorldData.getStage()->mCombatManager;
	Grid& grid = mWorldData.getStage()->mGrid;

	// set up grid
	grid.createPatternLookup(combatManager.getPatternsInPlay());

	// set up combat manager
	mpCurState->start();
	combatManager.start(grid.getNumChunks());
	
	// set up state data
	CombatCharacter* pCharacter = combatManager.getFromAllCharacters(0);
	mData.mStateData.setCharacter(pCharacter, 0);

	// set up character
	pCharacter->preTickTurn();
	updateChunksSeen(*pCharacter, grid);
	
	// set up manager data
	mData.mLastFrameStateEnum = EMiniGameState_INVALID;
	mData.mCurStateEnum = EMiniGameState_PLAYER_WAIT_FOR_MOVE_INPUT;
	mpCurState = mvpStates[mData.mCurStateEnum];
	while (!mData.msPreviousStateDatas.empty())
	{
		mData.msPreviousStateDatas.top().second.~MiniGameStateData();
		mData.msPreviousStateDatas.pop();
		mData.msvPreTickCharacters.pop();
	}
	mData.mStateData.mDebugLine = " ";
	mSetUp = true;

	pCharacter = nullptr;
}

void MiniGameStateManager::preTick()
{
	MiniGameStage& stage = *mWorldData.getStage();
	CombatManager& combatManager = stage.mCombatManager;
	if (mData.mLastFrameStateEnum != mData.mCurStateEnum || mData.msPreviousStateDatas.empty())
	{
		// changed state
		mData.msvPreTickCharacters.push(combatManager.createCombatCharacterSnapShots());
		mData.msPreviousStateDatas.push(std::pair<EMiniGameState, MiniGameStateData>(mData.mCurStateEnum, mData.mStateData));
		mData.msRoundNum.push(combatManager.getRoundNum());
		mWorldData.getStage()->mCombatManager.resetAllSnapshots();
	}
	mData.mLastFrameStateEnum = mData.mCurStateEnum;
	mpCurState->preTick();
	stage.preTick();
	
}

void MiniGameStateManager::tick()
{
	SDL_assert(mSetUp);
	if (!mSetUp)
	{
		start();
	}
	mpCurState->tick();
	mData.mTicksSinceUndo++;
}

void MiniGameStateManager::postTick()
{
	if (mData.mStateData.mNextMiniGameState != EMiniGameState_INVALID)
	{
		if (mData.mStateData.mNextMiniGameState == EMiniGameState_EXIT && mData.mStateData.mNeedToReset)
		{
			start();
			return;
		}
		if (mData.mCurStateEnum != mData.mStateData.mNextMiniGameState)
		{
			if (mData.mStateData.mNextMiniGameState != EMiniGameState_EXIT)
			{
				createDebugLog();
			}
			updateCurState(mData.mStateData.mNextMiniGameState);
		}
	}
}

void MiniGameStateManager::undo()
{
	bool doneOnce = false;
	if (mData.msPreviousStateDatas.empty())
	{
		return;
	}
	if (isWaitForInput(mData.mCurStateEnum))
	{
		mData.msPreviousStateDatas.pop();
		mData.msvPreTickCharacters.pop();
	}
	while (!mData.msPreviousStateDatas.empty() && (!isWaitForInput(mData.mCurStateEnum) || !doneOnce))
	{
		doneOnce = true;
		mData.mCurStateEnum = mData.msPreviousStateDatas.top().first;
		mData.mStateData = mData.msPreviousStateDatas.top().second;
		mData.msPreviousStateDatas.pop();
		mData.mLastFrameStateEnum = mData.msPreviousStateDatas.empty() ? EMiniGameState_INVALID : mData.msPreviousStateDatas.top().first;

		std::vector<FullCharacterSnapshot>& vLastFrameCharacters = mData.msvPreTickCharacters.top();
		CombatManager& combatManager = mWorldData.getStage()->mCombatManager;
		for (int i = 0; i < (int)combatManager.getAllCharacters().size(); i++)
		{
			const FullCharacterSnapshot& characterSnapshot = vLastFrameCharacters[i];
			CombatCharacter* pCharacter = combatManager.getFromAllCharacters(i);
			
			for (int actionCount = 0; actionCount < (int)pCharacter->mCombatMovementManager.getNumActions(); actionCount++)
			{
				Action& action = pCharacter->mCombatMovementManager.getActionRef(actionCount);
				action.revertToState(characterSnapshot.mvActionSnapshots[actionCount]);
			}
			pCharacter->mCombatCharacterChunkMemory.revertToState(characterSnapshot.mChunkMemorySnapshot);
			pCharacter->mCombatMovementManager.revertToState(characterSnapshot.mMovementManagerSnapshot);
			pCharacter->revertToState(characterSnapshot.mCharacterSnapshot);
		}
		mData.msvPreTickCharacters.pop();
		mpCurState->resetState();

		combatManager.setRound(mData.msRoundNum.top(), mpCurState->mData.mvpCombinedCharacterVisionRangeTiles);
		mpCurState->switchFocalCharacter(mpCurState->mData.getCharacter());
		mData.msRoundNum.pop();
	}
	updateCurState(mData.mCurStateEnum);
	mData.mTicksSinceUndo = 0;
}

void MiniGameStateManager::resetStats()
{
	mMouseObjects.reset();
	mWorldData.resetStage();
	mData.mStateData.reset();
	CombatCharacter* pCharacter = mWorldData.getStage()->mCombatManager.getFromAllCharacters(0);
	mData.mStateData.setCharacter(pCharacter, 0);
	pCharacter->preTickTurn();
	mData.mLastFrameStateEnum = EMiniGameState_INVALID;
	mData.mCurStateEnum = EMiniGameState_PLAYER_WAIT_FOR_MOVE_INPUT;
	mpCurState = mvpStates[mData.mCurStateEnum];
	while (!mData.msPreviousStateDatas.empty())
	{
		mData.msPreviousStateDatas.top().second.~MiniGameStateData();
		mData.msPreviousStateDatas.pop();
		mData.msvPreTickCharacters.pop();
	}
	mData.mStateData.mDebugLine = " ";
	pCharacter = nullptr;
	mpCurState->resetState();
}

void MiniGameStateManager::render(const ScreenObject& screenObject)
{
	updateTileColors();
	printBoard(screenObject);
	printCharacters(screenObject);
	printTileIcons(screenObject);
}

void MiniGameStateManager::printBoard(const ScreenObject& screenObject) { mWorldData.getStage()->mGrid.printGrid(screenObject); }

void MiniGameStateManager::printCharacters(const ScreenObject& screenObject)
{
	const CombatManager& combatManager = mWorldData.getStage()->mCombatManager;
	// characters in play
	// sort characters by row, so that characters on rows further down print over characters on rows further up
	std::vector<CombatCharacter*> vpCharactersInPrintOrder = combatManager.getCurAliveCharacters();
	std::sort(vpCharactersInPrintOrder.begin(), vpCharactersInPrintOrder.end(), SortCharacterByTileRow());
	for (CombatCharacter* pCurCombatCharacter : vpCharactersInPrintOrder)
	{
		const bool inVisionRange = std::find(mpCurState->mData.mvpCombinedCharacterVisionRangeTiles.begin(), mpCurState->mData.mvpCombinedCharacterVisionRangeTiles.end(), pCurCombatCharacter->mCombatMovementManager.getCurTile()) != mpCurState->mData.mvpCombinedCharacterVisionRangeTiles.end();
		if (inVisionRange || SettingsManager::miniGamePlayerVisionMode)
		{
			const SDL_FRect curEntityPositionToPrintTo = hitboxToScreenRect(pCurCombatCharacter->mCombatMovementManager.mHitbox, screenObject);
			SDL_RenderTextureRotated(screenObject.mpRenderer, pCurCombatCharacter->mModel.getTexture(), NULL, &curEntityPositionToPrintTo, NULL, NULL, SDL_FLIP_NONE);
		}
	}

	// ghost enemies
	vpCharactersInPrintOrder = combatManager.getGhostEnemies();
	std::sort(vpCharactersInPrintOrder.begin(), vpCharactersInPrintOrder.end(), SortCharacterByTileRow());
	const Uint8 alpha = 128; // 50% transparency
	for (CombatCharacter* pCurCombatCharacter : vpCharactersInPrintOrder)
	{
		const bool inVisionRange = std::find(mpCurState->mData.mvpCombinedCharacterVisionRangeTiles.begin(), mpCurState->mData.mvpCombinedCharacterVisionRangeTiles.end(), pCurCombatCharacter->mCombatMovementManager.getCurTile()) != mpCurState->mData.mvpCombinedCharacterVisionRangeTiles.end();
		if (inVisionRange || SettingsManager::miniGamePlayerVisionMode)
		{
			// center x and align with bottom
			const SDL_FRect curEntityPositionToPrintTo = hitboxToScreenRect(pCurCombatCharacter->mCombatMovementManager.mHitbox, screenObject);
			const Uint8 setAlpha = SDL_SetTextureAlphaMod(pCurCombatCharacter->mModel.getTexture(), alpha);
			SDL_RenderTextureRotated(screenObject.mpRenderer, pCurCombatCharacter->mModel.getTexture(), NULL, &curEntityPositionToPrintTo, NULL, NULL, SDL_FLIP_NONE);
			SDL_SetTextureAlphaMod(pCurCombatCharacter->mModel.getTexture(), 255); // set it back so that it doesn't stay at 50% forever
		}
	}
}

void MiniGameStateManager::printTileIcons(const ScreenObject& screenObject) 
{ 
	for (const Tile* pTile : mpCurState->mData.mvpCombinedCharacterVisionRangeTiles)
	{
		ImageObject* pImageObject = mTileImageManager.getTileIcon(pTile->getAttributeModifier());
		if (pImageObject != nullptr)
		{
			Hitbox iconBox(Vect2(0, 0), pImageObject->mIdealImageWidth, pImageObject->mIdealImageHeight);
			iconBox.setCenter(pTile->mHitbox.getCenter());
			const SDL_FRect curTilePosition = hitboxToScreenRect(iconBox, screenObject);
			const Uint8 alpha = 128; // 50% transparency
			const Uint8 setAlpha = SDL_SetTextureAlphaMod(pImageObject->getTexture(), alpha);
			int rotation = pTile->getAttributeModifier() == ECombatTileAttributeModifier_ATTACK ? mTileImageManager.mAttackTileIconRotation : 0;
			SDL_RenderTextureRotated(screenObject.mpRenderer, pImageObject->getTexture(), NULL, &curTilePosition, rotation, NULL, SDL_FLIP_NONE);
			SDL_SetTextureAlphaMod(pImageObject->getTexture(), 255); // set it back so that it doesn't stay at 50% forever
		}
	}
}

void MiniGameStateManager::updateTileColors()
{
	Grid& grid = mWorldData.getStage()->mGrid;
	CombatManager& combatManager = mWorldData.getStage()->mCombatManager;
	bool colorWholeGrid = false;

	// figure out if SELECTED OR HIGHLIGHTED
	const SDL_Color darkTileColor = blendColors(&gStaticRegularTilePreset.mRegularColor, &StyleManager::darkNavy, 0.60f);
	for (Tile* pCurTile : grid.getAllTiles())
	{
		bool inVisionRange = find(mpCurState->mData.mvpCombinedCharacterVisionRangeTiles.begin(), mpCurState->mData.mvpCombinedCharacterVisionRangeTiles.end(), pCurTile) != mpCurState->mData.mvpCombinedCharacterVisionRangeTiles.end();
		const SDL_Color curColor = inVisionRange ? pCurTile->mCurColor : (SettingsManager::miniGamePlayerVisionMode ? blendColors(&pCurTile->mCurColor, &StyleManager::darkNavy, .40f) : darkTileColor);
		float alpha = 0.0f;
		if (pCurTile->getMode() == ECombatTileMode_SELECTED)
		{
			alpha = .1f;
		}
		else if (pCurTile->getMode() == ECombatTileMode_HIGHLIGHTED)
		{
			alpha = .35f;
		}
		const SDL_Color curWhite{ 255, 255, 255, (Uint8)alpha };
		const SDL_Color colorToDraw = blendColors(&curColor, &curWhite, alpha);

		pCurTile->setCurColor(colorToDraw);
	}

	// SHOW MOVE and ATTACK TILES
	const CombatCharacter& curCombatCharacter = *mData.mStateData.getCharacter();
	const CombatMovementManager& movementManager = curCombatCharacter.mCombatMovementManager;
	const Action* pAttack = mData.mStateData.mpCurAttack;
	EDirection attackDirection = EDirection_ALL;
	EMiniGameStateAction tileType = EMiniGameStateAction_INVALID;
	SDL_Color otherColor = StyleManager::sunYellow;
	std::vector <Tile*> vpTileList;
	switch (mData.mCurStateEnum)
	{
	case EMiniGameState_PLAYER_WAIT_FOR_MOVE_INPUT:
	case EMiniGameState_ENEMY_MOVE_CHARACTER:
		tileType = EMiniGameStateAction_MOVE;
		vpTileList = grid.getPatternTiles(*movementManager.getCurTile(), movementManager.mMovePattern, EDirection_ALL);
		break;
	case EMiniGameState_PLAYER_WAIT_FOR_ATTACK_TILE_INPUT:
	case EMiniGameState_PLAYER_COMPLETE_ACTION_ATTACK:
	case EMiniGameState_ENEMY_TAKE_ACTION:
		tileType = EMiniGameStateAction_ATTACK;
		otherColor = StyleManager::red;
		if (mData.mStateData.mpCurAttack != nullptr)
		{
			attackDirection = (mData.mStateData.mpCurAttack->mNumTilesAffected == ECombatNumTilesRange_DIRECTION and mData.mStateData.mCurAttackDirection != EDirection_NONE and mData.mStateData.mCurAttackDirection != EDirection_INVALID) ? mData.mStateData.mCurAttackDirection : EDirection_ALL;
			vpTileList = grid.getPatternTiles(*movementManager.getCurTile(), pAttack->mPattern, attackDirection);
		}
		break;
	default:
		break;
	}

	for (Tile* pTile : vpTileList)
	{
		const bool inVisionRange = std::find(mpCurState->mData.mvpCombinedCharacterVisionRangeTiles.begin(), mpCurState->mData.mvpCombinedCharacterVisionRangeTiles.end(), pTile) != mpCurState->mData.mvpCombinedCharacterVisionRangeTiles.end();
		if ((inVisionRange || SettingsManager::miniGamePlayerVisionMode) && isPlayableTile(*pTile) 
				&& (tileType != EMiniGameStateAction_MOVE || tileType == EMiniGameStateAction_MOVE && !combatManager.isCharacterOnTile(*pTile)))
		{
			pTile->setCurColor(blendColors(&pTile->mCurColor, &otherColor, .30f));
		}
	}
	pAttack = nullptr;

	// SHOW HOVER CHARACTER's VISION RANGE
	const CombatCharacter* pMouseCharacter = mMouseObjects.mpLastValidMouseCharacter;
	TimeInfo timeInfo = TimeInfo(mMouseObjects.mLastValidCharacterEnter);
	if (pMouseCharacter != nullptr && pMouseCharacter->mType == ECombatCharacterType_ENEMY && timerDone(timeInfo.mDuration, .5f))
	{
		otherColor = StyleManager::lightBlue;
		vpTileList = grid.getPatternTiles(*pMouseCharacter->mCombatMovementManager.getCurTile(), pMouseCharacter->mCombatMovementManager.mVisionPattern, EDirection_ALL);
		for (Tile* pTile : vpTileList)
		{
			const bool inVisionRange = std::find(mpCurState->mData.mvpCombinedCharacterVisionRangeTiles.begin(), mpCurState->mData.mvpCombinedCharacterVisionRangeTiles.end(), pTile) != mpCurState->mData.mvpCombinedCharacterVisionRangeTiles.end();
			if (inVisionRange || SettingsManager::miniGamePlayerVisionMode)
			{
				pTile->setCurColor(blendColors(&pTile->mCurColor, &otherColor, .10f));
			}
		}
	}
	pMouseCharacter = nullptr;
	vpTileList.clear();
}

void MiniGameStateManager::updateCurState(const EMiniGameState state)
{
	mData.mCurStateEnum = state;
	mpCurState = mvpStates[state];
	mpCurState->mData.mNextMiniGameState = EMiniGameState_INVALID;
	mpCurState->start();
}

void MiniGameStateManager::createDebugLog()
{
	// state data at the start of the tick
	if (mData.msPreviousStateDatas.empty())
	{
		mData.mStateData.mDebugLine = " ";
		return;
	}

	const MiniGameStateData& preTickStateData = mData.msPreviousStateDatas.top().second;
	// current state data is post tick
	std::string line = "";
	bool inVisionRange = true;
	switch (mData.mCurStateEnum)
	{
	case EMiniGameState_PLAYER_WAIT_FOR_MOVE_INPUT:
		line = mData.mStateData.getCharacter()->mName + " moved to " + std::to_string(mData.mStateData.mpTileToMoveTo->mRow) + ", " + std::to_string(mData.mStateData.mpTileToMoveTo->mCol) + ".";
		break;

	case EMiniGameState_PLAYER_COMPLETE_ACTION_ATTACK:
	case EMiniGameState_ENEMY_TAKE_ACTION:
		switch (mData.mStateData.mActionPlan)
		{
		case EMiniGameStateAction_ATTACK:
			line = preTickStateData.getCharacter()->mName + " choose to " + mData.mStateData.mpCurAttack->mName
					+ (mData.mStateData.mpCurAttack->mNumTilesAffected == ECombatNumTilesRange_DIRECTION ? (" " + directionToString(mData.mStateData.mCurAttackDirection)) : "") 
					+ (mData.mStateData.mpCurAttack->getCurCooldown() != 0 ? (". " + mData.mStateData.mpCurAttack->mName + " is now on " + std::to_string(mData.mStateData.mpCurAttack->getCurCooldown()) + " turn cooldown") : "")
					+ ((mData.mStateData.mpCurAttack->mLimit > 0 && mData.mStateData.mpCurAttack->getTotalUses() == mData.mStateData.mpCurAttack->mLimit) ? " which cannot be used again" : "");
			if (DEBUG && mData.mStateData.mpCurAttack->getConsecUses() > 1)
			{
				line += " consec " + std::to_string(mData.mStateData.mpCurAttack->getConsecUses()) + " times.";
			}
			else
			{
				line += ".";
			}
			break;
		case EMiniGameStateAction_DEFEND:
			line = preTickStateData.getCharacter()->mName + " choose to defend.";
			break;
		case EMiniGameStateAction_HEAL:
			line = preTickStateData.getCharacter()->mName + " choose to heal.";
			break;
		case EMiniGameStateAction_PASS:
			line = preTickStateData.getCharacter()->mName + " choose to pass.";
			break;
		default:
			break;
		}
		break;

	case EMiniGameState_PLAYER_WAIT_FOR_ACTION_INPUT:
		if (mData.mStateData.mNextMiniGameState == EMiniGameState_BUFFER)
		{
			line = preTickStateData.getCharacter()->mName + " choose to pass.";
		}
		break;

	case EMiniGameState_ENEMY_MOVE_CHARACTER:
		inVisionRange = std::find(mpCurState->mData.mvpCombinedCharacterVisionRangeTiles.begin(), mpCurState->mData.mvpCombinedCharacterVisionRangeTiles.end(), mData.mStateData.getCharacter()->mCombatMovementManager.getCurTile()) != mpCurState->mData.mvpCombinedCharacterVisionRangeTiles.end();
		line = getExplanationOfMoveString(*mData.mStateData.getCharacter(), mData.mStateData.mpTargetCharacter, *mData.mStateData.mpTileLastMovedTo, inVisionRange);
		break;
	case EMiniGameState_BUFFER:
		if (mData.mStateData.mNextMiniGameState == EMiniGameState_CHARACTER_STUNNED)
		{
			line = preTickStateData.getCharacter()->mName + " is stunned.";
		}
		break;
	}

	const std::string characterChanges = getCharacterChangesString();
	if (line != "" && characterChanges != "")
	{
		line += " " + characterChanges;
	}
	else if (characterChanges != "")
	{
		line = characterChanges;
	}


	if (line != "")
	{
		trim(line);
		LoggingManager::get().Log(ELogType_INFO, ELogCategory_EVENT, line);
		if (mData.mStateData.mDebugLine == " ")
		{
			mData.mStateData.mDebugLine = line;
		}
		else
		{
			mData.mStateData.mDebugLine += " \n " + line;
		}
	}
}

std::string MiniGameStateManager::getCharacterChangesString()
{
	const CombatManager& combatManager = mWorldData.getStage()->mCombatManager;
	std::string line = "";
	for (CombatCharacter* pCharacter : combatManager.getAllCharacters())
	{
		std::string curLine = "";
		const CharacterSnapshot characterSnapshot = pCharacter->getSnapshot();

		const int healthChange = characterSnapshot.mHealthChange;
		if (!characterSnapshot.mSpawned && !characterSnapshot.mDied && !characterSnapshot.mSurrendered && !characterSnapshot.mRevived)
		{
			const int defenseChange = characterSnapshot.mDefenseChange;
			if (healthChange > 0) // healed
			{
				curLine += pCharacter->mName + " healed " + std::to_string(healthChange) + ". ";
			}
			else if (healthChange < 0)
			{
				if (defenseChange < 0) // took damage and lost defense
				{
					curLine += pCharacter->mName + " lost " + std::to_string(std::abs(defenseChange)) + " defense and took " + std::to_string(std::abs(healthChange)) + " damage. ";
				}
				else // just took damage
				{
					curLine += pCharacter->mName + " took " + std::to_string(std::abs(healthChange)) + " damage. ";
				}
			}
			else if (defenseChange < 0) // lost defense but not health
			{
				curLine += pCharacter->mName + " lost " + std::to_string(std::abs(defenseChange)) + " defense. ";
			}
			else if (defenseChange > 0) // defended
			{
				curLine += pCharacter->mName + " gained " + std::to_string(defenseChange) + " defense. ";
			}

			if (characterSnapshot.didHealthModifierChange())
			{
				const int healthModifier = pCharacter->getCurHealthModifier();
				if (healthModifier < 0)
				{
					curLine += pCharacter->mName + "'s is posioned " + std::to_string(std::abs(healthModifier)) + " each turn. ";
				}
				else if (healthModifier > 0)
				{
					curLine += pCharacter->mName + "'s is healing " + std::to_string(healthModifier) + " each turn. ";
				}
			}

			const int baseHealthCapacityChange = characterSnapshot.mBaseHealthCapacityChange;
			if (baseHealthCapacityChange < 0)
			{
				curLine += pCharacter->mName + "'s total health capacity permanently dropped to " + std::to_string(pCharacter->getBaseHealthCapacity()) + ". ";
			}
			else if (baseHealthCapacityChange > 0)
			{
				curLine += pCharacter->mName + "'s total health capacity permanently increased to " + std::to_string(pCharacter->getBaseHealthCapacity()) + ". ";
			}
			if (characterSnapshot.didHealthCapacityModifierChange())
			{
				const int curHealthCapacityChange = characterSnapshot.getHealthCapacityModifierChange(pCharacter->getBaseHealthCapacity());
				if (curHealthCapacityChange < 0)
				{
					curLine += pCharacter->mName + "'s total health capacity dropped to " + std::to_string(pCharacter->getCurHealthCapacity()) + ". ";
				}
				else if (curHealthCapacityChange > 0)
				{
					curLine += pCharacter->mName + "'s total health capacity increased to " + std::to_string(pCharacter->getCurHealthCapacity()) + ". ";
				}
			}


			const int baseDefenseCapacityChange = characterSnapshot.mBaseDefenseCapacityChange;
			if (baseDefenseCapacityChange < 0)
			{
				curLine += pCharacter->mName + "'s total defense capacity permanently dropped to " + std::to_string(pCharacter->getBaseDefenseCapacity()) + ". ";
			}
			else if (baseDefenseCapacityChange > 0)
			{
				curLine += pCharacter->mName + "'s total defense capacity permanently increased to " + std::to_string(pCharacter->getBaseDefenseCapacity()) + ". ";
			}
			if (characterSnapshot.didDefenseCapacityModifierChange())
			{
				const int curDefenseCapacityChange = characterSnapshot.getDefenseCapacityModifierChange(pCharacter->getBaseDefenseCapacity());
				if (curDefenseCapacityChange < 0)
				{
					curLine += pCharacter->mName + "'s total defense capacity dropped to " + std::to_string(pCharacter->getCurDefenseCapacity()) + ". ";
				}
				else if (curDefenseCapacityChange > 0)
				{
					curLine += pCharacter->mName + "'s total defense capacity increased to " + std::to_string(pCharacter->getCurDefenseCapacity()) + ". ";
				}
			}

			const int baseDamageChange = characterSnapshot.mBaseAttackDamageChange;
			if (baseDamageChange < 0)
			{
				curLine += pCharacter->mName + "'s total attack damage permanently dropped to " + std::to_string(pCharacter->getBaseDamage()) + ". ";
			}
			else if (baseDamageChange > 0)
			{
				curLine += pCharacter->mName + "'s total attack damage permanently increased to " + std::to_string(pCharacter->getBaseDamage()) + ". ";
			}
			
			if (characterSnapshot.didAttackDamageModifierChange())
			{
				const int curDamageChange = characterSnapshot.getAttackDamageModifierChange(pCharacter->getBaseDamage());
				if ((int)curDamageChange < 0)
				{
					curLine += pCharacter->mName + "'s total attack damage dropped to " + std::to_string(pCharacter->getCurDamage()) + ". ";
				}
				else if ((int)curDamageChange > 0)
				{
					curLine += pCharacter->mName + "'s total attack damage increased to " + std::to_string(pCharacter->getCurDamage()) + ". ";
				}
			}

			const int stunChange = characterSnapshot.mStunChange;
			if (stunChange > 0)
			{
				curLine += pCharacter->mName + " lost " + std::to_string(stunChange) + (stunChange == 1 ? " turn. " : " turns. ");
			}
		}
		else if (characterSnapshot.mRevived)
		{
			curLine += pCharacter->mName + " revived with " + std::to_string(pCharacter->getCurHealth()) + " health. ";
		}
		else if (characterSnapshot.mSpawned && combatManager.getRoundNum() > 0)
		{
			curLine += pCharacter->mName + " spawned with " + std::to_string(pCharacter->getCurHealth()) + " health. ";
		}
		else if (characterSnapshot.mDied)
		{
			curLine += pCharacter->mName + " took " + std::to_string(std::abs(characterSnapshot.mHealthChange)) + " damage and died. ";
		}
		else if (characterSnapshot.mSurrendered)
		{
			curLine += pCharacter->mName + " fled. ";
		}

		if (curLine != "")
		{
			trim(curLine);
			if (line != "")
			{
				line += " ";
			}
			line += curLine;
		}
	}
	return line;
}