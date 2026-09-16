#include "miniGameState.h"
#include "settingsManager.h"

MiniGameState::MiniGameState(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, LevelManager& levelManager) 
		: mKeyboardData(keyboardData), mData(data), mWorldData(worldData), mLevelManager(levelManager){}

void MiniGameState::useInput(const EMiniGameState curStateEnum, const ScreenObject& screenObject) 
{
	if (mKeyboardData.mKeyState[int(SettingsManager::skipLevel)] && !mKeyboardData.mLastFrameKeyState[int(SettingsManager::skipLevel)])
	{
		LoggingManager::get().Log(ELogType_INFO, ELogCategory_KEYBOARD, "skip level");
		mLevelManager.mpNextLevelData = mWorldData.getNextLevelData();
		return;
	}

	if (curStateEnum == EMiniGameState_PLAYER_WAIT_FOR_MOVE_INPUT or curStateEnum == EMiniGameState_PLAYER_WAIT_FOR_ATTACK_TILE_INPUT)
	{
		float x;
		float y;
		SDL_GetMouseState(&x, &y);
		
		Vect2 pos((int)(x / screenObject.mGameScreenToGameLevelChunkRatio), (int)(y / screenObject.mGameScreenToGameLevelChunkRatio));
		
		highlightTile(pos);
		if (mKeyboardData.mKeyState[int(EKeyboardInput_MOUSE_LEFT)])
		{
			selectTile(pos);
		}
	}
};

void MiniGameState::highlightTile(const Vect2& pos)
{
	Grid& grid = mWorldData.getStage()->mGrid;
	Tile* pMouseTile = grid.useMouseInput(pos.getX(), pos.getY());
	if (pMouseTile)
	{
		pMouseTile->setMode(ECombatTileMode_HIGHLIGHTED);
	}
	pMouseTile = nullptr;
}


MiniGamePlayerWaitForMoveInput::MiniGamePlayerWaitForMoveInput(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, levelManager){;}

void MiniGamePlayerWaitForMoveInput::selectTile(const Vect2& pos)
{
	Grid& grid = mWorldData.getStage()->mGrid;
	Tile* pMouseTile = grid.useMouseInput(pos.getX(), pos.getY());
	if (pMouseTile != nullptr && isPlayableTile(*pMouseTile))
	{
		pMouseTile->setMode(ECombatTileMode_SELECTED);
		moveToTile(*pMouseTile);	
	}
	pMouseTile = nullptr;
}

void MiniGamePlayerWaitForMoveInput::moveToTile(Tile& givenTile)
{
	mData.getCharacter()->mCombatMovementManager.setMoveTileCoords();
	if (mData.getCharacter()->mCombatMovementManager.isTileInMoveRange(givenTile) && !mWorldData.getStage()->mCombatManager.isCharacterOnTile(givenTile) && isPlayableTile(givenTile))
	{
		postTick(givenTile);
	}
}

void MiniGamePlayerWaitForMoveInput::postTick(Tile& tileToMoveTo)
{
	mData.mNextMiniGameState = EMiniGameState_PLAYER_MOVE_CHARACTER;
	mData.mpTileToMoveTo = &tileToMoveTo;
	mData.getCharacter()->mCombatMovementManager.setCurTile(&tileToMoveTo);
}


MiniGamePlayerMoveCharacter::MiniGamePlayerMoveCharacter(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, levelManager){;}

void MiniGamePlayerMoveCharacter::tick()
{
	mData.getCharacter()->mCombatMovementManager.setCurTile(mData.mpTileToMoveTo);
	postTick();
}

void MiniGamePlayerMoveCharacter::postTick()
{
	mData.mNextMiniGameState = EMiniGameState_PLAYER_WAIT_FOR_ACTION_INPUT;
	mData.mpTileToMoveTo = nullptr;
}



MiniGamePlayerWaitForActionInput::MiniGamePlayerWaitForActionInput(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, levelManager){;}

void MiniGamePlayerWaitForActionInput::postTick(const EMiniGameState nextStateEnum)
{
	if (nextStateEnum == EMiniGameState_BUFFER)
	{
		setUpForBufferState(mWorldData.getStage()->mCombatManager, mData);
	}
	mData.mNextMiniGameState = nextStateEnum;
}



MiniGamePlayerWaitForAttackOptionInput::MiniGamePlayerWaitForAttackOptionInput(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, levelManager){;}

void MiniGamePlayerWaitForAttackOptionInput::postTick(Action& attack)
{
	mData.mpCurAttack = &attack;
	switch (attack.mNumTilesAffected)
	{
	case ECombatNumTilesRange_ALL:
		mData.mCurAttackDirection = EDirection_ALL;
		mData.mNextMiniGameState = EMiniGameState_PLAYER_COMPLETE_ACTION_ATTACK;
		break;
	case ECombatNumTilesRange_DIRECTION:
		mData.mNextMiniGameState = EMiniGameState_PLAYER_WAIT_FOR_ATTACK_DIRECTION_INPUT;
		break;
	case ECombatNumTilesRange_ONE:
		if (attack.mPatternType == ECombatActionGridPattern_WHOLE_GRID)
		{
			mData.mNextMiniGameState = EMiniGameState_PLAYER_WAIT_FOR_ATTACK_CHARACTER_INPUT;
			mData.mTargetCharacterType = mData.mpCurAttack->mActionTargetType;
		}
		else
		{
			mData.mCurAttackDirection = EDirection_ALL;
			mData.mNextMiniGameState = EMiniGameState_PLAYER_WAIT_FOR_ATTACK_TILE_INPUT;
		}
	}
}



