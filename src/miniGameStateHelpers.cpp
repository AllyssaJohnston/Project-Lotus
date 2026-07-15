#include "miniGameStateHelpers.h"


MiniGameStateData::~MiniGameStateData()
{
	mpCharacter = nullptr;
	mpTargetCharacter = nullptr;
	mpTileToMoveTo = nullptr;
	mpTileLastMovedTo = nullptr;
	for (Tile* pTile : mvpTilesToAttack)
	{
		pTile = nullptr;
	}
	mvpTilesToAttack.clear();
}

CombatCharacter* MiniGameStateData::getCharacter() const { return mpCharacter; }

int MiniGameStateData::getCharacterIndex() const { return mCharacterIndex; }

void MiniGameStateData::setCharacter(CombatCharacter* pCharacter, const int index)
{
	mpCharacter = pCharacter;
	mCharacterIndex = index;
}

void MiniGameStateData::reset()
{
	mpCharacter				= nullptr;
	mCharacterIndex			= -1;
	mpTileToMoveTo			= nullptr;
	mvpTilesToAttack.clear();
	mpCurAttack				= nullptr;
	mCurAttackDirection		= EDirection_INVALID;
	mActionPlan				= EMiniGameStateAction_INVALID;
	mNextMiniGameState		= EMiniGameState_INVALID;
	mPostBufferGameState	= EMiniGameState_INVALID;

	mTicks					= 0;
	mTickYet				= false;
}


std::vector <Tile*> getPlayableTiles(const CombatCharacter& curCharacter, const Grid& grid, const CombatManager& combatManager)
{
	std::vector <Tile*> vpAllPossibleMoveTiles;
	for (TileCoords& curTileCoords : curCharacter.mCombatMovementManager.getMoveTileCoords())
	{
		Tile* pCurTile = grid.findTile(curTileCoords);
		if (pCurTile != nullptr && isPlayableTile(*pCurTile) && !combatManager.isCharacterOnTile(*pCurTile))
		{
			vpAllPossibleMoveTiles.push_back(pCurTile);
		}
	}
	return vpAllPossibleMoveTiles;
}

Tile* getMostAggressiveTile(const std::vector <Tile*>& vpAllPossibleMoveTiles, const CombatManager& combatManager, const Grid& grid, CombatCharacter& curEnemy, const bool melee)
{
	// priortize num characters that can attack
	// then priortize distance
	int maxNumberOfCharactersCanAttack = 0;
	float minDistanceFromPlayer = melee ? FLT_MAX : 0;
	Tile* pBestTileToMoveTo = getMostDamageTile(vpAllPossibleMoveTiles, combatManager, grid, curEnemy, melee);

	if (pBestTileToMoveTo == nullptr)
	{
		pBestTileToMoveTo = melee ? moveCloserToPlayer(vpAllPossibleMoveTiles, combatManager, curEnemy) : moveAwayToPlayer(vpAllPossibleMoveTiles, combatManager, curEnemy);
	}
	
	return pBestTileToMoveTo;
}

Tile* getMostDefensiveTile(const std::vector <Tile*>& vpAllPossibleMoveTiles, const CombatManager& combatManager, const Grid& grid, const CombatCharacter& curEnemy, const bool melee)
{
	Tile* pBestTileToMoveTo = nullptr;
	float minDistanceAway = melee ? FLT_MAX : 0;
	for (Tile* pTile : vpAllPossibleMoveTiles)
	{
		for (CombatCharacter* pCharacter : combatManager.getCurAlivePlayers())
		{
			if (pCharacter->getStuns() <= 0)
			{
				// not stunned
				for (const Attack& attack : pCharacter->mCombatMovementManager.getAttacks())
				{
					if (attack.mCurCooldown == 0 && characterTypeFit(attack.mAttackTargetType, attack.mAttackTargetAlive, ECombatCharacterType_ENEMY, true))
					{
						// potential attacker could use this attack
						if (tileInAttackRange(attack, EDirection_ALL, grid, pTile, pCharacter->mCombatMovementManager.getCurTile()) && attack.mDamagePercent > 0)
						{
							// in attack range
							continue;
							
						}
					}
				}
			}
			// safe tile
			const float curDistance = getDistanceBetweenTiles(*pTile, *curEnemy.mCombatMovementManager.getCurTile());
			if ((melee && curDistance < minDistanceAway) || (!melee && curDistance > minDistanceAway))
			{
				minDistanceAway = curDistance;
				pBestTileToMoveTo = pTile;
			}
		}
	}
	return pBestTileToMoveTo;
}

