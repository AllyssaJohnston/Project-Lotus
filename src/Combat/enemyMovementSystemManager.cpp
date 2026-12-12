#include "enemyMovementSystemManager.h"

EnemyMovementSystemManagerResults::~EnemyMovementSystemManagerResults()
{
	mpTargetCharacter = nullptr;
}


EnemyMovementSystemManager::EnemyMovementSystemManager(const MiniGameWorldData& worldData) : mWorldData(worldData){}

Tile* EnemyMovementSystemManager::getTileToMoveTo(const CombatCharacter& curEnemy, EnemyMovementSystemManagerResults& results)
{
	// if there are no players in sight, enemy needs to explore the map
	const Grid& grid = mWorldData.getStage()->mGrid;
	const CombatManager& combatManager = mWorldData.getStage()->mCombatManager;
	std::vector <Tile*> vpAllPossibleMoveTiles = getPlayableMoveTiles(curEnemy, grid, combatManager);
	results.mpTargetCharacter = nullptr;

	Tile* pMoveTile = curEnemy.mCombatMovementManager.getCurTile();
	if ((int)vpAllPossibleMoveTiles.size() == 0)
	{
		LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("No tiles to move to, staying at " + (pMoveTile == nullptr ? "NULL" : pMoveTile->mName)));
		return pMoveTile;
	}

	if (playersInSight(curEnemy))
	{
		pMoveTile = getBestTargetInSightTile(curEnemy, vpAllPossibleMoveTiles, results);
	}
	else
	{
		pMoveTile = getBestExploreTile(curEnemy, vpAllPossibleMoveTiles);
	}

	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Moving to tile " + (pMoveTile == nullptr ? "NULL" : pMoveTile->mName)));
	return pMoveTile;
}

bool EnemyMovementSystemManager::playersInSight(const CombatCharacter& curEnemy)
{
	const Grid& grid = mWorldData.getStage()->mGrid;
	const CombatManager& combatManager = mWorldData.getStage()->mCombatManager;
	std::vector <CombatCharacter*> vpTilesWithCharacters;
	for (const CombatCharacter* pCurPlayer : combatManager.getCurCharactersOfType(ECombatCharacterType_PLAYER, ECombatCharacterState_ALIVE))
	{
		Tile* pPlayerTile = pCurPlayer->mCombatMovementManager.getCurTile();
		if (pPlayerTile->getAttributeModifier() != ECombatTileAttributeModifier_HIDE && grid.withinPattern(*curEnemy.mCombatMovementManager.getCurTile(), *pPlayerTile, curEnemy.mCombatMovementManager.mVisionPattern, EDirection_ALL))
		{
			return true;
		}
	}
	return false;
}


Tile* EnemyMovementSystemManager::getBestTargetInSightTile(const CombatCharacter& curEnemy, const std::vector <Tile*>& vpAllPossibleMoveTiles, EnemyMovementSystemManagerResults& results)
{
	EActionBehavior enemyBehavior = curEnemy.mCombatMovementManager.getCurActionBehavior();
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, (curEnemy.mName + " is acting " + getActionBehaviorString(enemyBehavior)));
	switch (enemyBehavior)
	{
	case EActionBehavior_AGGRESSIVE_MELEE:	return aggressiveMeleeMove(curEnemy, vpAllPossibleMoveTiles, results);
	case EActionBehavior_AGGRESSIVE_RANGED:	return aggressiveRangedMove(curEnemy, vpAllPossibleMoveTiles, results);
	case EActionBehavior_DEFENSIVE_MELEE:	return defensiveMeleeMove(curEnemy, vpAllPossibleMoveTiles, results);
	case EActionBehavior_DEFENSIVE_RANGED:	return defensiveRangedMove(curEnemy, vpAllPossibleMoveTiles, results);
	case EActionBehavior_SUPPORTIVE:		return supportiveMove(curEnemy, vpAllPossibleMoveTiles, results);
	case EActionBehavior_PACT_TACTICS:		return packTacticsMove(curEnemy, vpAllPossibleMoveTiles, results);
	case EActionBehavior_CURIOUS:			return curiousMove(curEnemy, vpAllPossibleMoveTiles, results);
	case EActionBehavior_LONER:				return lonerMove(curEnemy, vpAllPossibleMoveTiles, results);
	default:
		SDL_assert(false);
		return curEnemy.mCombatMovementManager.getCurTile();
	}
}