MiniGamePlayerWaitForAttackDirectionInput::MiniGamePlayerWaitForAttackDirectionInput(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, levelManager){;}

void MiniGamePlayerWaitForAttackDirectionInput::postTick(const EDirection curAttackDirection)
{
	mData.mCurAttackDirection = curAttackDirection;
	mData.mNextMiniGameState = EMiniGameState_PLAYER_COMPLETE_ACTION_ATTACK;
}


MiniGamePlayerWaitForAttackTileInput::MiniGamePlayerWaitForAttackTileInput(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, levelManager) { ; }

void MiniGamePlayerWaitForAttackTileInput::selectTile(const Vect2& pos)
{
	Grid& grid = mWorldData.getStage()->mGrid;
	Tile* pMouseTile = grid.useMouseInput(pos.getX(), pos.getY());
	if (pMouseTile != nullptr && tileInAttackRange(*mData.mpCurAttack, mData.mCurAttackDirection, grid, pMouseTile, mData.getCharacter()->mCombatMovementManager.getCurTile()))
	{
		pMouseTile->setMode(ECombatTileMode_SELECTED);
		mData.mvpTilesToAttack = { pMouseTile };
		postTick();	
	}
	pMouseTile = nullptr;
}

void MiniGamePlayerWaitForAttackTileInput::postTick() { mData.mNextMiniGameState = EMiniGameState_PLAYER_COMPLETE_ACTION_ATTACK; }


MiniGamePlayerWaitForAttackCharacterInput::MiniGamePlayerWaitForAttackCharacterInput(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, levelManager) { ; }

void MiniGamePlayerWaitForAttackCharacterInput::postTick(CombatCharacter* pTarget)
{
	if (pTarget->mType == mData.mTargetCharacterType)
	{
		mData.mpTargetCharacter = pTarget;
		mData.mNextMiniGameState = EMiniGameState_PLAYER_COMPLETE_ACTION_ATTACK;
	}
}


MiniGamePlayerCompleteActionAttack::MiniGamePlayerCompleteActionAttack(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, levelManager){;}

void MiniGamePlayerCompleteActionAttack::tick()
{
	if (mData.mTicks < mData.mTicksBeforeAction)
	{
		mData.mTicks += 1;
	}
	else
	{
		attackTiles();
	}
}

void MiniGamePlayerCompleteActionAttack::attackTiles()
{
	CombatManager& combatManager = mWorldData.getStage()->mCombatManager;
	if (mData.mpTargetCharacter != nullptr)
	{
		combatManager.attack(*mData.getCharacter(), *mData.mpTargetCharacter, *mData.mpCurAttack);
	}
	else
	{
		const Grid& grid = mWorldData.getStage()->mGrid;
		std::vector <Tile* > vpTilesToAttack;
		if (mData.mpCurAttack->mPatternType == ECombatActionGridPattern_WHOLE_GRID)
		{
			vpTilesToAttack = grid.getAllTiles();
		}
		else if (mData.mvpTilesToAttack.size() > 0)
		{
			vpTilesToAttack = mData.mvpTilesToAttack;
		}
		else
		{
			const std::vector <TileCoords> vTileCoords = returnTileCoords(*mData.getCharacter()->mCombatMovementManager.getCurTile(), mData.mpCurAttack->mPatternType, mData.mpCurAttack->mNum, mData.mpCurAttack->mOut, mData.mCurAttackDirection);
			for (const TileCoords& curCoords : vTileCoords)
			{
				Tile* pTile = grid.findTile(curCoords);
				if (pTile != nullptr)
				{
					vpTilesToAttack.push_back(pTile);
				}
			}
		}
		combatManager.attackMultipleTiles(*mData.getCharacter(), vpTilesToAttack, *mData.mpCurAttack);
	}
	postTick();
}

void MiniGamePlayerCompleteActionAttack::postTick()
{
	setUpForBufferState(mWorldData.getStage()->mCombatManager, mData);
	mData.mActionPlan = EMiniGameStateAction_ATTACK;
}


MiniGamePlayerCompleteActionDefend::MiniGamePlayerCompleteActionDefend(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, levelManager){;}

void MiniGamePlayerCompleteActionDefend::tick()
{
	mData.getCharacter()->defend();
	postTick();
}

void MiniGamePlayerCompleteActionDefend::postTick()
{
	setUpForBufferState(mWorldData.getStage()->mCombatManager, mData);
	mData.mActionPlan = EMiniGameStateAction_DEFEND;
}


MiniGamePlayerCompleteActionHeal::MiniGamePlayerCompleteActionHeal(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, levelManager) { ; }

void MiniGamePlayerCompleteActionHeal::tick()
{
	// self heal
	mData.getCharacter()->heal(mData.getCharacter()->getHealAmount());
	postTick();
}

void MiniGamePlayerCompleteActionHeal::postTick()
{
	setUpForBufferState(mWorldData.getStage()->mCombatManager, mData);
	mData.mActionPlan = EMiniGameStateAction_HEAL;
}




MiniGameEnemyMoveCharacter::MiniGameEnemyMoveCharacter(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, levelManager){;}