Tile* getPactTacticsTile(const std::vector <Tile*>& vpAllPossibleMoveTiles, const CombatManager& combatManager, const Grid& grid, const CombatCharacter& curEnemy)
{
	const float idealRangeFromPlayer = 2.0f;
	const float idealRangeFromPack = 4.0f;

	// attempt to encircle the players
	// best best player to encircle
	float minDistanceFromPlayer = FLT_MAX;
	Tile* pCurTileToMoveTo = curEnemy.mCombatMovementManager.getCurTile();
	CombatCharacter* pPlayerTarget = nullptr;
	for (CombatCharacter* pPlayer : combatManager.getCurAlivePlayers())
	{
		const float distance = getDistanceBetweenTiles(*curEnemy.mCombatMovementManager.getCurTile(), *pPlayer->mCombatMovementManager.getCurTile());
		if (withinRange(distance, idealRangeFromPlayer, .5f))
		{
			pPlayerTarget = pPlayer;
			break;
		}
		else if (distance < minDistanceFromPlayer)
		{
			pPlayerTarget = pPlayer;
			minDistanceFromPlayer = distance;
		}
		else if (pPlayerTarget == nullptr)
		{
			pPlayerTarget = pPlayer;
		}
	}

	// get tiles circling the player
	minDistanceFromPlayer = FLT_MAX;
	std::vector<Tile*> vpCircleTiles;
	for (Tile* pCurTile : vpAllPossibleMoveTiles)
	{
		const float distance = getDistanceBetweenTiles(*pCurTile, *pPlayerTarget->mCombatMovementManager.getCurTile());
		if (withinRange(distance, idealRangeFromPlayer, .5f))
		{
			vpCircleTiles.push_back(pCurTile);
		}
		else if (distance <= minDistanceFromPlayer)
		{
			minDistanceFromPlayer = distance;
			pCurTileToMoveTo = pCurTile;
		}
	}

	// if no tiles circle the player, just move closer to a player
	if ((int)vpCircleTiles.size() == 0 || pPlayerTarget == nullptr)
	{
		return pCurTileToMoveTo;
	}

	// find enemies encirling the target player
	float maxDistanceFromEnemy = 0;
	CombatCharacter* pFurthestEnemy = nullptr;
	std::vector<CombatCharacter*> vpPackEnemies;
	for (CombatCharacter* pEnemy : combatManager.getCurAliveEnemies())
	{
		if (pEnemy == &curEnemy)
		{
			continue;
		}
		const float distanceFromPlayer = getDistanceBetweenTiles(*pEnemy->mCombatMovementManager.getCurTile(), *pPlayerTarget->mCombatMovementManager.getCurTile());
		if (withinRange(distanceFromPlayer, idealRangeFromPack, .5f))
		{
			vpPackEnemies.push_back(pEnemy);
		}
		else if (distanceFromPlayer > maxDistanceFromEnemy)
		{
			maxDistanceFromEnemy = distanceFromPlayer;
			pFurthestEnemy = pEnemy;
		}
		else if (pFurthestEnemy == nullptr)
		{
			pFurthestEnemy = pEnemy;
		}
	}

	// if no enemies are encircling the target player, just move closer to the player
	if ((int)vpPackEnemies.size() == 0)
	{
		return pCurTileToMoveTo;
	}
	if (pFurthestEnemy == nullptr)
	{
		// failed to find any suitable tile
		return curEnemy.mCombatMovementManager.getCurTile();
	}

	// try to find a tile in range of all pack enemies,
	// else move closer to a pack enemy
	float minDistanceFromFurthestEnemy = FLT_MAX;
	for (Tile* pTile : vpCircleTiles)
	{
		bool validTile = true;
		for (CombatCharacter* pEnemy : vpPackEnemies)
		{
			const float distanceFromEnemy = getDistanceBetweenTiles(*pTile, *pEnemy->mCombatMovementManager.getCurTile());
			if (!withinRange(distanceFromEnemy, idealRangeFromPack, .5f))
			{
				validTile = false;
			}
		}
		if (validTile)
		{
			return pCurTileToMoveTo;
		}
		const float distanceFromFurthestEnemy = getDistanceBetweenTiles(*pTile, *pFurthestEnemy->mCombatMovementManager.getCurTile());
		if (distanceFromFurthestEnemy < minDistanceFromFurthestEnemy)
		{
			minDistanceFromFurthestEnemy = distanceFromFurthestEnemy;
			pCurTileToMoveTo = pTile;
		}
	}

	return pCurTileToMoveTo;
}

