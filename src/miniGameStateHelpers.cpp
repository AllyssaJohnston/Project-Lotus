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
				// better distance to move
				pBestTileToMoveTo = pMoveTile;
				minDistanceFromPlayer = curDistance;
			}
		}
	}
	if (pBestTileToMoveTo == nullptr)
	{
		// No tiles enemy can attack from
		// move closer to a player
		float minDistanceFromPlayer = melee ? FLT_MAX : 0;
		Tile* pCurTileToMoveTo = curEnemy.mCombatMovementManager.getCurTile();
		for (CombatCharacter* pCurCharacter : combatManager.getCurAlivePlayers())
		{
			for (Tile* pCurTile : vpAllPossibleMoveTiles)
			{
				const float distance = getDistanceBetweenTiles(*pCurTile, *pCurCharacter->mCombatMovementManager.getCurTile());
				if ((melee && distance < minDistanceFromPlayer) || (!melee && distance > minDistanceFromPlayer))
				{
					minDistanceFromPlayer = distance;
					pCurTileToMoveTo = pCurTile;
				}
			}
		}
		pBestTileToMoveTo = pCurTileToMoveTo;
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

std::string getActionBehaviorString(const EAttackBehavior attackBehavior)
{
	switch (attackBehavior)
	{
	case EAttackBehavior_AGGRESSIVE_MELEE:	return "aggressive melee";
	case EAttackBehavior_AGGRESSIVE_RANGED: return "aggressive ranged";
	case EAttackBehavior_DEFENSIVE_MELEE:	return "defensive melee";
	case EAttackBehavior_DEFENSIVE_RANGED:	return "defensive ranged";
	case EAttackBehavior_DODGE:				return "dodge";
	case EAttackBehavior_PACT_TACTICS:		return "pact tactics";
	case EAttackBehavior_SUPPORTIVE:		return "supportive";
	case EAttackBehavior_INVALID:
	default:
		return "unknown";
	}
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