void MiniGameEnemyMoveCharacter::tick()
{
	if (mData.mTicks <= 0)
	{
		decideTileToMoveTo();
	}

	if (mData.mTicks < mData.mTicksBeforeAction)
	{
		mData.mTicks += 1;
	}
	else
	{
		mData.getCharacter()->mCombatMovementManager.setCurTile(mData.mpTileToMoveTo);
		mData.mTicks = -1;
		postTick();
	}
}

void MiniGameEnemyMoveCharacter::decideTileToMoveTo()
{
	const Grid&				grid			= mWorldData.getStage()->mGrid;
	const CombatManager&	combatManager	= mWorldData.getStage()->mCombatManager;
	const CombatCharacter&	curEnemy		= *mData.getCharacter();
	mData.mTicks = 0;

	// get all tiles that enemy can actually move to
	std::vector <Tile*> vpAllPossibleMoveTiles = getPlayableTiles(curEnemy, grid, combatManager);
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, (curEnemy.mName + " is acting " + getActionBehaviorString(curEnemy.mCombatMovementManager.getCurActionBehavior())));
	switch (curEnemy.mCombatMovementManager.getCurActionBehavior())
	{
	case EActionBehavior_AGGRESSIVE_MELEE:	aggressiveMeleeMove(vpAllPossibleMoveTiles);	break;
	case EActionBehavior_AGGRESSIVE_RANGED:	aggressiveRangedMove(vpAllPossibleMoveTiles);	break;
	case EActionBehavior_DEFENSIVE_MELEE:	defensiveMeleeMove(vpAllPossibleMoveTiles);		break;
	case EActionBehavior_DEFENSIVE_RANGED:	defensiveRangedMove(vpAllPossibleMoveTiles);	break;
	case EActionBehavior_SUPPORTIVE:		supportiveMove(vpAllPossibleMoveTiles);			break;
	default:	
		SDL_assert(false);
		break;
	}

	if (mData.mpTileToMoveTo == nullptr)
	{
		SDL_assert(false);
	}
	else
	{
		LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Moving to tile " + mData.mpTileToMoveTo->mName));
	}
}

void MiniGameEnemyMoveCharacter::aggressiveMeleeMove(const std::vector <Tile*>& vpAllPossibleMoveTiles) { mData.mpTileToMoveTo = getMostAggressiveTile(vpAllPossibleMoveTiles, true); }

void MiniGameEnemyMoveCharacter::aggressiveRangedMove(const std::vector <Tile*>& vpAllPossibleMoveTiles) { mData.mpTileToMoveTo = getMostAggressiveTile(vpAllPossibleMoveTiles, false); }

void MiniGameEnemyMoveCharacter::defensiveMeleeMove(const std::vector <Tile*>& vpAllPossibleMoveTiles) { mData.mpTileToMoveTo = getMostDefensiveTile(vpAllPossibleMoveTiles, true); }

void MiniGameEnemyMoveCharacter::defensiveRangedMove(const std::vector <Tile*>& vpAllPossibleMoveTiles) { mData.mpTileToMoveTo = getMostDefensiveTile(vpAllPossibleMoveTiles, false); }

void MiniGameEnemyMoveCharacter::pactPacticsMove(const std::vector <Tile*>& vpAllPossibleMoveTiles) { mData.mpTileToMoveTo = getPactTacticsTile(vpAllPossibleMoveTiles); }

void MiniGameEnemyMoveCharacter::supportiveMove(const std::vector <Tile*>& vpAllPossibleMoveTiles) { mData.mpTileToMoveTo = getMostSupportiveTile(vpAllPossibleMoveTiles); }


Tile* MiniGameEnemyMoveCharacter::getMostAggressiveTile(const std::vector <Tile*>& vpAllPossibleMoveTiles, const bool melee) const
{
	// priortize num characters that can attack
	Tile* pBestTileToMoveTo = getMostDamageTile(vpAllPossibleMoveTiles, ECombatActionCategoryType_ATTACK, melee);
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, "Most damaging tile: " + pBestTileToMoveTo->mName);
	return pBestTileToMoveTo;
}

Tile* MiniGameEnemyMoveCharacter::getMostDefensiveTile(const std::vector <Tile*>& vpAllPossibleMoveTiles, const bool melee) const
{
	// find tile can't get attack from
	float minDistanceAway = melee ? FLT_MAX : 0;
	std::vector<Tile*> pBestTilesToMoveTo;

	for (Tile* pTile : vpAllPossibleMoveTiles)
	{
		if (safeTile(mWorldData.getStage()->mCombatManager.getCurAlivePlayers(), *mData.getCharacter(), pTile, mWorldData.getStage()->mGrid))
		{
			LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Safe tile: " + pTile->mName));
			pBestTilesToMoveTo.push_back(pTile);
		}	
	}

	Tile* pBestTileToMoveTo = nullptr;
	if ((int)pBestTilesToMoveTo.size() == 0)
	{
		// no safe tiles
		if (melee)
		{
			pBestTileToMoveTo = moveCloserToCharacterType(vpAllPossibleMoveTiles, ECombatCharacterType_PLAYER);
			LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("No defensive tile, moving closer to players via " + pBestTileToMoveTo->mName));
		}
		else
		{
			pBestTileToMoveTo = moveAwayFromCharacterType(vpAllPossibleMoveTiles, ECombatCharacterType_PLAYER);
			LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("No defensive tile, moved further from to players via " + pBestTileToMoveTo->mName));
		}
	}
	else
	{
		// safe tile
		pBestTileToMoveTo = melee ? moveCloserToCharacterType(pBestTilesToMoveTo, ECombatCharacterType_PLAYER) : moveAwayFromCharacterType(pBestTilesToMoveTo, ECombatCharacterType_PLAYER);
		LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Most defensive tile: " + pBestTileToMoveTo->mName));
	}
	return pBestTileToMoveTo;
}