Tile* getMostSupportiveTile(const std::vector <Tile*>& vpAllPossibleMoveTiles, const CombatManager& combatManager, const Grid& grid, CombatCharacter& curEnemy)
{
	// find a tile to use a supportive action from
	// move close away from players
	int maxNumberOfCharactersCanAttack = 0;
	float minDistanceFromPlayer = FLT_MAX;
	Tile* pBestTileToMoveTo = nullptr;
	for (Tile* pMoveTile : vpAllPossibleMoveTiles)
	{
		std::vector<Tile*> vpAttackTargetTiles = returnTilesFromSupportiveAttack(combatManager, grid, pMoveTile, curEnemy.mCombatMovementManager.getAttacks(), EDirection_ALL);
		int curNumCharactersCanAttack = (int)vpAttackTargetTiles.size();
		for (Tile* pPlayerTile : vpAttackTargetTiles)
		{
			const float curDistance = getDistanceBetweenTiles(*pMoveTile, *pPlayerTile);
			if (curNumCharactersCanAttack > maxNumberOfCharactersCanAttack)
			{
				// can attack more things
				pBestTileToMoveTo = pMoveTile;
				maxNumberOfCharactersCanAttack = curNumCharactersCanAttack;
				minDistanceFromPlayer = curDistance;
			}
			else if ((curDistance > minDistanceFromPlayer))
			{
				// melee and closer to a player or not melee and move away from a player
				pBestTileToMoveTo = pMoveTile;
				minDistanceFromPlayer = curDistance;
			}
		}
	}
	return pBestTileToMoveTo;
}



Tile* getMostDamageTile(const std::vector <Tile*>& vpAllPossibleMoveTiles, const CombatManager& combatManager, const Grid& grid, CombatCharacter& curEnemy, const bool melee)
{
	int maxNumberOfCharactersCanAttack = 0;
	float minDistanceFromPlayer = melee ? FLT_MAX : 0;
	Tile* pBestTileToMoveTo = nullptr;
	for (Tile* pMoveTile : vpAllPossibleMoveTiles)
	{
		std::vector<Tile*> vpPlayerTiles = returnTilesFromAttacksWithPlayersOnThem(combatManager, grid, pMoveTile, curEnemy.mCombatMovementManager.getAttacks(), EDirection_ALL);
		int curNumCharactersCanAttack = (int)vpPlayerTiles.size();
		for (Tile* pPlayerTile : vpPlayerTiles)
		{
			const float curDistance = getDistanceBetweenTiles(*pMoveTile, *pPlayerTile);
			if (curNumCharactersCanAttack > maxNumberOfCharactersCanAttack)
			{
				// can attack more things
				pBestTileToMoveTo = pMoveTile;
				maxNumberOfCharactersCanAttack = curNumCharactersCanAttack;
				minDistanceFromPlayer = curDistance;
			}
			else if ((melee && curDistance < minDistanceFromPlayer) || (!melee && curDistance > minDistanceFromPlayer))
			{
				// melee and closer to a player or not melee and move away from a player
				pBestTileToMoveTo = pMoveTile;
				minDistanceFromPlayer = curDistance;
			}
		}
	}
	return pBestTileToMoveTo;
}

Tile* moveCloserToPlayer(const std::vector <Tile*>& vpAllPossibleMoveTiles, const CombatManager& combatManager, const CombatCharacter& curEnemy)
{
	// No tiles enemy can attack from
	// move closer to a player
	float minDistanceFromPlayer = FLT_MAX;
	Tile* pCurTileToMoveTo = curEnemy.mCombatMovementManager.getCurTile();
	for (CombatCharacter* pCurCharacter : combatManager.getCurAlivePlayers())
	{
		for (Tile* pCurTile : vpAllPossibleMoveTiles)
		{
			const float distance = getDistanceBetweenTiles(*pCurTile, *pCurCharacter->mCombatMovementManager.getCurTile());
			if (distance < minDistanceFromPlayer)
			{
				minDistanceFromPlayer = distance;
				pCurTileToMoveTo = pCurTile;
			}
		}
	}
	return pCurTileToMoveTo;
}

