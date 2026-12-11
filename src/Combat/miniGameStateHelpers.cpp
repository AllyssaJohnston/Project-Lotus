#include "miniGameStateHelpers.h"

MouseObjects::~MouseObjects()
{
	mpMouseTile = nullptr;
	mpTooltipTile = nullptr;
	mpLastValidTile = nullptr;

	mpMouseCharacter = nullptr;
	mpLastValidMouseCharacter = nullptr;
}

void MouseObjects::reset()
{
	mpMouseTile = nullptr;
	mpTooltipTile = nullptr;
	mpLastValidTile = nullptr;
	mTileEnter = std::chrono::high_resolution_clock::now();
	mLastValidTileEnter = std::chrono::high_resolution_clock::now();

	mpMouseCharacter = nullptr;
	mpLastValidMouseCharacter = nullptr;
	mCharacterEnter = std::chrono::high_resolution_clock::now();
	mLastValidCharacterEnter = std::chrono::high_resolution_clock::now();
}


std::vector <Tile*> getPlayableMoveTiles(const CombatCharacter& curCharacter, const Grid& grid, const CombatManager& combatManager)
{
	const CombatMovementManager& movementManager = curCharacter.mCombatMovementManager;
	std::vector <Tile*> vpAllPossibleMoveTiles;
	for (Tile* pMoveTile : grid.getPatternTiles(*movementManager.getCurTile(), movementManager.mMovePattern, EDirection_ALL))
	{
		if (isPlayableTile(*pMoveTile) && !combatManager.isCharacterOnTile(*pMoveTile))
		{
			vpAllPossibleMoveTiles.push_back(pMoveTile);
		}
	}
	return vpAllPossibleMoveTiles;
}

std::vector<Tile*> getActionTiles(const CombatManager& combatManager, const Grid& grid, const Tile& refTile, const Action& action, EDirection& outDirection, const Pattern& visionPattern)
{
	EDirection bestDirection = EDirection_INVALID;
	std::vector<Tile*> vpBestActionTilesToAttackWithCharacters;
	Tile* pTile = nullptr;
	switch (action.mNumTilesAffected)
	{
	case ECombatNumTilesRange_ALL:
		outDirection = EDirection_ALL;
		return returnTilesFromActionWithCharactersOnThem(combatManager, grid, refTile, action, EDirection_ALL, visionPattern);
	case ECombatNumTilesRange_DIRECTION:
		for (int i = 0; i < 4; i++)
		{
			const std::vector <Tile*> vpCurDirectionalTilesToAttackWithCharacters = returnTilesFromActionWithCharactersOnThem(combatManager, grid, refTile, action, (EDirection)i, visionPattern);
			if (vpCurDirectionalTilesToAttackWithCharacters.size() > vpBestActionTilesToAttackWithCharacters.size())
			{
				vpBestActionTilesToAttackWithCharacters = vpCurDirectionalTilesToAttackWithCharacters;
				bestDirection = (EDirection)i;
			}
		}
		outDirection = bestDirection;
		return vpBestActionTilesToAttackWithCharacters;
	case ECombatNumTilesRange_ONE:
		outDirection = EDirection_ALL;
		pTile = returnTileFromAttackWithLowestHealthCharacter(combatManager, grid, refTile, action, EDirection_ALL, visionPattern);
		return (pTile == nullptr) ? std::vector<Tile*>{} : std::vector<Tile*>{pTile};
	default:
		SDL_assert(false);
	}
	outDirection = EDirection_INVALID;
	return {};
}

std::vector <Tile*> returnTilesFromActionWithCharactersOnThem(const CombatManager& combatManager, const Grid& grid, const Tile& tileToActionFrom, const Tile& tileToVisionFrom, const Action& curAction, EDirection direction, const Pattern& visionPattern)
{
	if (!curAction.canUse())
	{
		return {};
	}

	std::vector <Tile*> vpTilesWithCharacters;
	for (const CombatCharacter* pCurCharacterToTest : combatManager.getCurCharactersOfType(curAction.mActionTargetType, curAction.mActionTargetState))
	{
		Tile* pCharacterTile = pCurCharacterToTest->mCombatMovementManager.getCurTile();
		if (pCharacterTile->getAttributeModifier() != ECombatTileAttributeModifier_HIDE && grid.withinPattern(tileToActionFrom, *pCharacterTile, curAction.mPattern, direction) 
				&& (grid.withinPattern(tileToVisionFrom, *pCharacterTile, visionPattern, EDirection_ALL) || tileToVisionFrom == *pCharacterTile))
		{
			vpTilesWithCharacters.push_back(pCharacterTile);
		}
	}
	return vpTilesWithCharacters;
}

