#include "miniGameStateManager.h"

MiniGameStateManager::MiniGameStateManager(KeyboardData& keyboardData, MiniGameWorldData& miniGameWorldData, LevelManager& levelManager) : mWorldData(miniGameWorldData)
{
	mvpStates = { new MiniGamePlayerWaitForMoveInput(keyboardData, mData.mStateData, mWorldData, levelManager),
				new MiniGamePlayerMoveCharacter(keyboardData, mData.mStateData, mWorldData, levelManager),
				new MiniGamePlayerWaitForActionInput(keyboardData, mData.mStateData, mWorldData, levelManager),
				new MiniGamePlayerWaitForAttackOptionInput(keyboardData, mData.mStateData, mWorldData, levelManager),
				new MiniGamePlayerWaitForAttackDirectionInput(keyboardData, mData.mStateData, mWorldData, levelManager),
				new MiniGamePlayerWaitForAttackTileInput(keyboardData, mData.mStateData, mWorldData, levelManager),
				new MiniGamePlayerWaitForAttackCharacterInput(keyboardData, mData.mStateData, mWorldData, levelManager),
				new MiniGamePlayerCompleteActionAttack(keyboardData, mData.mStateData, mWorldData, levelManager),
				new MiniGamePlayerCompleteActionDefend(keyboardData, mData.mStateData, mWorldData, levelManager),
				new MiniGamePlayerCompleteActionHeal(keyboardData, mData.mStateData, mWorldData, levelManager),
				new MiniGameEnemyMoveCharacter(keyboardData, mData.mStateData, mWorldData, levelManager),
				new MiniGameEnemyTakeAction(keyboardData, mData.mStateData, mWorldData, levelManager),
				new MiniGameCharacterStunned(keyboardData, mData.mStateData, mWorldData, levelManager),
				new MiniGameBuffer(keyboardData, mData.mStateData, mWorldData, levelManager),
				new MiniGameExit(keyboardData, mData.mStateData, mWorldData, levelManager)
	};
	mData.mCurStateEnum = EMiniGameState_PLAYER_WAIT_FOR_MOVE_INPUT;

	mpCurState = mvpStates[mData.mCurStateEnum];
}

MiniGameStateManager::~MiniGameStateManager()
{
	for (int i = (int)mvpStates.size() - 1; i > -1; i--)
	{
		mvpStates[i]->~MiniGameState();
	}
	mvpStates.clear();
	mpCurState = nullptr;
}

void MiniGameStateManager::start()
{
	CombatManager& combatManager = mWorldData.getStage()->mCombatManager;
	Grid& grid = mWorldData.getStage()->mGrid;
	grid.createPatternLookup(combatManager.getPatternsInPlay());
	combatManager.createCurAliveCharacterList();
	mWorldData.resetStage();
	mData.mStateData.reset();
	CombatCharacter* pCharacter = combatManager.getFromAllCharacters(0);
	mData.mStateData.setCharacter(pCharacter, 0);
	pCharacter->preTick();
	mData.mLastFrameStateEnum = EMiniGameState_INVALID;
	mData.mCurStateEnum = EMiniGameState_PLAYER_WAIT_FOR_MOVE_INPUT;
	mpCurState = mvpStates[mData.mCurStateEnum];
	while (!mData.msPreviousStateDatas.empty())
	{
		mData.msPreviousStateDatas.top().second.~MiniGameStateData();
		mData.msPreviousStateDatas.pop();
		mData.msvPreTickCharacters.pop();
		mData.msvPreTickCharacters2.pop();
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
		mData.msvPreTickCharacters2.push(combatManager.createCombatCharacterSnapShots2());
		mData.msPreviousStateDatas.push(std::pair<EMiniGameState, MiniGameStateData>(mData.mCurStateEnum, mData.mStateData));
		mData.msRoundNum.push(combatManager.getRoundNum());
		mWorldData.getStage()->mCombatManager.resetAllSnapshots();
	}
	mData.mLastFrameStateEnum = mData.mCurStateEnum;

	stage.preTick();
}