Tile* moveAwayToPlayer(const std::vector <Tile*>& vpAllPossibleMoveTiles, const CombatManager& combatManager, const CombatCharacter& curEnemy)
{
	// No tiles enemy can attack from
	// move away to a player
	float minDistanceFromPlayer = 0;
	Tile* pCurTileToMoveTo = curEnemy.mCombatMovementManager.getCurTile();
	for (CombatCharacter* pCurCharacter : combatManager.getCurAlivePlayers())
	{
		for (Tile* pCurTile : vpAllPossibleMoveTiles)
		{
			const float distance = getDistanceBetweenTiles(*pCurTile, *pCurCharacter->mCombatMovementManager.getCurTile());
			if (distance > minDistanceFromPlayer)
			{
				minDistanceFromPlayer = distance;
				pCurTileToMoveTo = pCurTile;
			}
		}
	}
	return pCurTileToMoveTo;
}



std::vector <Tile*> returnTilesFromAttackWithPlayersOnThem(const CombatManager& combatManager, const Grid& grid, const Tile* const pReferenceTile, const Attack& curAttack, EDirection direction)
{
	std::vector <Tile*> vpTilesWithPlayers;
	if (!curAttack.canUse())
	{
		return vpTilesWithPlayers;
	}

	if (curAttack.mType == ECombatActionGridPattern_WHOLE_GRID)
	{
		// just return the tiles with players
		for (const CombatCharacter* pCurCharacterToTest : combatManager.getCurAliveCharacters())
		{
			if (pCurCharacterToTest->mType == ECombatCharacterType_PLAYER)
			{
				vpTilesWithPlayers.push_back(pCurCharacterToTest->mCombatMovementManager.getCurTile());
			}
		}
	}
	else
	{
		for (const TileCoords& curTileCoord : returnTileCoords(*pReferenceTile, curAttack.mType, curAttack.mNum, curAttack.mOut, direction))
		{
			Tile* pCurAttackTile = grid.findTile(curTileCoord);
			if (pCurAttackTile == nullptr)
			{
				continue;
			}
			for (CombatCharacter* pCurCharacterToTest : combatManager.getCurAliveCharacters())
			{
				if (pCurCharacterToTest->mType == ECombatCharacterType_PLAYER && pCurCharacterToTest->mCombatMovementManager.getCurTile() == pCurAttackTile)
				{
					vpTilesWithPlayers.push_back(pCurAttackTile);
				}
			}
		}
	}
	return vpTilesWithPlayers;
}

std::vector <Tile*> returnTilesFromAttacksWithPlayersOnThem(const CombatManager& combatManager, const Grid& grid, const Tile* const pReferenceTile, const std::vector<Attack>& attacks, const EDirection direction)
{
	std::vector <Tile*> pTilesWithPlayers;
	for (const Attack& curAttack : attacks)
	{
		if (!curAttack.canUse())
		{
			continue;
		}
		for (Tile* pCurTile : returnTilesFromAttackWithPlayersOnThem(combatManager, grid, pReferenceTile, curAttack, direction))
		{
			if (std::find(pTilesWithPlayers.begin(), pTilesWithPlayers.end(), pCurTile) == pTilesWithPlayers.end())
			{
				pTilesWithPlayers.push_back(pCurTile);
			}
		}
	}
	return pTilesWithPlayers;
}

std::vector<Tile*> returnTilesFromSupportiveAttack(const CombatManager& combatManager, const Grid& grid, const Tile* const pReferenceTile, const Attack& curAttack, const EDirection direction)
{
	std::vector <Tile*> vpTilesWithPlayers;
	if (!curAttack.canUse())
	{
		return vpTilesWithPlayers;
	}

	if (curAttack.mType == ECombatActionGridPattern_WHOLE_GRID)
	{
		// just return the tiles with the correct character type
		for (const CombatCharacter* pCurCharacterToTest : combatManager.getCurAliveCharacters())
		{
			if (pCurCharacterToTest->mType == curAttack.mAttackTargetType)
			{
				vpTilesWithPlayers.push_back(pCurCharacterToTest->mCombatMovementManager.getCurTile());
			}
		}
	}
	else
	{
		for (const TileCoords& curTileCoord : returnTileCoords(*pReferenceTile, curAttack.mType, curAttack.mNum, curAttack.mOut, direction))
		{
			Tile* pCurAttackTile = grid.findTile(curTileCoord);
			if (pCurAttackTile == nullptr)
			{
				continue;
			}
			for (CombatCharacter* pCurCharacterToTest : combatManager.getCurAliveCharacters())
			{
				if (pCurCharacterToTest->mType == curAttack.mAttackTargetType && pCurCharacterToTest->mCombatMovementManager.getCurTile() == pCurAttackTile)
				{
					vpTilesWithPlayers.push_back(pCurAttackTile);
				}
			}
			pCurAttackTile = nullptr;
		}
	}
	return vpTilesWithPlayers;
}