std::vector <Tile*> returnTilesFromActionWithCharactersOnThem(const CombatManager& combatManager, const Grid& grid, const Tile& refTile, const Action& curAction, EDirection direction, const Pattern& visionPattern)
	{ return returnTilesFromActionWithCharactersOnThem(combatManager, grid, refTile, refTile, curAction, direction, visionPattern); }


Tile* returnTileFromAttackWithLowestHealthCharacter(const CombatManager& combatManager, const Grid& grid, const Tile& tileToActionFrom, const Tile& tileToVisionFrom, const Action& curAction, const EDirection direction, const Pattern& visionPattern)
{
	if (!curAction.canUse())
	{
		return nullptr;
	}

	// get lowest health player in range of action tiles
	std::vector<CombatCharacter*> vpCharactersByHealth = combatManager.getCurCharactersOfType(curAction.mActionTargetType, curAction.mActionTargetState);
	std::sort(vpCharactersByHealth.begin(), vpCharactersByHealth.end(), SortCharacterByHealth());
	for (const CombatCharacter* pCurCharacterToTest : vpCharactersByHealth)
	{
		Tile* pTile = pCurCharacterToTest->mCombatMovementManager.getCurTile();
		if (pTile->getAttributeModifier() != ECombatTileAttributeModifier_HIDE && grid.withinPattern(tileToActionFrom, *pTile, curAction.mPattern, direction) 
				&& (grid.withinPattern(tileToVisionFrom, *pTile, visionPattern, EDirection_ALL) || tileToVisionFrom == *pTile))
		{
			return pTile;
		}
	}
	return nullptr;
}

Tile* returnTileFromAttackWithLowestHealthCharacter(const CombatManager& combatManager, const Grid& grid, const Tile& refTile, const Action& curAction, const EDirection direction, const Pattern& visionPattern) 
	{ return returnTileFromAttackWithLowestHealthCharacter(combatManager, grid, refTile, refTile, curAction, direction, visionPattern); }


CombatCharacter* getClosestCharacterType(const CombatManager& combatManager, const Tile& refTile, const ECombatCharacterType characterType, float& outDist)
{
	outDist = FLT_MAX;
	CombatCharacter* pTarget = nullptr;
	for (CombatCharacter* pPotentialTarget : combatManager.getCurCharactersOfType(characterType, ECombatCharacterState_ALIVE))
	{
		const float distance = getDistanceBetweenTiles(refTile, *pPotentialTarget->mCombatMovementManager.getCurTile());
		if (distance < outDist)
		{
			pTarget = pPotentialTarget;
			outDist = distance;
		}
	}
	return pTarget;
}

Tile* tileShortestDistanceAway(const std::vector<Tile*>& vpMoveTiles, const CombatCharacter& curCharacter)
{
	Tile* pShortestDistAway = nullptr;
	float shortestDistance = FLT_MAX;
	for (Tile* pTile : vpMoveTiles)
	{
		const float distance = getDistanceBetweenTiles(*pTile, *curCharacter.mCombatMovementManager.getCurTile());
		if (distance < shortestDistance)
		{
			pShortestDistAway = pTile;
			shortestDistance = distance;
		}
	}
	return pShortestDistAway;
}

bool onSafeTile(const std::vector<CombatCharacter*> pAllCharacters, const CombatCharacter& curCharacter, const Tile& tileToTest, const Grid& grid)
{
	for (CombatCharacter* pCharacter : pAllCharacters)
	{
		if (pCharacter == &curCharacter)
		{
			continue;
		}
		if (pCharacter->getStuns() <= 0)
		{
			// not stunned
			for (const Action& attack : pCharacter->mCombatMovementManager.getActions())
			{
				if (attack.getCurCooldown() == 0 && characterTypeFit(attack.mActionTargetType, attack.mActionTargetState, curCharacter.mType, curCharacter.getState()) && attack.mDamagePercent > 0 &&
					grid.withinPattern(*pCharacter->mCombatMovementManager.getCurTile(), tileToTest, attack.mPattern, EDirection_ALL))
				{
					// in attack range
					return false;
				}
			}
		}
	}
	return true;
}