Tile* MiniGameEnemyMoveCharacter::getPactTacticsTile(const std::vector <Tile*>& vpAllPossibleMoveTiles) const
{
	// attempt to encircle the players
	// best best player to encircle
	const CombatManager& combatManager = mWorldData.getStage()->mCombatManager;
	const CombatCharacter& curEnemy = *mData.getCharacter();
	float outDist;
	const CombatCharacter* pPlayerTarget = getClosestCharacterType(combatManager, curEnemy.mCombatMovementManager.getCurTile(), ECombatCharacterType_PLAYER, outDist);
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Targeting " + (pPlayerTarget == nullptr ? " NULL " : pPlayerTarget->mName) + " who is " + floatToString(outDist) + " away"));
	SDL_assert(pPlayerTarget != nullptr);
	if (pPlayerTarget == nullptr) { return moveCloserToCharacterType(vpAllPossibleMoveTiles, ECombatCharacterType_PLAYER); }

	// get tiles circling the player
	const std::vector<Tile*> vpCircleTiles = returnEncirclingTiles(*pPlayerTarget, vpAllPossibleMoveTiles);
	if ((int)vpCircleTiles.size() == 0)
	{
		LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, "No encircling tiles");
		return moveCloserToCharacterType(vpAllPossibleMoveTiles, ECombatCharacterType_PLAYER);
	}
	else
	{
		LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Found " + std::to_string(vpCircleTiles.size()) + " encircling tiles"));
	}

	// find enemies encirling the target player
	float maxDistanceFromEnemy = 0;
	CombatCharacter* pFurthestEnemy = nullptr;
	const std::vector<CombatCharacter*> vpPackEnemies = findEncirclingPackMembers(*pPlayerTarget);

	if ((int)vpPackEnemies.size() == 0)
	{
		// no enemies are encircling the target player, pick the closest encircling tile
		LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, "No encircling enemies.");
		Tile* pClosestTile = tileShortestDistanceAway(vpCircleTiles, curEnemy);
		LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, "Closest tile: " + pClosestTile->mName);
		return pClosestTile;
	}

	// try to find closest encircling tile spaced from all pack enemies
	Tile* pBestTile = getBestEncircleTile(vpCircleTiles, vpPackEnemies);
	if (pBestTile == nullptr)
	{
		// no encircling tiles within pack range, move away from enemies to build space
		LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, "No encircling tile spaced from pack.");
		return moveAwayFromCharacterType(vpCircleTiles,  ECombatCharacterType_ENEMY);
	}

	// found a good encircling tile
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Found " + (pBestTile == nullptr ? " null " : pBestTile->mName)));
	return pBestTile;
}

Tile* MiniGameEnemyMoveCharacter::getMostSupportiveTile(const std::vector <Tile*>& vpAllPossibleMoveTiles) const
{
	// priortize num characters that can effect
	const bool melee = false;
	Tile* pBestTileToMoveTo = getMostDamageTile(vpAllPossibleMoveTiles, ECombatActionCategoryType_SUPPORT, melee);
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, "Most supportive tile: " + pBestTileToMoveTo->mName);
	return pBestTileToMoveTo;
}

Tile* MiniGameEnemyMoveCharacter::getMostDamageTile(const std::vector <Tile*>& vpAllPossibleMoveTiles, const ECombatActionCategoryType actionType, const bool melee) const
{
	const CombatManager& combatManager = mWorldData.getStage()->mCombatManager;
	const Grid& grid = mWorldData.getStage()->mGrid;
	CombatCharacter& curEnemy = *mData.getCharacter();
	int maxNumberOfCharactersCanAttack = 0;
	std::vector<Tile*> pBestMoveTiles;
	// find move tiles with an action that targets the most targets
	for (const Action* pAction : (actionType == ECombatActionCategoryType_ATTACK ? curEnemy.mCombatMovementManager.getAttacks() : curEnemy.mCombatMovementManager.getSupports()))
	{
		for (Tile* pMoveTile : vpAllPossibleMoveTiles)
		{
			std::vector<Tile*> vpPlayerTiles = returnTilesFromActionWithCharactersOnThem(combatManager, grid, pMoveTile, *pAction, EDirection_ALL);
			const int curNumCharactersCanAttack = (int)vpPlayerTiles.size();
			if (curNumCharactersCanAttack > maxNumberOfCharactersCanAttack)
			{
				// can attack more things
				LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Found tile " + pMoveTile->mName + " that can reach " + std::to_string(curNumCharactersCanAttack) + " characters"));
				maxNumberOfCharactersCanAttack = curNumCharactersCanAttack;
				pBestMoveTiles = { pMoveTile };
			}
			else if (curNumCharactersCanAttack == maxNumberOfCharactersCanAttack)
			{
				LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Found tile " + pMoveTile->mName + " that can reach " + std::to_string(curNumCharactersCanAttack) + " characters"));
				pBestMoveTiles.push_back(pMoveTile);
			}
		}
	}
	// move closer/ further to players
	return melee ? moveCloserToCharacterType(pBestMoveTiles, ECombatCharacterType_PLAYER) : moveAwayFromCharacterType(pBestMoveTiles, ECombatCharacterType_PLAYER);
}