std::vector<Tile*> returnTilesFromSupportiveAttack(const CombatManager& combatManager, const Grid& grid, const Tile* const pReferenceTile, const std::vector<Attack>& attacks, const EDirection direction)
{
	std::vector <Tile*> pAttackTiles;
	for (const Attack& curAttack : attacks)
	{
		if (!curAttack.canUse())
		{
			continue;
		}
		for (Tile* pCurTile : returnTilesFromSupportiveAttack(combatManager, grid, pReferenceTile, curAttack, direction))
		{
			if (std::find(pAttackTiles.begin(), pAttackTiles.end(), pCurTile) == pAttackTiles.end())
			{
				pAttackTiles.push_back(pCurTile);
			}
		}
	}
	return pAttackTiles;
}



Tile* returnTileFromAttackWithLowestHealthPlayer(const CombatManager& combatManager, const Grid& grid, const Tile* const pReferenceTile, const Attack& curAttack, const EDirection direction)
{
	CombatCharacter* pLowestHealthPlayer = nullptr;
	if (!curAttack.canUse())
	{
		return nullptr;
	}

	if (curAttack.mType == ECombatActionGridPattern_WHOLE_GRID)
	{
		// just return the tiles with players
		for (CombatCharacter* pCurCharacterToTest : combatManager.getCurAliveCharacters())
		{
			if (pCurCharacterToTest->mType == ECombatCharacterType_PLAYER && (pLowestHealthPlayer == nullptr || pCurCharacterToTest->getCurHealth() < pLowestHealthPlayer->getCurHealth()))
			{
				pLowestHealthPlayer = pCurCharacterToTest;
			}
		}
	}
	else
	{
		for (const TileCoords& curTileCoord : returnTileCoords(*pReferenceTile, curAttack.mType, curAttack.mNum, curAttack.mOut, direction))
		{
			const Tile* pCurAttackTile = grid.findTile(curTileCoord);
			if (pCurAttackTile == nullptr)
			{
				continue;
			}
			for (CombatCharacter* pCurCharacterToTest : combatManager.getCurAliveCharacters())
			{
				if (pCurCharacterToTest->mType == ECombatCharacterType_PLAYER && pCurCharacterToTest->mCombatMovementManager.getCurTile() == pCurAttackTile 
							&& (pLowestHealthPlayer == nullptr || pCurCharacterToTest->getCurHealth() < pLowestHealthPlayer->getCurHealth()))
				{
					pLowestHealthPlayer = pCurCharacterToTest;
				}
			}
		}
	}
	if (pLowestHealthPlayer == nullptr)
	{
		return nullptr;
	}
	return pLowestHealthPlayer->mCombatMovementManager.getCurTile();
}


bool tileInAttackRange(const Attack& attack, const EDirection attackDirection, const Grid& grid, const Tile* const pGivenTile, const Tile* const pTileToAttackFrom)
{
	if (attack.mType == ECombatActionGridPattern_WHOLE_GRID)
	{
		return true;
	}
	for (const TileCoords& coords : returnTileCoords(*pTileToAttackFrom, attack.mType, attack.mNum, attack.mOut, (attack.mNumTilesToAttack == ECombatNumTilesToAttack_DIRECTION ? attackDirection : EDirection_ALL)))
	{
		Tile* pTile = grid.findTile(coords);
		if (pTile != nullptr && pTile == pGivenTile)
		{
			return true;
		}
	}
	return false;
}


