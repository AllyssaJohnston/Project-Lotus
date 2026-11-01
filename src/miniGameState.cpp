#include "miniGameState.h"
#include "settingsManager.h"

MiniGameState::MiniGameState(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager)
		: mKeyboardData(keyboardData), mData(data), mWorldData(worldData), mMouseObjects(mouseObjects), mLevelManager(levelManager){}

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
		highlightTile(mMouseObjects.mpMouseTile);
		if (mKeyboardData.mKeyState[int(EKeyboardInput_MOUSE_LEFT)])
		{
			selectTile(mMouseObjects.mpMouseTile);
		}
	}
};

void MiniGameState::highlightTile(Tile* pTile)
{
	if (pTile != nullptr)
	{
		pTile->setMode(ECombatTileMode_HIGHLIGHTED);
	}
	pTile = nullptr;
}

void MiniGameState::setUpForBufferState()
{
	CombatManager& combatManager = mWorldData.getStage()->mCombatManager;
	int oldIndex = mData.getCharacterIndex();
	int index = -1;
	CombatCharacter* pNextCharacter = combatManager.returnNextAliveCharacter(*mData.getCharacter(), index);
	if (index < oldIndex)
	{
		// wrapped back around to the start, ended a round
		for (CombatCharacter* pCharacter : combatManager.getCurAliveCharacters())
		{
			postTickCharacter(*pCharacter);
		}
		combatManager.endRound();
	}
	combatManager.postTick();
	if (!pNextCharacter->isAlive())
	{
		pNextCharacter = combatManager.returnNextAliveCharacter(*mData.getCharacter(), index);
	}
	mData.setCharacter(pNextCharacter, index);	

	mData.mPostBufferGameState = pNextCharacter == nullptr ? EMiniGameState_INVALID : getPostBufferState(*pNextCharacter);
	mData.mNextMiniGameState = EMiniGameState_BUFFER;
	mData.mvpTilesToAttack.clear();
	mData.mTicks = 0;

	pNextCharacter = nullptr;
}

void MiniGameState::postTickCharacter(CombatCharacter& character)
{
	if (!character.isAlive())
	{
		return;
	}

	int rage = 0;
	if (character.wasAttacked())
	{
		rage = 3;
	}
	else
	{
		bool shouldDerage = false;
		switch (character.mCombatMovementManager.getLastActionBehavior())
		{
		case EActionBehavior_AGGRESSIVE_MELEE:
			shouldDerage = shouldDerageAggressiveCharacter(character) || shouldDerageMeleeCharacter(character);
			break;
		case EActionBehavior_AGGRESSIVE_RANGED:
			shouldDerage = shouldDerageAggressiveCharacter(character) || shouldDerageRangedCharacter(character);
			break;
		case EActionBehavior_DEFENSIVE_MELEE:
			shouldDerage = shouldDerageDefensiveCharacter(character) || shouldDerageMeleeCharacter(character);
			break;
		case EActionBehavior_DEFENSIVE_RANGED:
			shouldDerage = shouldDerageDefensiveCharacter(character) || shouldDerageRangedCharacter(character);
			break;
		case EActionBehavior_PACT_TACTICS:
			shouldDerage = shouldDeragePackTacticsCharacter(character);
			break;
		case EActionBehavior_SUPPORTIVE:
			shouldDerage = shouldDerageSupportiveCharacter(character);
			break;
		case EActionBehavior_INVALID:
			break;
		default:
			SDL_assert(false);
			break;
		}
		if (shouldDerage)
		{
			rage = -1;
		}
	}
	character.postTickRound(rage);
}

bool MiniGameState::shouldDerageAggressiveCharacter(const CombatCharacter& character)
{
	// if no player attacked
	for (CombatCharacter* pPlayer : mWorldData.getStage()->mCombatManager.getCurAlivePlayers())
	{
		if (pPlayer->didAttack())
		{
			return false;
		}
	}
	return true;
}