void MiniGameStateManager::tick()
{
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
		if (mData.mCurStateEnum != mData.mStateData.mNextMiniGameState && mData.mStateData.mNextMiniGameState != EMiniGameState_EXIT)
		{
			createDebugLog();
		}

		mData.mCurStateEnum = mData.mStateData.mNextMiniGameState;
		mpCurState = mvpStates[mData.mStateData.mNextMiniGameState];
	}
}

void MiniGameStateManager::undo()
{
	bool doneOnce = false;
	if (mData.msPreviousStateDatas.empty())
	{
		return;
	}
	mData.msPreviousStateDatas.pop();
	mData.msvPreTickCharacters.pop();
	mData.msvPreTickCharacters2.pop();

	while (!mData.msPreviousStateDatas.empty() && (!isWaitForInput(mData.mCurStateEnum) || !doneOnce))
	{
		doneOnce = true;
		mData.mCurStateEnum = mData.msPreviousStateDatas.top().first;
		mData.mStateData = mData.msPreviousStateDatas.top().second;
		mData.msPreviousStateDatas.pop();
		mData.mLastFrameStateEnum = mData.msPreviousStateDatas.empty() ? EMiniGameState_INVALID : mData.msPreviousStateDatas.top().first;

		std::vector<FullCharacterSnapshot>& vLastFrameCharacters = mData.msvPreTickCharacters2.top();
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
			pCharacter->mCombatMovementManager.revertToState(characterSnapshot.mMovementManagerSnapshot);
			pCharacter->revertToState(characterSnapshot.mCharacterSnapshot);
		}
		mData.msvPreTickCharacters.pop();
		mData.msvPreTickCharacters2.pop();
		combatManager.setRound(mData.msRoundNum.top());
		mData.msRoundNum.pop();
	}
	updateCurState(mData.mCurStateEnum);
	mData.mTicksSinceUndo = 0;
}

void MiniGameStateManager::printBoard(const ScreenObject& screenObject)
{
	updateTileColors();
	mWorldData.getStage()->mGrid.printGrid(screenObject);
	printCharacters(screenObject);
}

void MiniGameStateManager::printCharacters(const ScreenObject& screenObject)
{
	const CombatManager& combatManager = mWorldData.getStage()->mCombatManager;
	// characters in play
	// sort characters by row, so that characters on rows further down print over characters on rows further up
	std::vector<CombatCharacter*> vpCharactersInPrintOrder = combatManager.getCurAliveCharacters();
	std::sort(vpCharactersInPrintOrder.begin(), vpCharactersInPrintOrder.end(), SortCharacterByTileRow());
	for (CombatCharacter* pCurCombatCharacter : vpCharactersInPrintOrder)
	{
		const SDL_FRect curEntityPositionToPrintTo = hitboxToScreenRect(pCurCombatCharacter->mCombatMovementManager.mHitbox, screenObject);
		SDL_RenderTextureRotated(screenObject.mpRenderer, pCurCombatCharacter->mModel.getTexture(), NULL, &curEntityPositionToPrintTo, NULL, NULL, SDL_FLIP_NONE);
	}

	// ghost enemies
	vpCharactersInPrintOrder = combatManager.getGhostEnemies();
	std::sort(vpCharactersInPrintOrder.begin(), vpCharactersInPrintOrder.end(), SortCharacterByTileRow());
	const Uint8 alpha = 128; // 50% transparency
	for (CombatCharacter* pCurCombatCharacter : vpCharactersInPrintOrder)
	{
		// center x and align with bottom
		const SDL_FRect curEntityPositionToPrintTo = hitboxToScreenRect(pCurCombatCharacter->mCombatMovementManager.mHitbox, screenObject);
		const Uint8 setAlpha = SDL_SetTextureAlphaMod(pCurCombatCharacter->mModel.getTexture(), alpha);
		SDL_RenderTextureRotated(screenObject.mpRenderer, pCurCombatCharacter->mModel.getTexture(), NULL, &curEntityPositionToPrintTo, NULL, NULL, SDL_FLIP_NONE);
		SDL_SetTextureAlphaMod(pCurCombatCharacter->mModel.getTexture(), 255); // set it back so that it doesn't stay at 50% forever
	}
}