Tile* EnemyMovementSystemManager::aggressiveMeleeMove(const CombatCharacter& curEnemy, const std::vector <Tile*>& vpAllPossibleMoveTiles, EnemyMovementSystemManagerResults& results)
{ 
	const bool melee = true;
	Tile* pBestTileToMoveTo = getMostDamageTile(curEnemy, vpAllPossibleMoveTiles, ECombatActionCategoryType_ATTACK, melee, results);
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, "Most damaging tile: " + pBestTileToMoveTo->mName);
	return pBestTileToMoveTo;
}

Tile* EnemyMovementSystemManager::aggressiveRangedMove(const CombatCharacter& curEnemy, const std::vector <Tile*>& vpAllPossibleMoveTiles, EnemyMovementSystemManagerResults& results)
{
	const bool melee = false;
	Tile* pBestTileToMoveTo = getMostDamageTile(curEnemy, vpAllPossibleMoveTiles, ECombatActionCategoryType_ATTACK, melee, results);
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, "Most damaging tile: " + pBestTileToMoveTo->mName);
	return pBestTileToMoveTo;
}

Tile* EnemyMovementSystemManager::defensiveMeleeMove(const CombatCharacter& curEnemy, const std::vector <Tile*>& vpAllPossibleMoveTiles, EnemyMovementSystemManagerResults& results) { return getMostDefensiveTile(curEnemy, vpAllPossibleMoveTiles, true, results); }

Tile* EnemyMovementSystemManager::defensiveRangedMove(const CombatCharacter& curEnemy, const std::vector <Tile*>& vpAllPossibleMoveTiles, EnemyMovementSystemManagerResults& results) { return getMostDefensiveTile(curEnemy, vpAllPossibleMoveTiles, false, results); }

Tile* EnemyMovementSystemManager::packTacticsMove(const CombatCharacter& curEnemy, const std::vector <Tile*>& vpAllPossibleMoveTiles, EnemyMovementSystemManagerResults& results) { return getPackTacticsTile(curEnemy, vpAllPossibleMoveTiles, results); }

Tile* EnemyMovementSystemManager::supportiveMove(const CombatCharacter& curEnemy, const std::vector <Tile*>& vpAllPossibleMoveTiles, EnemyMovementSystemManagerResults& results)
{ 
	// try in the following order
	// 1. get a tile to support from that will do the most good for enemies
	// 2. move away from players
	const bool melee = false;
	Tile* pBestTileToMoveTo = getMostDamageTile(curEnemy, vpAllPossibleMoveTiles, ECombatActionCategoryType_SUPPORT, melee, results);
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, "Most damaging tile: " + pBestTileToMoveTo->mName);
	return pBestTileToMoveTo;
}

Tile* EnemyMovementSystemManager::curiousMove(const CombatCharacter& curEnemy, const std::vector <Tile*>& vpAllPossibleMoveTiles, EnemyMovementSystemManagerResults& results)
{
	// try in the following order
	// 1. explore
	// 2. find a defensive tile
	// 3. stay away from players
	int bestChunkIndex = getFurthestLastExploredChunk(curEnemy);
	std::vector<Tile*> vpTilesToConsider = getTilesClosestToChunk(curEnemy, vpAllPossibleMoveTiles, bestChunkIndex);
	return getMostDefensiveTile(curEnemy, vpTilesToConsider, false, results);
}

Tile* EnemyMovementSystemManager::lonerMove(const CombatCharacter& curEnemy, const std::vector <Tile*>& vpAllPossibleMoveTiles, EnemyMovementSystemManagerResults& results)
{
	const bool melee = false;
	Tile* pBestTileToMoveTo = getMostDamageTile(curEnemy, vpAllPossibleMoveTiles, ECombatActionCategoryType_ATTACK, melee, results);
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, "Most damaging tile: " + pBestTileToMoveTo->mName);
	return pBestTileToMoveTo;
}