bool MiniGameState::shouldDerageDefensiveCharacter(const CombatCharacter& character)
{
	// if close to another enemy
	for (CombatCharacter* pEnemy : mWorldData.getStage()->mCombatManager.getCurAliveEnemies())
	{
		if (pEnemy == &character)
		{
			continue;
		}
		if (getDistanceBetweenTiles(*character.mCombatMovementManager.getCurTile(), *pEnemy->mCombatMovementManager.getCurTile()) <= 3.0f)
		{
			return true;
		}
	}
	return false;
}

bool MiniGameState::shouldDerageMeleeCharacter(const CombatCharacter& character)
{
	// if no players in vision range
	for (const CombatCharacter* pCurCharacterToTest : mWorldData.getStage()->mCombatManager.getCurAlivePlayers())
	{
		const Tile& characterTile = *pCurCharacterToTest->mCombatMovementManager.getCurTile();
		if (mWorldData.getStage()->mGrid.withinPattern(*character.mCombatMovementManager.getCurTile(), characterTile, character.mCombatMovementManager.mVisionPattern, EDirection_ALL))
		{
			return false;
		}
	}
	return true;
}

bool MiniGameState::shouldDerageRangedCharacter(const CombatCharacter& character)
{
	// check all movement tiles
	// if each movement brings you closer to a player
	for (const CombatCharacter* pCurCharacter : mWorldData.getStage()->mCombatManager.getCurAlivePlayers())
	{
		if (pCurCharacter == &character)
		{
			continue;
		}
		const float curDistanceFromPlayer = getDistanceBetweenTiles(*character.mCombatMovementManager.getCurTile(), *pCurCharacter->mCombatMovementManager.getCurTile());
		for (const Tile* pCurTile : mWorldData.getStage()->mGrid.getPatternTiles(*character.mCombatMovementManager.getCurTile(), character.mCombatMovementManager.mMovePattern, EDirection_ALL))
		{
			const float curMoveDistanceFromPlayer = getDistanceBetweenTiles(*pCurTile, *pCurCharacter->mCombatMovementManager.getCurTile());
			if (curMoveDistanceFromPlayer > curDistanceFromPlayer)
			{
				return false;
			}
		}
	}
	return true;
}

bool MiniGameState::shouldDeragePackTacticsCharacter(const CombatCharacter& character)
{
	for (const CombatCharacter* pCurPlayer : mWorldData.getStage()->mCombatManager.getCurAlivePlayers())
	{
		const Tile& characterTile = *pCurPlayer->mCombatMovementManager.getCurTile();
		if (mWorldData.getStage()->mGrid.withinPattern(*character.mCombatMovementManager.getCurTile(), characterTile, character.mCombatMovementManager.mVisionPattern, EDirection_ALL))
		{
			for (const CombatCharacter* pOtherPlayer : mWorldData.getStage()->mCombatManager.getCurAlivePlayers())
			{
				const Tile& otherCharacterTile = *pOtherPlayer->mCombatMovementManager.getCurTile();
				if (mWorldData.getStage()->mGrid.withinPattern(*character.mCombatMovementManager.getCurTile(), otherCharacterTile, character.mCombatMovementManager.mVisionPattern, EDirection_ALL))
				{
					if (getDistanceBetweenTiles(characterTile, otherCharacterTile) > 4.0f)
					{
						return false;
					}
				}
			}
		}
	}
	return true;
}

bool MiniGameState::shouldDerageSupportiveCharacter(const CombatCharacter& character)
{
	for (const CombatCharacter* pCurPlayer : mWorldData.getStage()->mCombatManager.getCurAlivePlayers())
	{
		const Tile& characterTile = *pCurPlayer->mCombatMovementManager.getCurTile();
		if (mWorldData.getStage()->mGrid.withinPattern(*character.mCombatMovementManager.getCurTile(), characterTile, character.mCombatMovementManager.mVisionPattern, EDirection_ALL))
		{
			for (const CombatCharacter* pOtherPlayer : mWorldData.getStage()->mCombatManager.getCurAlivePlayers())
			{
				const Tile& otherCharacterTile = *pOtherPlayer->mCombatMovementManager.getCurTile();
				if (mWorldData.getStage()->mGrid.withinPattern(*character.mCombatMovementManager.getCurTile(), otherCharacterTile, character.mCombatMovementManager.mVisionPattern, EDirection_ALL))
				{
					if (getDistanceBetweenTiles(characterTile, otherCharacterTile) > 2.0f)
					{
						return false;
					}
				}
			}
		}
	}
	return true;
}