// attempt to move closer to the given character type by
// moving closest to the closest character of the given character type
// if no move is possible, return the enemy's current tile
Tile* MiniGameEnemyMoveCharacter::moveCloserToCharacterType(const std::vector <Tile*>& vpAllPossibleMoveTiles, const ECombatCharacterType targetCharacterType) const
{
	const CombatManager& combatManager = mWorldData.getStage()->mCombatManager;
	const CombatCharacter& curEnemy = *mData.getCharacter();
	float minDistanceFromCharacterType = FLT_MAX;
	Tile* pCurTileToMoveTo = curEnemy.mCombatMovementManager.getCurTile();
	for (const CombatCharacter* pCurCharacter : targetCharacterType == ECombatCharacterType_PLAYER ? combatManager.getCurAlivePlayers() : combatManager.getCurAliveEnemies())
	{
		if (pCurCharacter == &curEnemy) 
		{
			continue;
		}
		const float curDistanceFromCharacterType = getDistanceBetweenTiles(*curEnemy.mCombatMovementManager.getCurTile(), *pCurCharacter->mCombatMovementManager.getCurTile());
		if (curDistanceFromCharacterType <= minDistanceFromCharacterType)
		{
			LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Found target " + pCurCharacter->mName + " that is " + floatToString(curDistanceFromCharacterType) + " away"));
			minDistanceFromCharacterType = curDistanceFromCharacterType;
			float minTileDistanceFromPlayer = FLT_MAX;
			for (Tile* pCurTile : vpAllPossibleMoveTiles)
			{
				const float tileDistanceFromPlayer = getDistanceBetweenTiles(*pCurTile, *pCurCharacter->mCombatMovementManager.getCurTile());
				if (tileDistanceFromPlayer < minTileDistanceFromPlayer)
				{
					LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Found tile " + pCurTile->mName + " that is " + floatToString(tileDistanceFromPlayer) + " away from targets"));
					minTileDistanceFromPlayer = tileDistanceFromPlayer;
					pCurTileToMoveTo = pCurTile;
				}
			}
		}
	}
	return pCurTileToMoveTo;
}

// attempt to further away from the given character type by
// moving further away from closest character of the given character type
// if no move is possible, return the enemy's current tile
Tile* MiniGameEnemyMoveCharacter::moveAwayFromCharacterType(const std::vector <Tile*>& vpAllPossibleMoveTiles, const ECombatCharacterType targetCharacterType) const
{
	const CombatManager& combatManager = mWorldData.getStage()->mCombatManager;
	const CombatCharacter& curEnemy = *mData.getCharacter();
	float minDistanceFromCharacterType = FLT_MAX;
	Tile* pCurTileToMoveTo = curEnemy.mCombatMovementManager.getCurTile();
	const std::vector<CombatCharacter*> vpCharacters = targetCharacterType == ECombatCharacterType_PLAYER ? combatManager.getCurAlivePlayers() : combatManager.getCurAliveEnemies();
	for (const CombatCharacter* pCurCharacter : vpCharacters)
	{
		if (pCurCharacter == &curEnemy)
		{
			continue;
		}
		const float curDistanceFromCharacterType = getDistanceBetweenTiles(*curEnemy.mCombatMovementManager.getCurTile(), *pCurCharacter->mCombatMovementManager.getCurTile());
		if (curDistanceFromCharacterType <= minDistanceFromCharacterType)
		{
			// closer character
			LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Found target " + pCurCharacter->mName + " that is " + floatToString(curDistanceFromCharacterType) + " away"));
			minDistanceFromCharacterType = curDistanceFromCharacterType;
			float maxTileDistanceFromCharacterType = 0;
			for (Tile* pCurTile : vpAllPossibleMoveTiles)
			{
				const float tileDistanceFromCharacterType = getDistanceBetweenTiles(*pCurTile, *pCurCharacter->mCombatMovementManager.getCurTile());
				if (tileDistanceFromCharacterType > maxTileDistanceFromCharacterType)
				{
					maxTileDistanceFromCharacterType = tileDistanceFromCharacterType;
					LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Found tile " + pCurTile->mName + " that is " + floatToString(tileDistanceFromCharacterType) + " away from targets"));
					pCurTileToMoveTo = pCurTile;
				}
			}
		}
	}
	return pCurTileToMoveTo;
}

// go through all actions and figure out which action has the greatest range
float MiniGameEnemyMoveCharacter::getMaxActionDist() const
{
	float maxActionRange = 0;
	CombatCharacter& curEnemy = *mData.getCharacter();
	for (const Action& action : curEnemy.mCombatMovementManager.getActions())
	{
		if (action.canUse())
		{
			float actionRange = action.mPatternType == ECombatActionGridPattern_WHOLE_GRID ? 0.0f : (float)action.mNum + (float)action.mOut;
			maxActionRange = std::max(maxActionRange, actionRange);
		}
	}
	return maxActionRange;
}