bool encirclingTile(const std::vector<CombatCharacter*> vpPackMembers, const float rangeFromPack, const Tile& tile)
{
	for (CombatCharacter* pEnemy : vpPackMembers)
	{
		if (getDistanceBetweenTiles(tile, *pEnemy->mCombatMovementManager.getCurTile()) < rangeFromPack)
		{
			return false;
		}
	}
	return true;
}


bool inPlayerVisionRange(const CombatCharacter& characterToSee, const CombatManager& combatManager, const Grid& grid)
{
	const Tile& tileToTest = *characterToSee.mCombatMovementManager.getCurTile();
	for (const CombatCharacter* pPlayer : combatManager.getCurAlivePlayers())
	{
		if (&characterToSee == pPlayer)
		{
			return true;
		}
		const Tile& characterTile = *pPlayer->mCombatMovementManager.getCurTile();
		if (grid.withinPattern(characterTile, tileToTest, pPlayer->mCombatMovementManager.mVisionPattern, EDirection_ALL))
		{
			return true;
		}
	}
	return false;
}


void updateChunksSeen(CombatCharacter& character, const Grid& grid)
{
	std::vector<Tile*> vpVisionTiles = grid.getPatternTiles(*character.mCombatMovementManager.getCurTile(), character.mCombatMovementManager.mVisionPattern, EDirection_ALL);
	std::vector<int> chunkMem = character.mCombatCharacterChunkMemory.getChunkMemory();
	for (int& memory : chunkMem)
	{
		if (memory != INT_MAX)
		{
			memory++;
		}
	}
	for (Tile* pTile : vpVisionTiles)
	{
		chunkMem[pTile->mChunk] = 0;
	}
	chunkMem[character.mCombatMovementManager.getCurTile()->mChunk] = -1;
	character.mCombatCharacterChunkMemory.setChunkMemory(chunkMem);
}


int distToWall(const Tile* pTile, const Grid& grid) { return std::min({ pTile->mRow, grid.mNumRows - 1 - pTile->mRow, pTile->mCol, grid.mNumCols - 1 - pTile->mCol }); }

float distFromOtherEnemies(const CombatCharacter& curEnemy, const Tile& refTile, const CombatManager& combatManager)
{
	float distFromEnemies = FLT_MAX;
	for (CombatCharacter* pPotentialTarget : combatManager.getCurCharactersOfType(ECombatCharacterType_ENEMY, ECombatCharacterState_ALIVE))
	{
		if (&curEnemy == pPotentialTarget)
		{
			continue;
		}
		const float curDistFromEnemies = getDistanceBetweenTiles(refTile, *pPotentialTarget->mCombatMovementManager.getCurTile());
		if (curDistFromEnemies < distFromEnemies)
		{
			distFromEnemies = curDistFromEnemies;
		}
	}
	return distFromEnemies;
}


std::vector <Tile*> returnTilesWithoutCharacters(const CombatManager& combatManager, const std::vector <Tile*>& listOfTiles)
{
	std::vector <Tile*> vpTilesWithoutCharacters = listOfTiles;
	for (int countTile = (int)vpTilesWithoutCharacters.size() - 1; countTile > -1; countTile--)
	{
		const Tile* pCurTile = vpTilesWithoutCharacters[countTile];
		for (CombatCharacter* pCurCharacter : combatManager.getCurAliveCharacters())
		{
			if (pCurCharacter->mCombatMovementManager.getCurTile() == pCurTile)
			{
				vpTilesWithoutCharacters.erase(listOfTiles.begin() + countTile);
			}
		}
	}
	return vpTilesWithoutCharacters;
}