MiniGamePlayerWaitForMoveInput::MiniGamePlayerWaitForMoveInput(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, mouseObjects, levelManager){;}

void MiniGamePlayerWaitForMoveInput::selectTile(Tile* pTile)
{
	if (pTile != nullptr && isPlayableTile(*pTile))
	{
		pTile->setMode(ECombatTileMode_SELECTED);
		moveToTile(*pTile);
	}
	pTile = nullptr;
}

void MiniGamePlayerWaitForMoveInput::moveToTile(Tile& givenTile)
{
	const Grid& grid = mWorldData.getStage()->mGrid;
	const CombatMovementManager& movementManager = mData.getCharacter()->mCombatMovementManager;
	if (grid.withinPattern(*movementManager.getCurTile(), givenTile, movementManager.mMovePattern, EDirection_ALL) && !mWorldData.getStage()->mCombatManager.isCharacterOnTile(givenTile) && isPlayableTile(givenTile))
	{
		postTick(givenTile);
	}
}

void MiniGamePlayerWaitForMoveInput::postTick(Tile& tileToMoveTo)
{
	mData.mNextMiniGameState = EMiniGameState_PLAYER_MOVE_CHARACTER;
	mData.mpTileToMoveTo = &tileToMoveTo;
}


MiniGamePlayerMoveCharacter::MiniGamePlayerMoveCharacter(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, mouseObjects, levelManager){;}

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



MiniGamePlayerWaitForActionInput::MiniGamePlayerWaitForActionInput(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, mouseObjects, levelManager){;}

void MiniGamePlayerWaitForActionInput::postTick(const EMiniGameState nextStateEnum)
{
	if (nextStateEnum == EMiniGameState_BUFFER)
	{
		setUpForBufferState();
	}
	mData.mNextMiniGameState = nextStateEnum;
}



MiniGamePlayerWaitForAttackOptionInput::MiniGamePlayerWaitForAttackOptionInput(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, mouseObjects, levelManager){;}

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
		if (attack.mPattern.mPatternType == ECombatActionGridPattern_WHOLE_GRID)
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



MiniGamePlayerWaitForAttackDirectionInput::MiniGamePlayerWaitForAttackDirectionInput(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, mouseObjects, levelManager){;}

void MiniGamePlayerWaitForAttackDirectionInput::postTick(const EDirection curAttackDirection)
{
	mData.mCurAttackDirection = curAttackDirection;
	mData.mNextMiniGameState = EMiniGameState_PLAYER_COMPLETE_ACTION_ATTACK;
}


MiniGamePlayerWaitForAttackTileInput::MiniGamePlayerWaitForAttackTileInput(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, mouseObjects, levelManager) { ; }

void MiniGamePlayerWaitForAttackTileInput::selectTile(Tile* pTile)
{
	Grid& grid = mWorldData.getStage()->mGrid;
	CombatMovementManager& movementManager = mData.getCharacter()->mCombatMovementManager;
	if (pTile != nullptr && grid.withinPattern(*movementManager.getCurTile(), *pTile, mData.mpCurAttack->mPattern, mData.mCurAttackDirection))
	{
		pTile->setMode(ECombatTileMode_SELECTED);
		mData.mvpTilesToAttack = { pTile };
		postTick();	
	}
	pTile = nullptr;
}

void MiniGamePlayerWaitForAttackTileInput::postTick() { mData.mNextMiniGameState = EMiniGameState_PLAYER_COMPLETE_ACTION_ATTACK; }


MiniGamePlayerWaitForAttackCharacterInput::MiniGamePlayerWaitForAttackCharacterInput(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, mouseObjects, levelManager) { ; }