// try in the following order
// 1. get a tile to attack from that will do the most good for enemies
// 2. move away or closer from players based on melee
Tile* EnemyMovementSystemManager::getMostDamageTile(const CombatCharacter& curEnemy, const std::vector <Tile*>& vpAllPossibleMoveTiles, const ECombatActionCategoryType actionType, const bool melee, EnemyMovementSystemManagerResults& results)
{
	const CombatManager& combatManager = mWorldData.getStage()->mCombatManager;
	const Grid& grid = mWorldData.getStage()->mGrid;
	int maxNumberOfCharactersCanAttack = 0;
	std::vector<Tile*> vpBestMoveTiles;
	// find move tiles with an action that targets the most targets
	// if no move tiles can reach targets, then pBestMoveTiles is all tiles that target 0 players
	for (int i = 0; i < (actionType == ECombatActionCategoryType_ATTACK ? curEnemy.mCombatMovementManager.getNumAttacks() : curEnemy.mCombatMovementManager.getNumSupports()); i++)
	{
		const Action action = (actionType == ECombatActionCategoryType_ATTACK) ? curEnemy.mCombatMovementManager.getAttackCopy(i) : curEnemy.mCombatMovementManager.getSupportCopy(i);
		for (Tile* pMoveTile : vpAllPossibleMoveTiles)
		{
			// all action tiles with correct character type within vision range
			const int curNumCharactersCanAttack = (int)returnTilesFromActionWithCharactersOnThem(combatManager, grid, *pMoveTile, *curEnemy.mCombatMovementManager.getCurTile(), action, EDirection_ALL, curEnemy.mCombatMovementManager.mVisionPattern).size();
			if (curNumCharactersCanAttack > maxNumberOfCharactersCanAttack)
			{
				// can attack more things
				LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Found tile " + pMoveTile->mName + " that can reach " + std::to_string(curNumCharactersCanAttack) + " characters"));
				maxNumberOfCharactersCanAttack = curNumCharactersCanAttack;
				vpBestMoveTiles = { pMoveTile };
			}
			else if (curNumCharactersCanAttack == maxNumberOfCharactersCanAttack)
			{
				LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Found tile " + pMoveTile->mName + " that can reach " + std::to_string(curNumCharactersCanAttack) + " characters"));
				vpBestMoveTiles.push_back(pMoveTile);
			}
		}
	}
	// move closer/ further to players
	Tile* pCharacterTypeTile = getBestMoveTowardsCharacterType(curEnemy, vpBestMoveTiles, ECombatCharacterType_PLAYER, melee, results);
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, "Most damaging tile: " + pCharacterTypeTile->mName);
	return pCharacterTypeTile;
}

// try in the following order
// 1. get a tile that is safe from all players
// 2. move away or closer from players based on melee
Tile* EnemyMovementSystemManager::getMostDefensiveTile(const CombatCharacter& curEnemy, const std::vector <Tile*>& vpAllPossibleMoveTiles, const bool melee, EnemyMovementSystemManagerResults& results)
{
	// find tile can't get attack from
	float minDistanceAway = melee ? FLT_MAX : 0;
	std::vector<Tile*> pBestTilesToMoveTo;

	for (Tile* pTile : vpAllPossibleMoveTiles)
	{
		if (onSafeTile(mWorldData.getStage()->mCombatManager.getCurAlivePlayers(), curEnemy, *pTile, mWorldData.getStage()->mGrid))
		{
			LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Safe tile: " + pTile->mName));
			pBestTilesToMoveTo.push_back(pTile);
		}
	}

	Tile* pBestTileToMoveTo = nullptr;
	if ((int)pBestTilesToMoveTo.size() == 0)
	{
		// no safe tiles
		pBestTileToMoveTo = getBestMoveTowardsCharacterType(curEnemy, vpAllPossibleMoveTiles, ECombatCharacterType_PLAYER, melee, results);
		LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("No defensive tile, moving " + std::string(melee ? "closer" : "further") + " to players via " + pBestTileToMoveTo->mName));
	}
	else
	{
		// safe tile
		pBestTileToMoveTo = getBestMoveTowardsCharacterType(curEnemy, pBestTilesToMoveTo, ECombatCharacterType_PLAYER, melee, results);
		LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Most defensive tile: " + pBestTileToMoveTo->mName));
	}
	return pBestTileToMoveTo;
}