// gets encircling tiles around a target character
std::vector <Tile*> MiniGameEnemyMoveCharacter::returnEncirclingTiles(const CombatCharacter& target, const std::vector<Tile*>& vpAllPossibleMoveTiles) const
{
	float rangeFromPlayer = std::min(getMaxActionDist(), mIdealRangeFromPlayer);
	std::vector<Tile*> vpCircleTiles;
	for (Tile* pCurTile : vpAllPossibleMoveTiles)
	{
		const float distance = getDistanceBetweenTiles(*pCurTile, *target.mCombatMovementManager.getCurTile());
		if (withinRange(distance, rangeFromPlayer, mMargin))
		{
			// encircling tile
			vpCircleTiles.push_back(pCurTile);
		}
	}
	return vpCircleTiles;
}

// finds enemies already encircling the target
std::vector<CombatCharacter*> MiniGameEnemyMoveCharacter::findEncirclingPackMembers(const CombatCharacter& target) const
{
	// find enemies encirling the target player (within idealRangeFromPlayer away from the player)
	std::vector<CombatCharacter*> vpPackEnemies;
	for (CombatCharacter* pEnemy : mWorldData.getStage()->mCombatManager.getCurAliveEnemies())
	{
		if (pEnemy == mData.getCharacter())
		{
			continue;
		}
		const float distanceFromPlayer = getDistanceBetweenTiles(*pEnemy->mCombatMovementManager.getCurTile(), *target.mCombatMovementManager.getCurTile());
		if (distanceFromPlayer < mIdealRangeFromPlayer + mMargin)
		{
			vpPackEnemies.push_back(pEnemy);
		}
	}
	return vpPackEnemies;
}

// returns closest tile with minimum spacing between all pack enemies
Tile* MiniGameEnemyMoveCharacter::getBestEncircleTile(const std::vector<Tile*>& vpCircleTiles, const std::vector<CombatCharacter*>& vpPackMembers) const
{
	// try to find tiles with minimum spacing between all pack enemies
	std::vector<Tile*> vpSpacedCircleTiles;
	for (Tile* pTile : vpCircleTiles)
	{
		if (encirclingTile(vpPackMembers, mIdealRangeFromPack, pTile))
		{
			vpSpacedCircleTiles.push_back(pTile);
		}
	}
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Found " + std::to_string(vpSpacedCircleTiles.size()) + " encircling tiles within pack range."));
	// return the one closest
	return tileShortestDistanceAway(vpSpacedCircleTiles, *mData.getCharacter());
}

void MiniGameEnemyMoveCharacter::postTick()
{
	mData.mNextMiniGameState = EMiniGameState_ENEMY_TAKE_ACTION;
	mData.mpTileLastMovedTo = mData.mpTileToMoveTo;
	mData.mpTileToMoveTo = nullptr;
}



MiniGameEnemyTakeAction:: MiniGameEnemyTakeAction(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, levelManager){;}

void MiniGameEnemyTakeAction::tick()
{
	if (mData.mTicks < mData.mTicksBeforeAction)
	{
		mData.mTicks += 1;
		if (mData.mTicks == int(mData.mTicksBeforeAction / 2))
		{
			planAction();
		}
	}
	else
	{
		performAction();
		postTick();
	}
}

void MiniGameEnemyTakeAction::planAction()
{
	switch (mData.getCharacter()->mCombatMovementManager.getCurActionBehavior())
	{
	case EActionBehavior_AGGRESSIVE_MELEE:
	case EActionBehavior_AGGRESSIVE_RANGED:
		planAggressiveAction();
		break;
	case EActionBehavior_DEFENSIVE_MELEE:
	case EActionBehavior_DEFENSIVE_RANGED:
		planDefensiveAction();
		break;
	case EActionBehavior_PACT_TACTICS:
	case EActionBehavior_SUPPORTIVE:
		planSupportiveAction();
		break;
	default:
		SDL_assert(false);
		break;
	}
}

bool MiniGameEnemyTakeAction::shouldAttack()
{
	const CombatManager& combatManager	= mWorldData.getStage()->mCombatManager;
	const Grid& grid					= mWorldData.getStage()->mGrid;
	Action* pBestAttack					= nullptr;
	std::vector<Tile*> vpBestTilesToAttack;
	float maxDamageOutput	= -1.0f;
	EDirection attackDir	= EDirection_NONE;

	// figure out if enemy can attack any characters
	// choose the attack with the highest damage output
	for (Action& attack : mData.getCharacter()->mCombatMovementManager.getActions())
	{
		if (!attack.canUse())
		{
			continue;
		}
		Tile* pTile = nullptr;
		std::vector <Tile*> vpTilesToAttackWithCharacters;
		EDirection curBestDirection = EDirection_INVALID;
		
		switch (attack.mNumTilesAffected)
		{
		case ECombatNumTilesRange_ALL:
			curBestDirection = EDirection_ALL;
			vpTilesToAttackWithCharacters = returnTilesFromActionWithCharactersOnThem(combatManager, grid, mData.getCharacter()->mCombatMovementManager.getCurTile(), attack, EDirection_ALL);
			break;
		case ECombatNumTilesRange_DIRECTION:
			for (int i = 0; i < 4; i++)
			{
				const std::vector <Tile*> vpCurDirectionalTilesToAttackWithCharacters = returnTilesFromActionWithCharactersOnThem(combatManager, grid, mData.getCharacter()->mCombatMovementManager.getCurTile(), attack, (EDirection)i);
				if (vpCurDirectionalTilesToAttackWithCharacters.size() > vpTilesToAttackWithCharacters.size())
				{
					vpTilesToAttackWithCharacters = vpCurDirectionalTilesToAttackWithCharacters;
					curBestDirection = (EDirection)i;
				}
			}
			break;
		case ECombatNumTilesRange_ONE:
			curBestDirection = EDirection_ALL;
			pTile = returnTileFromAttackWithLowestHealthPlayer(combatManager, grid, mData.getCharacter()->mCombatMovementManager.getCurTile(), attack, EDirection_ALL);
			if (pTile != nullptr)
			{
				vpTilesToAttackWithCharacters = { pTile };
			}
			pTile = nullptr;
			break;
		default:
			SDL_assert(false);
		}

		const float damageOutput = (int)vpTilesToAttackWithCharacters.size() * getDamageOutput(attack, mData.getCharacter()->getCurDamage());
		if (damageOutput > maxDamageOutput && ((int)vpTilesToAttackWithCharacters.size() != 0) && !(attack.mCategory == ECombatActionCategoryType_ATTACK && ((int)damageOutput) == 0))
		{
			maxDamageOutput		= damageOutput;
			vpBestTilesToAttack = vpTilesToAttackWithCharacters;
			pBestAttack			= &attack;
			attackDir			= curBestDirection;
		}
		vpTilesToAttackWithCharacters.clear();
	}
	

	if (vpBestTilesToAttack.size() == 0)
	{
		return false;
	}

	mData.mpCurAttack			= pBestAttack;
	mData.mvpTilesToAttack		= vpBestTilesToAttack;
	mData.mCurAttackDirection	= attackDir;
	pBestAttack = nullptr;
	vpBestTilesToAttack.clear();
	return true;
}