void MiniGamePlayerWaitForAttackCharacterInput::postTick(CombatCharacter* pTarget)
{
	if (pTarget->mType == mData.mTargetCharacterType)
	{
		mData.mpTargetCharacter = pTarget;
		mData.mNextMiniGameState = EMiniGameState_PLAYER_COMPLETE_ACTION_ATTACK;
	}
}


MiniGamePlayerCompleteActionAttack::MiniGamePlayerCompleteActionAttack(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, mouseObjects, levelManager){;}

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
		CombatMovementManager& movementManager = mData.getCharacter()->mCombatMovementManager;
		std::vector <Tile* > vpTilesToAttack;
		if (mData.mvpTilesToAttack.size() > 0)
		{
			vpTilesToAttack = mData.mvpTilesToAttack;
		}
		else
		{
			vpTilesToAttack = grid.getPatternTiles(*movementManager.getCurTile(), mData.mpCurAttack->mPattern, mData.mCurAttackDirection);
		}
		combatManager.attackMultipleTiles(*mData.getCharacter(), vpTilesToAttack, *mData.mpCurAttack);
	}
	postTick();
}

void MiniGamePlayerCompleteActionAttack::postTick()
{
	setUpForBufferState();
	mData.mActionPlan = EMiniGameStateAction_ATTACK;
}


MiniGamePlayerCompleteActionDefend::MiniGamePlayerCompleteActionDefend(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, mouseObjects, levelManager){;}

void MiniGamePlayerCompleteActionDefend::tick()
{
	mData.getCharacter()->defend();
	postTick();
}

void MiniGamePlayerCompleteActionDefend::postTick()
{
	setUpForBufferState();
	mData.mActionPlan = EMiniGameStateAction_DEFEND;
}


MiniGamePlayerCompleteActionHeal::MiniGamePlayerCompleteActionHeal(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, mouseObjects, levelManager) { ; }

void MiniGamePlayerCompleteActionHeal::tick()
{
	// self heal
	mData.getCharacter()->heal(mData.getCharacter()->getHealAmount());
	postTick();
}

void MiniGamePlayerCompleteActionHeal::postTick()
{
	setUpForBufferState();
	mData.mActionPlan = EMiniGameStateAction_HEAL;
}




MiniGameEnemyMoveCharacter::MiniGameEnemyMoveCharacter(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, mouseObjects, levelManager){;}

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
		mData.mTicks = 0;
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
	std::vector <Tile*> vpAllPossibleMoveTiles = getPlayableMoveTiles(curEnemy, grid, combatManager);
	EActionBehavior enemyBehavior = curEnemy.mCombatMovementManager.getCurActionBehavior();

	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, (curEnemy.mName + " is acting " + getActionBehaviorString(enemyBehavior)));
	switch (enemyBehavior)
	{
	case EActionBehavior_AGGRESSIVE_MELEE:	aggressiveMeleeMove(vpAllPossibleMoveTiles);	break;
	case EActionBehavior_AGGRESSIVE_RANGED:	aggressiveRangedMove(vpAllPossibleMoveTiles);	break;
	case EActionBehavior_DEFENSIVE_MELEE:	defensiveMeleeMove(vpAllPossibleMoveTiles);		break;
	case EActionBehavior_DEFENSIVE_RANGED:	defensiveRangedMove(vpAllPossibleMoveTiles);	break;
	case EActionBehavior_SUPPORTIVE:		supportiveMove(vpAllPossibleMoveTiles);			break;
	case EActionBehavior_PACT_TACTICS:		packTacticsMove(vpAllPossibleMoveTiles);		break;
	default:	
		SDL_assert(false);
		break;
	}

	SDL_assert(mData.mpTileToMoveTo != nullptr);
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Moving to tile " + (mData.mpTileToMoveTo == nullptr ? "NULL" : mData.mpTileToMoveTo->mName)));
}

void MiniGameEnemyMoveCharacter::aggressiveMeleeMove(const std::vector <Tile*>& vpAllPossibleMoveTiles) { mData.mpTileToMoveTo = getMostAggressiveTile(vpAllPossibleMoveTiles, true); }