// try in the following order
// 1. get a tile to encirlces a player and spaces around enemies
// 2. move closer to players
Tile* EnemyMovementSystemManager::getPackTacticsTile(const CombatCharacter& curEnemy, const std::vector <Tile*>& vpAllPossibleMoveTiles, EnemyMovementSystemManagerResults& results)
{
	// attempt to encircle the players
	// best best player to encircle
	const CombatManager& combatManager = mWorldData.getStage()->mCombatManager;
	float outDist = 0;
	const CombatCharacter* pPlayerTarget = getClosestCharacterType(combatManager, *curEnemy.mCombatMovementManager.getCurTile(), ECombatCharacterType_PLAYER, outDist);
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Targeting " + (pPlayerTarget == nullptr ? " NULL " : pPlayerTarget->mName) + " who is " + floatToString(outDist) + " away"));
	SDL_assert(pPlayerTarget != nullptr);
	if (pPlayerTarget == nullptr) { return getBestMoveTowardsCharacterType(curEnemy, vpAllPossibleMoveTiles, ECombatCharacterType_PLAYER, true, results); }

	// get tiles circling the player
	const std::vector<Tile*> vpCircleTiles = returnEncirclingTiles(curEnemy, *pPlayerTarget, vpAllPossibleMoveTiles);
	if ((int)vpCircleTiles.size() == 0)
	{
		LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, "No encircling tiles");
		Tile* pCharacterTypeTile = getBestMoveTowardsCharacterType(curEnemy, vpAllPossibleMoveTiles, ECombatCharacterType_PLAYER, true, results);
		return pCharacterTypeTile;
	}
	else
	{
		LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Found " + std::to_string(vpCircleTiles.size()) + " encircling tiles"));
	}

	// find enemies encirling the target player
	float maxDistanceFromEnemy = 0;
	CombatCharacter* pFurthestEnemy = nullptr;
	const std::vector<CombatCharacter*> vpPackEnemies = findEncirclingPackMembers(curEnemy, *pPlayerTarget);

	if ((int)vpPackEnemies.size() == 0)
	{
		// no enemies are encircling the target player, pick the closest encircling tile
		LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, "No encircling enemies.");
		Tile* pClosestTile = tileShortestDistanceAway(vpCircleTiles, curEnemy);
		LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, "Closest tile: " + pClosestTile->mName);
		return pClosestTile;
	}

	// try to find closest encircling tile spaced from all pack enemies
	Tile* pBestTile = getBestEncircleTile(curEnemy, vpCircleTiles, vpPackEnemies);
	if (pBestTile == nullptr)
	{
		// no encircling tiles within pack range, move away from enemies to build space
		LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, "No encircling tile spaced from pack.");
		return getBestMoveTowardsCharacterType(curEnemy, vpCircleTiles, ECombatCharacterType_ENEMY, false, results);
	}

	// found a good encircling tile
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Most Pact tactics tile: " + (pBestTile == nullptr ? " null " : pBestTile->mName)));
	return pBestTile;
}

// if moveCloser, attempt to move closer to the given character type by
// moving closest to the closest character of the given character type within vision range
// if !moveCloser, attempt to further away from the given character type by
// moving further away from closest character of the given character type
// if no move is possible, return the enemy's current tile
// if no character is visible, pick the first movement tile
Tile* EnemyMovementSystemManager::getBestMoveTowardsCharacterType(const CombatCharacter& curEnemy, const std::vector <Tile*>& vpValidMoveTiles, const ECombatCharacterType targetCharacterType, const bool moveCloser, EnemyMovementSystemManagerResults& results)
{
	const Grid& grid = mWorldData.getStage()->mGrid;
	const CombatManager& combatManager = mWorldData.getStage()->mCombatManager;
	const CombatMovementManager& movementManager = curEnemy.mCombatMovementManager;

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
			results.mpTargetCharacter = pCurCharacter;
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



Tile* EnemyMovementSystemManager::getBestExploreTile(const CombatCharacter& curEnemy, const std::vector <Tile*>& vpAllPossibleMoveTiles)
{
	EActionBehavior enemyBehavior = curEnemy.mCombatMovementManager.getCurActionBehavior();
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, (curEnemy.mName + " is exploring " + getActionBehaviorString(enemyBehavior)));
	switch (enemyBehavior)
	{
	case EActionBehavior_AGGRESSIVE_MELEE:		return exploreAggressiveMelee(curEnemy, vpAllPossibleMoveTiles);
	case EActionBehavior_AGGRESSIVE_RANGED:		return exploreAggressiveRanged(curEnemy, vpAllPossibleMoveTiles);
	case EActionBehavior_DEFENSIVE_MELEE:		return exploreDefensiveMelee(curEnemy, vpAllPossibleMoveTiles);
	case EActionBehavior_DEFENSIVE_RANGED:		return exploreDefensiveRanged(curEnemy, vpAllPossibleMoveTiles);
	case EActionBehavior_PACT_TACTICS:			return explorePackTactics(curEnemy, vpAllPossibleMoveTiles);
	case EActionBehavior_SUPPORTIVE:			return exploreSupportive(curEnemy, vpAllPossibleMoveTiles);
	case EActionBehavior_CURIOUS:				return exploreCurious(curEnemy, vpAllPossibleMoveTiles);
	case EActionBehavior_LONER:					return exploreLoner(curEnemy, vpAllPossibleMoveTiles);
	default:
		SDL_assert(false);
		return curEnemy.mCombatMovementManager.getCurTile();
		break;
	}
}