std::string getExplanationOfMoveString(const CombatCharacter& movingCharacter, CombatCharacter* pTargetCharacter, const Tile& tileMovedTo, const bool visible)
{
	if (movingCharacter.mType == ECombatCharacterType_ENEMY)
	{
		// enemy
		if (!visible)
		{
			return movingCharacter.mName + "'s location is unknown.";
		}
		if (pTargetCharacter == nullptr)
		{
			return movingCharacter.mName + " moved to " + std::to_string(tileMovedTo.mRow) + ", " + std::to_string(tileMovedTo.mCol) + " to explore.";
		}
		switch (movingCharacter.mCombatMovementManager.getCurActionBehavior())
		{
		case EActionBehavior_AGGRESSIVE_MELEE:
		case EActionBehavior_AGGRESSIVE_RANGED:
			return movingCharacter.mName + " moved to " + std::to_string(tileMovedTo.mRow) + ", " + std::to_string(tileMovedTo.mCol) + " to aggressively target " + pTargetCharacter->mName + ".";
			break;
		case EActionBehavior_DEFENSIVE_MELEE:
		case EActionBehavior_DEFENSIVE_RANGED:
			return movingCharacter.mName + " moved to " + std::to_string(tileMovedTo.mRow) + ", " + std::to_string(tileMovedTo.mCol) + " to defensively target " + pTargetCharacter->mName + ".";
			break;
		case EActionBehavior_PACT_TACTICS:
			return movingCharacter.mName + " moved to " + std::to_string(tileMovedTo.mRow) + ", " + std::to_string(tileMovedTo.mCol) + " to join in targeting " + pTargetCharacter->mName + ".";
			break;
		case EActionBehavior_SUPPORTIVE:
			return movingCharacter.mName + " moved to " + std::to_string(tileMovedTo.mRow) + ", " + std::to_string(tileMovedTo.mCol) + " to target " + pTargetCharacter->mName + ".";
			break;
		case EActionBehavior_CURIOUS:
			return movingCharacter.mName + " moved to " + std::to_string(tileMovedTo.mRow) + ", " + std::to_string(tileMovedTo.mCol) + " to explore around " + pTargetCharacter->mName + ".";
			break;
		case EActionBehavior_LONER:
			return movingCharacter.mName + " moved to " + std::to_string(tileMovedTo.mRow) + ", " + std::to_string(tileMovedTo.mCol) + " to target " + pTargetCharacter->mName + ".";
			break;
		default:
			SDL_assert(false);
			break;
		}
	}
	// player or no known action behavior
	return movingCharacter.mName + " moved to " + std::to_string(tileMovedTo.mRow) + ", " + std::to_string(tileMovedTo.mCol) + ".";
}

void changeGridFocalPoint(CombatManager& combatManager, Grid& grid, CombatCharacter& focalCharacter, std::vector<Tile*>& vpPlayerVisionTiles)
{
	if (std::find(vpPlayerVisionTiles.begin(), vpPlayerVisionTiles.end(), focalCharacter.mCombatMovementManager.getCurTile()) != vpPlayerVisionTiles.end())
	{
		// in vision range of players
		// focus grid view on this character
		grid.setFocalPoint(focalCharacter.mCombatMovementManager.getCurTile());
	}
	else
	{
		// the character is not in the vision range of players
		// focus on the first player instead to not reveal the secret location
		grid.setFocalPoint(combatManager.getFromAllCharacters(0)->mCombatMovementManager.getCurTile());
	}
	combatManager.updateAllCharacterLocs();
}

EMiniGameState getPostBufferState(const CombatCharacter& character)
{
	if (character.getStuns() > 0)
	{
		return EMiniGameState_CHARACTER_STUNNED;
	}
	switch (character.mType)
	{
	case ECombatCharacterType_PLAYER:	return EMiniGameState_PLAYER_WAIT_FOR_MOVE_INPUT;
	case ECombatCharacterType_ENEMY:	return EMiniGameState_ENEMY_MOVE_CHARACTER;
	default:
		SDL_assert(false);
		return EMiniGameState_INVALID;
	}
}


bool buildNextLevel(const MiniGameWorldData& worldData, const LevelData& nextLevelData) { return (!worldData.onLastStage() or worldData.onLastStage() and (nextLevelData.mType == ELevelType_MINI_GAME) or SettingsManager::miniGameRushMode); }