void MiniGameEnemyMoveCharacter::aggressiveRangedMove(const std::vector <Tile*>& vpAllPossibleMoveTiles) { mData.mpTileToMoveTo = getMostAggressiveTile(vpAllPossibleMoveTiles, false); }

void MiniGameEnemyMoveCharacter::defensiveMeleeMove(const std::vector <Tile*>& vpAllPossibleMoveTiles) { mData.mpTileToMoveTo = getMostDefensiveTile(vpAllPossibleMoveTiles, true); }

void MiniGameEnemyMoveCharacter::defensiveRangedMove(const std::vector <Tile*>& vpAllPossibleMoveTiles) { mData.mpTileToMoveTo = getMostDefensiveTile(vpAllPossibleMoveTiles, false); }

void MiniGameEnemyMoveCharacter::packTacticsMove(const std::vector <Tile*>& vpAllPossibleMoveTiles) { mData.mpTileToMoveTo = getPackTacticsTile(vpAllPossibleMoveTiles); }

void MiniGameEnemyMoveCharacter::supportiveMove(const std::vector <Tile*>& vpAllPossibleMoveTiles) { mData.mpTileToMoveTo = getMostSupportiveTile(vpAllPossibleMoveTiles); }


Tile* MiniGameEnemyMoveCharacter::getMostAggressiveTile(const std::vector <Tile*>& vpAllPossibleMoveTiles, const bool melee)
{
	// priortize num characters that can attack
	Tile* pBestTileToMoveTo = getMostDamageTile(vpAllPossibleMoveTiles, ECombatActionCategoryType_ATTACK, melee);
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, "Most damaging tile: " + pBestTileToMoveTo->mName);
	return pBestTileToMoveTo;
}

Tile* MiniGameEnemyMoveCharacter::getMostDefensiveTile(const std::vector <Tile*>& vpAllPossibleMoveTiles, const bool melee)
{
	// find tile can't get attack from
	float minDistanceAway = melee ? FLT_MAX : 0;
	std::vector<Tile*> pBestTilesToMoveTo;

	for (Tile* pTile : vpAllPossibleMoveTiles)
	{
		if (onSafeTile(mWorldData.getStage()->mCombatManager.getCurAlivePlayers(), *mData.getCharacter(), *pTile, mWorldData.getStage()->mGrid))
		{
			LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Safe tile: " + pTile->mName));
			pBestTilesToMoveTo.push_back(pTile);
		}	
	}

	Tile* pBestTileToMoveTo = nullptr;
	if ((int)pBestTilesToMoveTo.size() == 0)
	{
		// no safe tiles
		pBestTileToMoveTo = getBestMoveTowardsCharacterType(vpAllPossibleMoveTiles, ECombatCharacterType_PLAYER, melee);
		if (pBestTileToMoveTo == nullptr)
		{
			return getBestExploreTile(vpAllPossibleMoveTiles);
		}
		LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("No defensive tile, moving " + std::string(melee ? "closer" : "further") + " to players via " + pBestTileToMoveTo->mName));
	}
	else
	{
		// safe tile
		pBestTileToMoveTo = getBestMoveTowardsCharacterType(pBestTilesToMoveTo, ECombatCharacterType_PLAYER, melee);
		if (pBestTileToMoveTo == nullptr)
		{
			return getBestExploreTile(vpAllPossibleMoveTiles);
		}
		LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Most defensive tile: " + pBestTileToMoveTo->mName));
	}
	return pBestTileToMoveTo;
}