std::vector <Tile*> returnTilesWithoutCharacters(const CombatManager& combatManager, const std::vector <Tile*>& listOfTiles)
{
	std::vector <Tile*> pTilesWithoutCharacters = listOfTiles;
	for (int countTile = (int)pTilesWithoutCharacters.size() - 1; countTile > -1; countTile--)
	{
		const Tile* pCurTile = pTilesWithoutCharacters[countTile];
		for (CombatCharacter* pCurCharacter : combatManager.getCurAliveCharacters())
		{
			if (pCurCharacter->mCombatMovementManager.getCurTile() == pCurTile)
			{
				pTilesWithoutCharacters.erase(listOfTiles.begin() + countTile);
			}
		}
	}
	return pTilesWithoutCharacters;
}


std::string getCharacterChangesString(const CombatManager& combatManager, const std::vector<CombatCharacter>& preTickCharacters)
{
	std::string line = "";
	const std::vector<CombatCharacter*> pCurAliveCharacters = combatManager.getAllCharacters();
	for (int i = 0; i < (int)pCurAliveCharacters.size(); i++)
	{
		std::string curLine = "";
		const CombatCharacter* pCharacter = pCurAliveCharacters[i];
		const CombatCharacter& preTickCharacter = preTickCharacters[i];

		const int curHealth = pCharacter->getCurHealth();
		const int prevHealth = preTickCharacter.getCurHealth();
		if (pCharacter->isAlive() && preTickCharacter.isAlive())
		{
			
			const int curDefense = pCharacter->getCurDefense();
			const int prevDefense = preTickCharacter.getCurDefense();
			if (curHealth > prevHealth) // healed
			{
				curLine += pCharacter->mName + " healed " + std::to_string(curHealth - prevHealth) + " ";
			}
			else if (curHealth < prevHealth)
			{
				if (curDefense < prevDefense) // took damage and lost defense
				{
					curLine += pCharacter->mName + " lost " + std::to_string(prevDefense - curDefense) + " defense and took " + std::to_string(prevHealth - curHealth) + " damage";
				}
				else // just took damage
				{
					curLine += pCharacter->mName + " took " + std::to_string(prevHealth - curHealth) + " damage ";
				}
			}
			else if (curDefense < prevDefense) // lost defense but not health
			{
				curLine += pCharacter->mName + " lost " + std::to_string(prevDefense - curDefense) + " defense ";
			}
			else if (curDefense > prevDefense) // defended
			{
				curLine += pCharacter->mName + " gained " + std::to_string(curDefense - prevDefense) + " defense ";
			}

			const int prevHealthModifier = preTickCharacter.getCurHealthModifier();
			const int curHealthModifier = pCharacter->getCurHealthModifier();
			if (curHealthModifier < 0 && curHealthModifier != prevHealthModifier)
			{
				curLine += pCharacter->mName + "'s is healing " + std::to_string(curHealthModifier) + " each turn";
			}
			else if (curHealthModifier > 0 && curHealthModifier != prevHealthModifier)
			{
				curLine += pCharacter->mName + "'s is posioned " + std::to_string(curHealthModifier) + " each turn";
			}

			const int baseHealthCapacity = pCharacter->getBaseHealthCapacity();
			const int prevBaseHealthCapacity = preTickCharacter.getBaseHealthCapacity();
			const int curHealthCapacity = pCharacter->getCurHealthCapacity();
			const int prevCurHealthCapacity = preTickCharacter.getBaseHealthCapacity();
			if (baseHealthCapacity < prevBaseHealthCapacity)
			{
				curLine += pCharacter->mName + "'s total health capacity permanently dropped to " + std::to_string(baseHealthCapacity) + " ";
			}
			else if (baseHealthCapacity > prevBaseHealthCapacity)
			{
				curLine += pCharacter->mName + "'s total health capacity permanently increased to " + std::to_string(baseHealthCapacity) + " ";
			}
			else if (curHealthCapacity < prevCurHealthCapacity)
			{
				curLine += pCharacter->mName + "'s total health capacity dropped to " + std::to_string(curHealthCapacity) + " ";
			}
			else if (curHealthCapacity > prevCurHealthCapacity)
			{
				curLine += pCharacter->mName + "'s total health capacity increased to " + std::to_string(curHealthCapacity) + " ";
			}

			const int baseDefenseCapacity = pCharacter->getBaseDefenseCapacity();
			const int prevBaseDefenseCapacity = preTickCharacter.getBaseDefenseCapacity();
			const int curDefenseCapacity = pCharacter->getCurDefenseCapacity();
			const int prevDefenseCapacity = preTickCharacter.getCurDefenseCapacity();
			if (baseDefenseCapacity < prevBaseDefenseCapacity)
			{
				curLine += pCharacter->mName + "'s total defense capacity permanently dropped to " + std::to_string(baseDefenseCapacity) + " ";
			}
			else if (baseDefenseCapacity > prevBaseDefenseCapacity)
			{
				curLine += pCharacter->mName + "'s total defense capacity permanently increased to " + std::to_string(baseDefenseCapacity) + " ";
			}
			else if (curDefenseCapacity < prevDefenseCapacity)
			{
				curLine += pCharacter->mName + "'s total defense capacity dropped to " + std::to_string(curDefenseCapacity) + " ";
			}
			else if (curDefenseCapacity > prevDefenseCapacity)
			{
				curLine += pCharacter->mName + "'s total defense capacity increased to " + std::to_string(curDefenseCapacity) + " ";
			}

			const int baseDamage = pCharacter->getBaseDamage();
			const int prevBaseDamage = preTickCharacter.getBaseDamage();
			const int curDamage = pCharacter->getCurDamage();
			const int prevCurDamage = preTickCharacter.getCurDamage();
			if (baseDamage < prevBaseDamage)
			{
				curLine += pCharacter->mName + "'s total attack damage permanently dropped to " + std::to_string(baseDamage) + " ";
			}
			else if (baseDamage > prevBaseDamage)
			{
				curLine += pCharacter->mName + "'s total attack damage permanently increased to " + std::to_string(baseDamage) + " ";
			}
			else if (curDamage < prevCurDamage)
			{
				curLine += pCharacter->mName + "'s total attack damage dropped to " + std::to_string(curDamage) + " ";
			}
			else if (curDamage > prevCurDamage)
			{
				curLine += pCharacter->mName + "'s total attack damage increased to " + std::to_string(curDamage) + " ";
			}

			const int stuns = pCharacter->getStuns();
			const int prevStuns = preTickCharacter.getStuns();
			if (stuns > 0 && prevStuns == 0)
			{
				curLine += pCharacter->mName + " lost " + std::to_string(stuns) + (stuns == 1 ? " turn " : " turns ");
			}

		}
		else if (pCharacter->isAlive() && !preTickCharacter.isAlive())
		{
			curLine += pCharacter->mName + " spawned with " + std::to_string(curHealth);
		}
		else if (!pCharacter->isAlive() && preTickCharacter.isAlive())
		{
			curLine += pCharacter->mName + " took " + std::to_string(prevHealth - curHealth) + " damage and died";
		}

		if (curLine != "")
		{
			if (line != "") 
			{
				line += ". ";
			}
			line += curLine;
		}
	}
	return line;
}


