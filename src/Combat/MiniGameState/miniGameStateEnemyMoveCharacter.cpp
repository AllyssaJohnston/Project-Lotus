#include "miniGameStateEnemyMoveCharacter.h"

MiniGameEnemyMoveCharacter::MiniGameEnemyMoveCharacter(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, mouseObjects, levelManager) { ; }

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
	const Grid& grid = mWorldData.getStage()->mGrid;
	const CombatManager& combatManager = mWorldData.getStage()->mCombatManager;
	const CombatCharacter& curEnemy = *mData.getCharacter();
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
		return getBestMoveTowardsCharacterType(vpCircleTiles, ECombatCharacterType_ENEMY, false);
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
	// get the chunks that haven't been seen longest
	std::vector<int> unknownChunks = curCharacter.mCombatCharacterChunkMemory.getLastChunksSeen();
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Found " + std::to_string(unknownChunks.size()) + " chunks that were explored the latest ago."));
	if ((int)unknownChunks.size() == 0)
	{
		// TODO move within chunk
		return vpAllPossibleMoveTiles[0];
	}
	Tile* pBestExploreTile = nullptr;
	int closestChunk = -1;
	int furthestChunk = -1;
	float closestDistance = FLT_MAX;
	float furthestDistance = 0;
	for (int chunkIndex : unknownChunks)
	{
		Tile* pCenterTile = grid.getCenterChunkTile(chunkIndex);
		float distanceToChunk = getDistanceBetweenTiles(*curCharacter.mCombatMovementManager.getCurTile(), *pCenterTile);
		if (distanceToChunk > furthestDistance)
		{
			furthestChunk = chunkIndex;
			furthestDistance = distanceToChunk;
		}
		if (distanceToChunk < closestDistance)
		{
			closestChunk = chunkIndex;
			closestDistance = distanceToChunk;
		}
	}

	int bestChunk = -1;
	switch (curCharacter.mCombatMovementManager.getCurActionBehavior())
	{
		// TODO
		// agressive goes towards furthest
		// defensive goes towards closest
		// ranged prefers walls/impassible
		// pack tactics go towards closest and other enemies
		// supportive goes towards closest, other enemies, and walls
	case EActionBehavior_AGGRESSIVE_MELEE:
	case EActionBehavior_AGGRESSIVE_RANGED:
		bestChunk = furthestChunk;
		break;

	case EActionBehavior_DEFENSIVE_MELEE:
	case EActionBehavior_DEFENSIVE_RANGED:
	case EActionBehavior_PACT_TACTICS:
	case EActionBehavior_SUPPORTIVE:
		bestChunk = closestChunk;
		break;
	}
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Exploring chunk " + std::to_string(bestChunk) + "."));

	Tile* pBestCenterTile = grid.getCenterChunkTile(bestChunk);
	float closestToChunk = FLT_MAX;
	for (Tile* pTile : vpAllPossibleMoveTiles)
	{
		float distanceToChunk = getDistanceBetweenTiles(*pTile, *pBestCenterTile);
		if (distanceToChunk < closestToChunk)
		{
			closestToChunk = distanceToChunk;
			pBestExploreTile = pTile;
		}
	}

	if (pBestExploreTile == nullptr)
	{
		SDL_assert(false);
		return curCharacter.mCombatMovementManager.getCurTile();
	}

	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Best explore tile " + pBestExploreTile->mName + "."));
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