Tile* MiniGameEnemyMoveCharacter::getPackTacticsTile(const std::vector <Tile*>& vpAllPossibleMoveTiles)
{
	// attempt to encircle the players
	// best best player to encircle
	const CombatManager& combatManager = mWorldData.getStage()->mCombatManager;
	const CombatCharacter& curEnemy = *mData.getCharacter();
	float outDist = 0;
	const CombatCharacter* pPlayerTarget = getClosestCharacterType(combatManager, *curEnemy.mCombatMovementManager.getCurTile(), ECombatCharacterType_PLAYER, outDist);
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Targeting " + (pPlayerTarget == nullptr ? " NULL " : pPlayerTarget->mName) + " who is " + floatToString(outDist) + " away"));
	SDL_assert(pPlayerTarget != nullptr);
	if (pPlayerTarget == nullptr) { return getBestMoveTowardsCharacterType(vpAllPossibleMoveTiles, ECombatCharacterType_PLAYER, true); }

	// get tiles circling the player
	const std::vector<Tile*> vpCircleTiles = returnEncirclingTiles(*pPlayerTarget, vpAllPossibleMoveTiles);
	if ((int)vpCircleTiles.size() == 0)
	{
		LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, "No encircling tiles");
		Tile* pCharacterTypeTile = getBestMoveTowardsCharacterType(vpAllPossibleMoveTiles, ECombatCharacterType_PLAYER, true);
		if (pCharacterTypeTile == nullptr)
		{
			return getBestExploreTile(vpAllPossibleMoveTiles);
		}
		return pCharacterTypeTile;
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
		return getBestMoveTowardsCharacterType(vpCircleTiles,  ECombatCharacterType_ENEMY, false);
	}

	// found a good encircling tile
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Most Pact tactics tile: " + (pBestTile == nullptr ? " null " : pBestTile->mName)));
	return pBestTile;
}

Tile* MiniGameEnemyMoveCharacter::getMostSupportiveTile(const std::vector <Tile*>& vpAllPossibleMoveTiles)
{
	// priortize num characters that can effect
	const bool melee = false;
	Tile* pBestTileToMoveTo = getMostDamageTile(vpAllPossibleMoveTiles, ECombatActionCategoryType_SUPPORT, melee);
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, "Most supportive tile: " + pBestTileToMoveTo->mName);
	return pBestTileToMoveTo;
}