bool MiniGameEnemyTakeAction::shouldSupport()
{
	const CombatManager& combatManager = mWorldData.getStage()->mCombatManager;
	const Grid& grid = mWorldData.getStage()->mGrid;
	Action* pBestAttack = nullptr;
	std::vector<Tile*> vpBestTilesToAttack;
	EDirection attackDir = EDirection_NONE;
	float maxDamageOutput = 0.0f;
	// figure out if enemy can attack any characters
	// choose the attack with the highest damage output
	for (Action& attack : mData.getCharacter()->mCombatMovementManager.getActions())
	{
		if (!attack.canUse() || attack.mCategory != ECombatActionCategoryType_SUPPORT)
		{
			continue;
		}
		Tile* pTile = nullptr;
		std::vector <Tile*> vpTilesToAttackWithCharacters;
		EDirection curBestDirection = EDirection_INVALID;

		switch (attack.mNumTilesAffected)
		{
		case ECombatNumTilesRange_ALL:
			curBestDirection = EDirection_ALL;
			vpTilesToAttackWithCharacters = returnTilesFromActionWithCharactersOnThem(combatManager, grid, mData.getCharacter()->mCombatMovementManager.getCurTile(), attack, EDirection_ALL);
			break;
		case ECombatNumTilesRange_DIRECTION:
			for (int i = 0; i < 4; i++)
			{
				const std::vector <Tile*> vpCurDirectionalTilesToAttackWithCharacters = returnTilesFromActionWithCharactersOnThem(combatManager, grid, mData.getCharacter()->mCombatMovementManager.getCurTile(), attack, (EDirection)i);
				if (vpCurDirectionalTilesToAttackWithCharacters.size() > vpTilesToAttackWithCharacters.size())
				{
					vpTilesToAttackWithCharacters = vpCurDirectionalTilesToAttackWithCharacters;
					curBestDirection = (EDirection)i;
				}
			}
			break;
		case ECombatNumTilesRange_ONE:
			curBestDirection = EDirection_ALL;
			pTile = returnTileFromAttackWithLowestHealthPlayer(combatManager, grid, mData.getCharacter()->mCombatMovementManager.getCurTile(), attack, EDirection_ALL);
			if (pTile != nullptr)
			{
				vpTilesToAttackWithCharacters = { pTile };
			}
			pTile = nullptr;
			break;
		default:
			SDL_assert(false);
		}

		const float damageOutput = (int)vpTilesToAttackWithCharacters.size() * getDamageOutput(attack, mData.getCharacter()->getCurDamage());
		if (damageOutput > maxDamageOutput && ((int)vpTilesToAttackWithCharacters.size() != 0))
		{
			maxDamageOutput = damageOutput;
			vpBestTilesToAttack = vpTilesToAttackWithCharacters;
			pBestAttack = &attack;
			attackDir = curBestDirection;
		}
		vpTilesToAttackWithCharacters.clear();
	}


	if (vpBestTilesToAttack.size() == 0)
	{
		return false;
	}

	mData.mpCurAttack = pBestAttack;
	mData.mvpTilesToAttack = vpBestTilesToAttack;
	mData.mCurAttackDirection = attackDir;
	pBestAttack = nullptr;
	vpBestTilesToAttack.clear();
	return true;
}


bool MiniGameEnemyTakeAction::shouldDefend()
{
	MiniGameStage* pStage = mWorldData.getStage();
	const Grid& grid = pStage->mGrid;
	const CombatManager& combatManager = pStage->mCombatManager;
	Tile* pCurTile = mData.getCharacter()->mCombatMovementManager.getCurTile();

	for (CombatCharacter* pCharacter : combatManager.getCurAlivePlayers())
	{
		if (pCharacter->getStuns() > 0)
		{
			// potential attacker can't attack
			continue;
		}
		for (const Action& attack : pCharacter->mCombatMovementManager.getActions())
		{
			if (attack.mCurCooldown != 0 || !characterTypeFit(attack.mActionTargetType, attack.mActionTargetAlive, ECombatCharacterType_ENEMY, true))
			{
				// potential attacker can't use this attack
				continue;
			}
			if (tileInAttackRange(attack, EDirection_ALL, grid, pCurTile, pCharacter->mCombatMovementManager.getCurTile()) && attack.mDamagePercent > 0)
			{
				// enemy is in this player's attack range
				return true;
			}
		}
	}
	return false;
}