void MiniGameStateManager::updateTileColors()
{
	Grid& grid = mWorldData.getStage()->mGrid;
	bool colorWholeGrid = false;

	// figure out if SELECTED OR HIGHLIGHTED
	for (Tile* pCurTile : grid.getAllTiles())
	{
		const SDL_Color curColor = pCurTile->mCurColor;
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
	std::vector <Tile*> vpTileList;
	switch (mData.mCurStateEnum)
	{
	case EMiniGameState_PLAYER_WAIT_FOR_MOVE_INPUT:
	case EMiniGameState_ENEMY_MOVE_CHARACTER:
		tileType = EMiniGameStateAction_MOVE;
		vpTileList = grid.getPatternTiles(*movementManager.getCurTile(), movementManager.getMovePattern(), EDirection_ALL);
		break;
	case EMiniGameState_PLAYER_WAIT_FOR_ATTACK_TILE_INPUT:
	case EMiniGameState_PLAYER_COMPLETE_ACTION_ATTACK:
	case EMiniGameState_ENEMY_TAKE_ACTION:
		tileType = EMiniGameStateAction_ATTACK;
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
		if (isPlayableTile(*pTile))
		{
			colorTile(*pTile, tileType);
		}
	}
}

void MiniGameStateManager::colorTile(Tile& tile, const EMiniGameStateAction tileType)
{
	const CombatManager& combatManager = mWorldData.getStage()->mCombatManager;
	const SDL_Color& curColor = tile.mCurColor;
	SDL_Color otherColor;
	switch (tileType)
	{
	case EMiniGameStateAction_MOVE:
		if (combatManager.isCharacterOnTile(tile))
		{
			return;
		}
		otherColor = StyleManager::sunYellow;
		break;
	case EMiniGameStateAction_ATTACK:
		otherColor = StyleManager::red;
		break;
	default:
		SDL_assert(false);
		break;
	}
	const float alpha = .25f;
	const SDL_Color updatedColor = blendColors(&curColor, &otherColor, alpha);
	tile.setCurColor(updatedColor);
}

void MiniGameStateManager::updateCurState(const EMiniGameState state)
{
	mData.mCurStateEnum = state;
	mpCurState = mvpStates[state];
	mpCurState->mData.mNextMiniGameState = EMiniGameState_INVALID;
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
	std::string line;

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
					+ (mData.mStateData.mpCurAttack->mCurCooldown != 0 ? (". " + mData.mStateData.mpCurAttack->mName + " is now on " + std::to_string(mData.mStateData.mpCurAttack->mCurCooldown) + " turn cooldown") : "");
			if (DEBUG && mData.mStateData.mpCurAttack->getConsecUses() > 1)
			{
				line += " consec " + std::to_string(mData.mStateData.mpCurAttack->getConsecUses()) + " times.";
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
		line = mData.mStateData.getCharacter()->mName + " moved to " + std::to_string(mData.mStateData.mpTileLastMovedTo->mRow) + ", " + std::to_string(mData.mStateData.mpTileLastMovedTo->mCol) + ".";
		break;
	case EMiniGameState_BUFFER:
		if (mData.mStateData.mNextMiniGameState == EMiniGameState_CHARACTER_STUNNED)
		{
			line = preTickStateData.getCharacter()->mName + " is stunned.";
		}
		break;
	}

	const std::string characterChanges = getCharacterChangesString(mWorldData.getStage()->mCombatManager, mData.msvPreTickCharacters.top());
	const std::string characterChanges2 = getCharacterChangesString2(mWorldData.getStage()->mCombatManager);
	SDL_assert(characterChanges == characterChanges2);
	if (line != "" && characterChanges != "")
	{
		line += ". " + characterChanges;
	}
	else if (characterChanges != "")
	{
		line = characterChanges;
	}


	if (line != "")
	{
		LoggingManager::get().Log(ELogType_INFO, ELogCategory_EVENT, line);
		mData.mStateData.mDebugLine = line;
	}
}