int EnemyMovementSystemManager::getFurthestLastExploredChunk(const CombatCharacter& curEnemy)
{
	// get the chunks that haven't been seen longest
	std::vector<int> unknownChunks = curEnemy.mCombatCharacterChunkMemory.getLastChunksSeen();
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Found " + std::to_string(unknownChunks.size()) + " chunks that were explored the latest ago."));
	int furthestChunk = -1;
	float furthestDistance = 0;
	for (int chunkIndex : unknownChunks)
	{
		float distanceToChunk = getDistanceBetweenTiles(*curEnemy.mCombatMovementManager.getCurTile(), *mWorldData.getStage()->mGrid.getCenterChunkTile(chunkIndex));
		if (distanceToChunk > furthestDistance)
		{
			furthestChunk = chunkIndex;
			furthestDistance = distanceToChunk;
		}
	}
	return furthestChunk;
}

int EnemyMovementSystemManager::getClosestLastExploredChunk(const CombatCharacter& curEnemy)
{
	// get the chunks that haven't been seen longest
	std::vector<int> unknownChunks = curEnemy.mCombatCharacterChunkMemory.getLastChunksSeen();
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Found " + std::to_string(unknownChunks.size()) + " chunks that were explored the latest ago."));
	int closestChunk = -1;
	float closestDistance = FLT_MAX;
	for (int chunkIndex : unknownChunks)
	{
		float distanceToChunk = getDistanceBetweenTiles(*curEnemy.mCombatMovementManager.getCurTile(), *mWorldData.getStage()->mGrid.getCenterChunkTile(chunkIndex));
		if (distanceToChunk < closestDistance)
		{
			closestChunk = chunkIndex;
			closestDistance = distanceToChunk;
		}
	}
	return closestChunk;
}

std::vector<Tile*> EnemyMovementSystemManager::getTilesClosestToChunk(const CombatCharacter& curEnemy, const std::vector <Tile*>& vpAllPossibleMoveTiles, int chunkIndex)
{
	Grid& grid = mWorldData.getStage()->mGrid;
	std::vector<float> vTileDists(vpAllPossibleMoveTiles.size() + 1, 0);

	float closestToChunk = getDistanceBetweenTiles(*curEnemy.mCombatMovementManager.getCurTile(), *grid.getCenterChunkTile(chunkIndex));
	vTileDists[vpAllPossibleMoveTiles.size()] = closestToChunk;
	int i = 0;
	for (Tile* pTile : vpAllPossibleMoveTiles)
	{
		float distanceToChunk = getDistanceBetweenTiles(*pTile, *grid.getCenterChunkTile(chunkIndex));
		vTileDists[i] = distanceToChunk;
		if (distanceToChunk < closestToChunk)
		{
			closestToChunk = distanceToChunk;
		}
		i++;
	}

	float mTolerance = 2.5f;
	std::vector<Tile*> vpTilesClosestToChunk{};

	i = 0;
	for (Tile* pTile : vpAllPossibleMoveTiles)
	{
		if (abs(vTileDists[i] - closestToChunk) <= mTolerance)
		{
			vpTilesClosestToChunk.push_back(pTile);
		}
		i++;
	}
	if ((int)vpTilesClosestToChunk.size() == 0)
	{
		vpTilesClosestToChunk.push_back(curEnemy.mCombatMovementManager.getCurTile());
	}
	return vpTilesClosestToChunk;
}