Tile* MiniGameEnemyMoveCharacter::getMostDamageTile(const std::vector <Tile*>& vpAllPossibleMoveTiles, const ECombatActionCategoryType actionType, const bool melee)
{
	const CombatManager& combatManager = mWorldData.getStage()->mCombatManager;
	const Grid& grid = mWorldData.getStage()->mGrid;
	CombatCharacter& curEnemy = *mData.getCharacter();
	int maxNumberOfCharactersCanAttack = 0;
	std::vector<Tile*> pBestMoveTiles;
	// find move tiles with an action that targets the most targets
	// if no move tiles can reach targets, then pBestMoveTiles is all tiles that target 0 players
	for (const Action* pAction : (actionType == ECombatActionCategoryType_ATTACK ? curEnemy.mCombatMovementManager.getAttacks() : curEnemy.mCombatMovementManager.getSupports()))
	{
		for (Tile* pMoveTile : vpAllPossibleMoveTiles)
		{
			// all action tiles with correct character type within vision range
			const int curNumCharactersCanAttack = (int)returnTilesFromActionWithCharactersOnThem(combatManager, grid, *pMoveTile, *curEnemy.mCombatMovementManager.getCurTile(), *pAction, EDirection_ALL, curEnemy.mCombatMovementManager.mVisionPattern).size();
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
	mData.mNumReachableCharacters = maxNumberOfCharactersCanAttack;
	// move closer/ further to players
	Tile* pCharacterTypeTile = getBestMoveTowardsCharacterType(pBestMoveTiles, ECombatCharacterType_PLAYER, melee);
	if (pCharacterTypeTile == nullptr)
	{
		return getBestExploreTile(vpAllPossibleMoveTiles);
	}
	return pCharacterTypeTile;
}



// if moveCloser, attempt to move closer to the given character type by
// moving closest to the closest character of the given character type within vision range
// if !moveCloser, attempt to further away from the given character type by
// moving further away from closest character of the given character type
// if no move is possible, return the enemy's current tile
// if no character is visible, pick the first movement tile
Tile* MiniGameEnemyMoveCharacter::getBestMoveTowardsCharacterType(const std::vector <Tile*>& vpValidMoveTiles, const ECombatCharacterType targetCharacterType, const bool moveCloser)
{
	const Grid& grid = mWorldData.getStage()->mGrid;
	const CombatManager& combatManager = mWorldData.getStage()->mCombatManager;
	const CombatCharacter& curEnemy = *mData.getCharacter();
	const CombatMovementManager& movementManager = curEnemy.mCombatMovementManager;
	if (vpValidMoveTiles.size() == 0)
	{
		LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("No movement tiles, staying at " + movementManager.getCurTile()->mName));
		return movementManager.getCurTile();
	}
	
	float minDistanceFromCharacterType = FLT_MAX;
	Tile* pCurTileToMoveTo = nullptr;
	for (CombatCharacter* pCurCharacter : targetCharacterType == ECombatCharacterType_PLAYER ? combatManager.getCurAlivePlayers() : combatManager.getCurAliveEnemies())
	{
		if (pCurCharacter == &curEnemy) 
		{
			continue;
		}
		if (!grid.withinPattern(*movementManager.getCurTile(), *pCurCharacter->mCombatMovementManager.getCurTile(), movementManager.mVisionPattern, EDirection_ALL))
		{
			LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Character " + pCurCharacter->mName + " is not in vision range"));
			// TODO go in random-ish directions until you find something
			continue;
		}
		const float curDistanceFromCharacterType = getDistanceBetweenTiles(*movementManager.getCurTile(), *pCurCharacter->mCombatMovementManager.getCurTile());
		if (curDistanceFromCharacterType <= minDistanceFromCharacterType)
		{
			mData.mpTargetCharacter = pCurCharacter;
			LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Found target " + pCurCharacter->mName + " that is " + floatToString(curDistanceFromCharacterType) + " away"));
			minDistanceFromCharacterType = curDistanceFromCharacterType;
			float bestDistanceFromCharacterType = moveCloser ? FLT_MAX : 0;
			for (Tile* pCurTile : vpValidMoveTiles)
			{
				const float curDistanceFromCharacterType = getDistanceBetweenTiles(*pCurTile, *pCurCharacter->mCombatMovementManager.getCurTile());
				if ((moveCloser && curDistanceFromCharacterType < bestDistanceFromCharacterType) || (!moveCloser && curDistanceFromCharacterType > bestDistanceFromCharacterType))
				{
					LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Found tile " + pCurTile->mName + " that is " + floatToString(curDistanceFromCharacterType) + " away from targets"));
					bestDistanceFromCharacterType = curDistanceFromCharacterType;
					pCurTileToMoveTo = pCurTile;
				}
			}
		}
	}
	if (pCurTileToMoveTo == nullptr)
	{
		LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("No tile " + std::string(moveCloser ? "closer" : "further") + " from given character type " + vpValidMoveTiles[0]->mName));
	}
	return pCurTileToMoveTo;
}