// can only heal if heal amount is greater than zero
bool MiniGameEnemyTakeAction::shouldHeal() { return mData.getCharacter()->getHealAmount() > 0 && mData.getCharacter()->returnIsLowHealth(); }


void MiniGameEnemyTakeAction::planAggressiveAction()
{
	if (shouldHeal())
	{
		mData.mActionPlan = EMiniGameStateAction_HEAL;
	}
	else if (shouldAttack())
	{
		mData.mActionPlan = EMiniGameStateAction_ATTACK;
	}
	else if (shouldDefend())
	{
		mData.mActionPlan = EMiniGameStateAction_DEFEND;
	}
	else
	{
		mData.mActionPlan = EMiniGameStateAction_PASS;
	}
}

void MiniGameEnemyTakeAction::planDefensiveAction()
{
	if (shouldHeal())
	{
		mData.mActionPlan = EMiniGameStateAction_HEAL;
	}
	else if (shouldDefend())
	{
		mData.mActionPlan = EMiniGameStateAction_DEFEND;
	}
	else if (shouldAttack())
	{
		mData.mActionPlan = EMiniGameStateAction_ATTACK;
	}
	else
	{
		mData.mActionPlan = EMiniGameStateAction_PASS;
	}
}

void MiniGameEnemyTakeAction::planSupportiveAction()
{
	if (shouldSupport())
	{
		mData.mActionPlan = EMiniGameStateAction_ATTACK;
	}
	else if (shouldHeal())
	{
		mData.mActionPlan = EMiniGameStateAction_HEAL;
	}
	else if (shouldDefend())
	{
		mData.mActionPlan = EMiniGameStateAction_DEFEND;
	}
	else if (shouldAttack())
	{
		mData.mActionPlan = EMiniGameStateAction_ATTACK;
	}
	else
	{
		mData.mActionPlan = EMiniGameStateAction_PASS;
	}
}

void MiniGameEnemyTakeAction::performAction()
{
	switch (mData.mActionPlan)
	{
	case EMiniGameStateAction_ATTACK:	performAttack();													break;
	case EMiniGameStateAction_DEFEND:	mData.getCharacter()->defend();										break;
	case EMiniGameStateAction_HEAL:		mData.getCharacter()->heal(mData.getCharacter()->getHealAmount());	break;
	case EMiniGameStateAction_PASS:		/*pass*/															break;
	default:
		SDL_assert(false);
	}
}

void MiniGameEnemyTakeAction::performAttack() { mWorldData.getStage()->mCombatManager.attackMultipleTiles(*mData.getCharacter(), mData.mvpTilesToAttack, *mData.mpCurAttack); }

void MiniGameEnemyTakeAction::postTick()
{
	mData.mpTileLastMovedTo = nullptr;
	mData.getCharacter()->mCombatMovementManager.cycleActionBehavior();
	setUpForBufferState(mWorldData.getStage()->mCombatManager, mData);
}



MiniGameCharacterStunned::MiniGameCharacterStunned(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, levelManager) { ; }

void MiniGameCharacterStunned::tick()
{
	if (mData.mTicks < mData.mTicksBeforeAction)
	{
		mData.mTicks += 1;
	}
	else
	{
		postTick();
	}
}

void MiniGameCharacterStunned::postTick() { setUpForBufferState(mWorldData.getStage()->mCombatManager, mData); }




MiniGameBuffer:: MiniGameBuffer(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, levelManager){;}

void MiniGameBuffer::tick()
{
	if (!mData.mTickYet)
	{
		mData.mTickYet = true;
	}
	else if (mData.mTicks < (mData.mTicksBeforeAction * 2))
	{
		mData.mTicks++;
	}
	else
	{
		postTick();
	}
}

void MiniGameBuffer::postTick()
{
	mData.mTicks = 0;
	mData.mTickYet = false;

	mData.mActionPlan = EMiniGameStateAction_INVALID;

	mData.mpCurAttack = nullptr;
	mData.mvpTilesToAttack.clear();
	mData.mpTargetCharacter = nullptr;
	mData.mCurAttackDirection = EDirection_NONE;

	// check if game is over
	const MiniGameLevel& level = *mWorldData.getLevel();
	MiniGameStage& stage = *mWorldData.getStage();
	const GameOverStats& stats = stage.mCombatManager.getGameOverStats();
	
	if (stats.mGameOver)
	{
		mData.mNextMiniGameState = EMiniGameState_EXIT;
		if (!stats.mWonGame)
		{
			mData.mNeedToReset = true;
		}
		else
		{
			mLevelManager.mpNextLevelData = mWorldData.getNextLevelData(); // get next level
		}
		stage.mCombatManager.resetStats();
	}
	else 
	{
		mData.mNextMiniGameState = mData.mPostBufferGameState;
	}
	// continue game / set up for next time
	mData.mPostBufferGameState = EMiniGameState_INVALID;
}

MiniGameExit::MiniGameExit(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, levelManager) { ; }