std::vector<Tile*> EnemyMovementSystemManager::getTilesBasedOnEnemies(const CombatCharacter& curEnemy, const std::vector <Tile*>& vpAllPossibleMoveTiles, bool wantClose)
{
	CombatManager& combatManager = mWorldData.getStage()->mCombatManager;
	std::vector<float> vTileDists(vpAllPossibleMoveTiles.size() + 1, 0);

	float bestDistanceFromEnemies = distFromOtherEnemies(curEnemy, *curEnemy.mCombatMovementManager.getCurTile(), combatManager);
	vTileDists[vpAllPossibleMoveTiles.size()] = bestDistanceFromEnemies;
	int i = 0;
	for (Tile* pTile : vpAllPossibleMoveTiles)
	{
		float distanceFromEnemies = distFromOtherEnemies(curEnemy, *pTile, combatManager);
		vTileDists[i] = distanceFromEnemies;
		if ((wantClose && distanceFromEnemies < bestDistanceFromEnemies) || (!wantClose && distanceFromEnemies > bestDistanceFromEnemies))
		{
			bestDistanceFromEnemies = distanceFromEnemies;
		}
		i++;
	}

	float mTolerance = 2.5f;
	std::vector<Tile*> vpTilesClosestToEnemies{};

	i = 0;
	for (Tile* pTile : vpAllPossibleMoveTiles)
	{
		if (abs(vTileDists[i] - bestDistanceFromEnemies) <= mTolerance)
		{
			vpTilesClosestToEnemies.push_back(pTile);
		}
		i++;
	}
	if ((int)vpTilesClosestToEnemies.size() == 0)
	{
		vpTilesClosestToEnemies.push_back(curEnemy.mCombatMovementManager.getCurTile());
	}
	return vpTilesClosestToEnemies;
}

Tile* EnemyMovementSystemManager::getTileClosestToUnexploredChunk(const CombatCharacter& curEnemy, const std::vector <Tile*>& vpAllPossibleMoveTiles)
{
	// get the chunks that haven't been seen longest
	std::vector<int> unknownChunks = curEnemy.mCombatCharacterChunkMemory.getLastChunksSeen();
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Found " + std::to_string(unknownChunks.size()) + " chunks that were explored the latest ago."));

	int bestChunkIndex = -1;
	Tile* pBestTile = nullptr;
	float closestDistance = FLT_MAX;
	for (int chunkIndex : unknownChunks)
	{
		for (Tile* pTile : vpAllPossibleMoveTiles)
		{
			float distanceToChunk = getDistanceBetweenTiles(*pTile, *mWorldData.getStage()->mGrid.getCenterChunkTile(chunkIndex));
			if (distanceToChunk < closestDistance)
			{
				bestChunkIndex = chunkIndex;
				closestDistance = distanceToChunk;
				pBestTile = pTile;
			}
		}
	}
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Exploring chunk " + std::to_string(bestChunkIndex) + "."));
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Moving to " + pBestTile->mName + "."));
	return pBestTile;
}

Tile* EnemyMovementSystemManager::chooseExploreTile(const CombatCharacter& curEnemy, const std::vector <Tile*>& vpTiles, const float wallMultiplier, const float enemyMultiplier, const float distMultiplier, const int chunkIndex)
{
	Tile* pBestTile = nullptr;
	float bestScore = -FLT_MAX;
	int maxDim = std::max(mWorldData.getStage()->mGrid.mNumRows, mWorldData.getStage()->mGrid.mNumCols);
	for (Tile* pTile : vpTiles)
	{
		const float wallScore = (maxDim - (float)distToWall(pTile, mWorldData.getStage()->mGrid)) * wallMultiplier;
		const float enemyScore = std::min(distFromOtherEnemies(curEnemy, *pTile, mWorldData.getStage()->mCombatManager), (float)maxDim) * enemyMultiplier;
		const float distScore = -1 * getDistanceBetweenTiles(*pTile, *mWorldData.getStage()->mGrid.getCenterChunkTile(chunkIndex)) * distMultiplier;
		const float totalScore = wallScore + enemyScore + distScore;

		if (totalScore > bestScore)
		{
			pBestTile = pTile;
			bestScore = totalScore;
		}
	}
	if (pBestTile == nullptr)
	{
		SDL_assert(false);
		return nullptr;
	}
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Moving to " + pBestTile->mName + "."));
	return pBestTile;
}