Tile* MiniGameEnemyMoveCharacter::getBestExploreTile(const std::vector <Tile*>& vpAllPossibleMoveTiles)
{
	Grid& grid = mWorldData.getStage()->mGrid;
	CombatCharacter& curCharacter = *mData.getCharacter();
	std::vector<Tile*> vpVisionTiles = grid.getPatternTiles(*curCharacter.mCombatMovementManager.getCurTile(), curCharacter.mCombatMovementManager.mVisionPattern, EDirection_ALL);
	
	// set the exploration direction
	std::vector<bool> vWallsSeen = wallsSeen(grid, vpVisionTiles);
	EDirection curExplorationDirection = getNextExplorationDirection(curCharacter.mCombatMovementManager.getLastExplorationDirection(), curCharacter.mCombatMovementManager.getCurExplorationDirection(), vWallsSeen, curCharacter.mCombatMovementManager.getCurExplorationBehavior());
	curCharacter.mCombatMovementManager.setCurExplorationDirection(curExplorationDirection);
	Tile* pBestExploreTile = goInDirection(curExplorationDirection, vpAllPossibleMoveTiles, *curCharacter.mCombatMovementManager.getCurTile());
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Exploring " + directionToString(curExplorationDirection) + " to " + pBestExploreTile->mName));
	return pBestExploreTile;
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
			float actionRange = action.mPattern.mPatternType == ECombatActionGridPattern_WHOLE_GRID ? FLT_MAX : (float)action.mPattern.mPatternSize + (float)action.mPattern.mPatternOut;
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
		if (encirclingTile(vpPackMembers, mIdealRangeFromPack, *pTile))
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



MiniGameEnemyTakeAction:: MiniGameEnemyTakeAction(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, mouseObjects, levelManager){;}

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
	CombatMovementManager& movementManager = mData.getCharacter()->mCombatMovementManager;
	Action* pBestAttack					= nullptr;
	std::vector<Tile*> vpBestTilesToAttack;
	float maxDamageOutput	= -1.0f;
	EDirection attackDir	= EDirection_NONE;

	// figure out if enemy can attack any characters
	// choose the attack with the highest damage output
	for (Action* pAttack : movementManager.getAttacks())
	{
		if (!pAttack->canUse())
		{
			continue;
		}
		EDirection curBestDirection = EDirection_INVALID;
		std::vector <Tile*> vpTilesToAttackWithCharacters = getActionTiles(combatManager, grid, *movementManager.getCurTile(), *pAttack, curBestDirection, movementManager.mVisionPattern);

		const float damageOutput = (int)vpTilesToAttackWithCharacters.size() * getDamageOutput(*pAttack, mData.getCharacter()->getCurDamage());
		if (damageOutput > maxDamageOutput && ((int)vpTilesToAttackWithCharacters.size() != 0) && !(pAttack->mCategory == ECombatActionCategoryType_ATTACK && ((int)damageOutput) == 0))
		{
			maxDamageOutput		= damageOutput;
			vpBestTilesToAttack = vpTilesToAttackWithCharacters;
			pBestAttack			= pAttack;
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
	CombatMovementManager& movementManager = mData.getCharacter()->mCombatMovementManager;
	Action* pBestAttack = nullptr;
	std::vector<Tile*> vpBestTilesToAttack;
	EDirection attackDir = EDirection_NONE;
	// figure out if enemy can support any characters
	// choose the support with the highest number of characters to support
	for (Action* pSupport : mData.getCharacter()->mCombatMovementManager.getSupports())
	{
		if (!pSupport->canUse())
		{
			continue;
		}
		EDirection curBestDirection = EDirection_INVALID;
		std::vector <Tile*> vpTilesToAttackWithCharacters = getActionTiles(combatManager, grid, *movementManager.getCurTile(), *pSupport, curBestDirection, movementManager.mVisionPattern);

		if ((vpTilesToAttackWithCharacters.size() > vpBestTilesToAttack.size()))
		{
			vpBestTilesToAttack = vpTilesToAttackWithCharacters;
			pBestAttack = pSupport;
			attackDir = curBestDirection;
		}
	}


	if ((int)vpBestTilesToAttack.size() == 0)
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
	return !(onSafeTile(combatManager.getCurAlivePlayers(), *mData.getCharacter(), *mData.getCharacter()->mCombatMovementManager.getCurTile(), grid));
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
	setUpForBufferState();
}



MiniGameCharacterStunned::MiniGameCharacterStunned(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, mouseObjects, levelManager) { ; }

void MiniGameCharacterStunned::tick()
{
	if (mData.mTicks < mData.mTicksBeforeAction)
	{
		mData.mTicks++;
	}
	else
	{
		postTick();
	}
}

void MiniGameCharacterStunned::postTick() { setUpForBufferState(); }




MiniGameBuffer:: MiniGameBuffer(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, mouseObjects, levelManager){;}

void MiniGameBuffer::tick()
{
	if (mData.mTicks < (mData.mTicksBeforeAction * 2))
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

	mData.mActionPlan = EMiniGameStateAction_INVALID;

	mData.mpCurAttack = nullptr;
	mData.mvpTilesToAttack.clear();
	mData.mpTargetCharacter = nullptr;
	mData.mCurAttackDirection = EDirection_NONE;
	mData.mNumReachableCharacters = false;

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

MiniGameExit::MiniGameExit(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, mouseObjects, levelManager) { ; }