void setUpForBufferState(CombatManager& combatManager, MiniGameStateData& data)
{
	combatManager.postTick();
	const int oldIndex = data.getCharacterIndex();
	int index = -1;
	CombatCharacter* pNextCharacter = combatManager.returnNextAliveCharacter(*data.getCharacter(), index);
	data.setCharacter(pNextCharacter, index);
	if (index < oldIndex)
	{
		// wrapped back around to the start, ended a round
		combatManager.endRound();
	}

	data.mPostBufferGameState	= getPostBufferState(*pNextCharacter);
	data.mNextMiniGameState		= EMiniGameState_BUFFER;
	data.mvpTilesToAttack.clear();
	data.mTicks = 0;
}

EMiniGameState getPostBufferState(const CombatCharacter& character)
{
	if (character.getStuns() > 0)
	{
		return EMiniGameState_CHARACTER_STUNNED;
	}
	switch (character.mType)
	{
	case ECombatCharacterType_PLAYER:
		return EMiniGameState_PLAYER_WAIT_FOR_MOVE_INPUT;
	case ECombatCharacterType_ENEMY:
		return EMiniGameState_ENEMY_MOVE_CHARACTER;
	default:
		SDL_assert(false);
		return EMiniGameState_INVALID;
	}
}


bool buildNextLevel(const MiniGameWorldData& worldData, const LevelData& nextLevelData) { return (!worldData.onLastStage() or worldData.onLastStage() and (nextLevelData.mType == ELevelType_MINI_GAME) or SettingsManager::miniGameRushMode); }