Tile* EnemyMovementSystemManager::exploreAggressiveMelee(const CombatCharacter& curEnemy, const std::vector <Tile*>& vpAllPossibleMoveTiles)
{
	int bestChunkIndex = getFurthestLastExploredChunk(curEnemy);
	float wallMultiplier = 0.2f;
	float enemiesMultiplier = 1.0f;
	float distMultiplier = 1.0f;
	std::vector<Tile*> vpTilesToConsider = getTilesClosestToChunk(curEnemy, vpAllPossibleMoveTiles, bestChunkIndex);
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Exploring chunk " + std::to_string(bestChunkIndex) + "."));
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Found " + std::to_string(vpTilesToConsider.size()) + " tiles closest to chunk."));
	return chooseExploreTile(curEnemy, vpTilesToConsider, wallMultiplier, enemiesMultiplier, distMultiplier, bestChunkIndex);
}

Tile* EnemyMovementSystemManager::exploreAggressiveRanged(const CombatCharacter& curEnemy, const std::vector <Tile*>& vpAllPossibleMoveTiles)
{
	int bestChunkIndex = getFurthestLastExploredChunk(curEnemy);
	float wallMultiplier = 0.75f;
	float enemiesMultiplier = 0.0f;
	float distMultiplier = 1.0f;
	std::vector<Tile*> vpTilesToConsider = getTilesClosestToChunk(curEnemy, vpAllPossibleMoveTiles, bestChunkIndex);
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Exploring chunk " + std::to_string(bestChunkIndex) + "."));
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Found " + std::to_string(vpTilesToConsider.size()) + " tiles closest to chunk."));
	return chooseExploreTile(curEnemy, vpTilesToConsider, wallMultiplier, enemiesMultiplier, distMultiplier, bestChunkIndex);
}

Tile* EnemyMovementSystemManager::exploreDefensiveMelee(const CombatCharacter& curEnemy, const std::vector <Tile*>& vpAllPossibleMoveTiles)
{
	int bestChunkIndex = getClosestLastExploredChunk(curEnemy);
	float wallMultiplier = 0.2f;
	float enemiesMultiplier = 0.0f;
	float distMultiplier = 1.0f;
	std::vector<Tile*> vpTilesToConsider = getTilesClosestToChunk(curEnemy, vpAllPossibleMoveTiles, bestChunkIndex);
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Exploring chunk " + std::to_string(bestChunkIndex) + "."));
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Found " + std::to_string(vpTilesToConsider.size()) + " tiles closest to chunk."));
	return chooseExploreTile(curEnemy, vpTilesToConsider, wallMultiplier, enemiesMultiplier, distMultiplier, bestChunkIndex);
}

Tile* EnemyMovementSystemManager::exploreDefensiveRanged(const CombatCharacter& curEnemy, const std::vector <Tile*>& vpAllPossibleMoveTiles)
{
	int bestChunkIndex = getClosestLastExploredChunk(curEnemy);
	float wallMultiplier = 0.75f;
	float enemiesMultiplier = 1.0f;
	float distMultiplier = 1.0f;
	std::vector<Tile*> vpTilesToConsider = getTilesClosestToChunk(curEnemy, vpAllPossibleMoveTiles, bestChunkIndex);
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Exploring chunk " + std::to_string(bestChunkIndex) + "."));
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Found " + std::to_string(vpTilesToConsider.size()) + " tiles closest to chunk."));
	return chooseExploreTile(curEnemy, vpTilesToConsider, wallMultiplier, enemiesMultiplier, distMultiplier, bestChunkIndex);
}

Tile* EnemyMovementSystemManager::explorePackTactics(const CombatCharacter& curEnemy, const std::vector <Tile*>& vpAllPossibleMoveTiles)
{
	std::vector<Tile*> vpTilesToConsider = getTilesBasedOnEnemies(curEnemy, vpAllPossibleMoveTiles, true);
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Found " + std::to_string(vpTilesToConsider.size()) + " tiles closest to enemies."));
	return getTileClosestToUnexploredChunk(curEnemy, vpAllPossibleMoveTiles);
}

Tile* EnemyMovementSystemManager::exploreSupportive(const CombatCharacter& curEnemy, const std::vector <Tile*>& vpAllPossibleMoveTiles)
{
	int bestChunkIndex = getClosestLastExploredChunk(curEnemy);
	float enemiesMultiplier = 3.0f;
	float wallMultiplier = 0.5f;
	float distMultiplier = 1.0f;
	std::vector<Tile*> vpTilesToConsider = getTilesClosestToChunk(curEnemy, vpAllPossibleMoveTiles, bestChunkIndex);
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Exploring chunk " + std::to_string(bestChunkIndex) + "."));
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Found " + std::to_string(vpTilesToConsider.size()) + " tiles closest to chunk."));
	return chooseExploreTile(curEnemy, vpTilesToConsider, wallMultiplier, enemiesMultiplier, distMultiplier, bestChunkIndex);
}

Tile* EnemyMovementSystemManager::exploreCurious(const CombatCharacter& curEnemy, const std::vector <Tile*>& vpAllPossibleMoveTiles)
{
	int bestChunkIndex = getFurthestLastExploredChunk(curEnemy);
	float wallMultiplier = 0.0f;
	float enemiesMultiplier = -1.0f;
	float distMultiplier = 1.2f;
	std::vector<Tile*> vpTilesToConsider = getTilesClosestToChunk(curEnemy, vpAllPossibleMoveTiles, bestChunkIndex);
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Exploring chunk " + std::to_string(bestChunkIndex) + "."));
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Found " + std::to_string(vpTilesToConsider.size()) + " tiles closest to chunk."));
	return chooseExploreTile(curEnemy, vpTilesToConsider, wallMultiplier, enemiesMultiplier, distMultiplier, bestChunkIndex);
}

Tile* EnemyMovementSystemManager::exploreLoner(const CombatCharacter& curEnemy, const std::vector <Tile*>& vpAllPossibleMoveTiles)
{
	std::vector<Tile*> vpTilesToConsider = getTilesBasedOnEnemies(curEnemy, vpAllPossibleMoveTiles, false);
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_COMBAT, ("Found " + std::to_string(vpTilesToConsider.size()) + " tiles furthest from enemies."));
	return getTileClosestToUnexploredChunk(curEnemy, vpAllPossibleMoveTiles);
}



// go through all actions and figure out which action has the greatest range
float EnemyMovementSystemManager::getMaxActionDist(const CombatCharacter& curEnemy) const
{
	float maxActionRange = 0;
	for (int i = 0; i < curEnemy.mCombatMovementManager.getNumActions(); i++) 
	{
		const Action action = curEnemy.mCombatMovementManager.getActionCopy(i);
		if (action.canUse())
		{
			float actionRange = action.mPattern.mPatternType == ECombatActionGridPattern_WHOLE_GRID ? FLT_MAX : (float)action.mPattern.mPatternSize + (float)action.mPattern.mPatternOut;
			maxActionRange = std::max(maxActionRange, actionRange);
		}
	}
	return maxActionRange;
}

// gets encircling tiles around a target character
std::vector <Tile*> EnemyMovementSystemManager::returnEncirclingTiles(const CombatCharacter& curEnemy, const CombatCharacter& target, const std::vector<Tile*>& vpAllPossibleMoveTiles) const
{
	float rangeFromPlayer = std::min(getMaxActionDist(curEnemy), mIdealRangeFromPlayer);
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
std::vector<CombatCharacter*> EnemyMovementSystemManager::findEncirclingPackMembers(const CombatCharacter& curEnemy, const CombatCharacter& target) const
{
	// find enemies encirling the target player (within idealRangeFromPlayer away from the player)
	std::vector<CombatCharacter*> vpPackEnemies;
	for (CombatCharacter* pEnemy : mWorldData.getStage()->mCombatManager.getCurAliveEnemies())
	{
		if (pEnemy == &curEnemy)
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
Tile* EnemyMovementSystemManager::getBestEncircleTile(const CombatCharacter& curEnemy, const std::vector<Tile*>& vpCircleTiles, const std::vector<CombatCharacter*>& vpPackMembers) const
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
	return tileShortestDistanceAway(vpSpacedCircleTiles, curEnemy);
}