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


std::vector <Tile*> getPlayableMoveTiles(const CombatCharacter& curCharacter, const Grid& grid, const CombatManager& combatManager)
{
	const CombatMovementManager& movementManager = curCharacter.mCombatMovementManager;
	std::vector <Tile*> vpAllPossibleMoveTiles;
	for (Tile* pMoveTile : grid.getPatternTiles(*movementManager.getCurTile(), movementManager.getMovePattern(), EDirection_ALL))
	{
		if (isPlayableTile(*pMoveTile) && !combatManager.isCharacterOnTile(*pMoveTile))
		{
			vpAllPossibleMoveTiles.push_back(pMoveTile);
		}
	}
	return vpAllPossibleMoveTiles;
}

std::vector <Tile*> returnTilesFromActionWithCharactersOnThem(const CombatManager& combatManager, const Grid& grid, const Tile& refTile, const Action& curAction, EDirection direction)
{
	std::vector <Tile*> vpTilesWithCharacters;
	if (!curAction.canUse())
	{
		return vpTilesWithCharacters;
	}

	if (curAction.mPattern.mPatternType == ECombatActionGridPattern_WHOLE_GRID)
	{
		// just return the tiles with correct character type
		for (const CombatCharacter* pCurCharacterToTest : combatManager.getCurAliveCharacters())
		{
			if (pCurCharacterToTest->mType == curAction.mActionTargetType)
			{
				vpTilesWithCharacters.push_back(pCurCharacterToTest->mCombatMovementManager.getCurTile());
			}
		}
	}
	else
	{
		std::vector<Tile*> vpActionTiles = grid.getPatternTiles(refTile, curAction.mPattern, direction);
		for (const CombatCharacter* pCurCharacterToTest : combatManager.getCurAliveCharacters())
		{
			if (pCurCharacterToTest->mType == curAction.mActionTargetType && std::find(vpActionTiles.begin(), vpActionTiles.end(), pCurCharacterToTest->mCombatMovementManager.getCurTile()) != vpActionTiles.end())
			{
				vpTilesWithCharacters.push_back(pCurCharacterToTest->mCombatMovementManager.getCurTile());
			}
		}
	}
	return vpTilesWithCharacters;
}

Tile* returnTileFromAttackWithLowestHealthPlayer(const CombatManager& combatManager, const Grid& grid, const Tile& refTile, const Action& curAction, const EDirection direction)
{
	if (!curAction.canUse())
	{
		return nullptr;
	}

	// get lowest health player in range of action tiles
	std::vector<CombatCharacter*> vpPlayersByHealth = combatManager.getCurAlivePlayers();
	std::sort(vpPlayersByHealth.begin(), vpPlayersByHealth.end(), SortCharacterByHealth());
	if (curAction.mPattern.mPatternType == ECombatActionGridPattern_WHOLE_GRID)
	{
		return (vpPlayersByHealth.size() > 0) ? vpPlayersByHealth[0]->mCombatMovementManager.getCurTile() : nullptr;
	}
	std::vector<Tile*> vpActionTiles = grid.getPatternTiles(refTile, curAction.mPattern, direction);
	for (CombatCharacter* pCurPlayerToTest : vpPlayersByHealth)
	{
		if (pCurPlayerToTest->mType == curAction.mActionTargetType && std::find(vpActionTiles.begin(), vpActionTiles.end(), pCurPlayerToTest->mCombatMovementManager.getCurTile()) != vpActionTiles.end())
		{
			return pCurPlayerToTest->mCombatMovementManager.getCurTile();
		}
	}
	return nullptr;
}

CombatCharacter* getClosestCharacterType(const CombatManager& combatManager, const Tile& refTile, const ECombatCharacterType characterType, float& outDist)
{
	outDist = FLT_MAX;
	CombatCharacter* pTarget = nullptr;
	for (CombatCharacter* pPotentialTarget : characterType == ECombatCharacterType_PLAYER ? combatManager.getCurAlivePlayers() : combatManager.getCurAliveEnemies())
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
				if (attack.mCurCooldown == 0 && characterTypeFit(attack.mActionTargetType, attack.mActionTargetAlive, curCharacter.mType, true) && attack.mDamagePercent > 0 &&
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
			curLine += pCharacter->mName + " spawned with " + std::to_string(curHealth) + " health";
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

std::string getCharacterChangesString2(const CombatManager& combatManager)
{
	std::string line = "";
	for (CombatCharacter* pCharacter : combatManager.getAllCharacters())
	{
		std::string curLine = "";
		const CharacterSnapshot characterSnapshot = pCharacter->getSnapshot();

		const int healthChange = characterSnapshot.mHealthChange;
		if (!characterSnapshot.mSpawned && !characterSnapshot.mDied)
		{
			const int defenseChange = characterSnapshot.mDefenseChange;
			if (healthChange > 0) // healed
			{
				curLine += pCharacter->mName + " healed " + std::to_string(healthChange) + " ";
			}
			else if (healthChange < 0)
			{
				if (defenseChange < 0) // took damage and lost defense
				{
					curLine += pCharacter->mName + " lost " + std::to_string(std::abs(defenseChange)) + " defense and took " + std::to_string(std::abs(healthChange)) + " damage";
				}
				else // just took damage
				{
					curLine += pCharacter->mName + " took " + std::to_string(std::abs(healthChange)) + " damage ";
				}
			}
			else if (defenseChange < 0) // lost defense but not health
			{
				curLine += pCharacter->mName + " lost " + std::to_string(std::abs(defenseChange)) + " defense ";
			}
			else if (defenseChange > 0) // defended
			{
				curLine += pCharacter->mName + " gained " + std::to_string(defenseChange) + " defense ";
			}

			if (characterSnapshot.didHealthModifierChange())
			{
				const int healthModifier = pCharacter->getCurHealthModifier();
				if (healthModifier < 0)
				{
					curLine += pCharacter->mName + "'s is healing " + std::to_string(healthModifier) + " each turn";
				}
				else if (healthModifier > 0)
				{
					curLine += pCharacter->mName + "'s is posioned " + std::to_string(std::abs(healthModifier)) + " each turn";
				}
			}
			
			const int baseHealthCapacityChange = characterSnapshot.mBaseHealthCapacityChange;
			if (baseHealthCapacityChange < 0)
			{
				curLine += pCharacter->mName + "'s total health capacity permanently dropped to " + std::to_string(pCharacter->getBaseHealthCapacity()) + " ";
			}
			else if (baseHealthCapacityChange > 0)
			{
				curLine += pCharacter->mName + "'s total health capacity permanently increased to " + std::to_string(pCharacter->getBaseHealthCapacity()) + " ";
			}
			if (characterSnapshot.didHealthCapacityModifierChange())
			{
				const int curHealthCapacityChange = characterSnapshot.getHealthCapacityModifierChange(pCharacter->getBaseHealthCapacity() + baseHealthCapacityChange);
				if (curHealthCapacityChange < 0)
				{
					curLine += pCharacter->mName + "'s total health capacity dropped to " + std::to_string(pCharacter->getCurHealthCapacity()) + " ";
				}
				else if (curHealthCapacityChange > 0)
				{
					curLine += pCharacter->mName + "'s total health capacity increased to " + std::to_string(pCharacter->getCurHealthCapacity()) + " ";
				}
			}
			

			const int baseDefenseCapacityChange = characterSnapshot.mBaseDefenseCapacityChange;
			if (baseDefenseCapacityChange < 0)
			{
				curLine += pCharacter->mName + "'s total defense capacity permanently dropped to " + std::to_string(pCharacter->getBaseDefenseCapacity()) + " ";
			}
			else if (baseDefenseCapacityChange > 0)
			{
				curLine += pCharacter->mName + "'s total defense capacity permanently increased to " + std::to_string(pCharacter->getBaseDefenseCapacity()) + " ";
			}
			if (characterSnapshot.didDefenseCapacityModifierChange())
			{
				const int curDefenseCapacityChange = characterSnapshot.getDefenseCapacityModifierChange(pCharacter->getBaseDefenseCapacity() + baseDefenseCapacityChange);
				if (curDefenseCapacityChange < 0)
				{
					curLine += pCharacter->mName + "'s total defense capacity dropped to " + std::to_string(pCharacter->getCurDefenseCapacity()) + " ";
				}
				else if (curDefenseCapacityChange > 0)
				{
					curLine += pCharacter->mName + "'s total defense capacity increased to " + std::to_string(pCharacter->getCurDefenseCapacity()) + " ";
				}
			}
			
			const int baseDamageChange = characterSnapshot.mBaseAttackDamageChange;
			if (baseDamageChange < 0)
			{
				curLine += pCharacter->mName + "'s total attack damage permanently dropped to " + std::to_string(pCharacter->getBaseDamage()) + " ";
			}
			else if (baseDamageChange > 0)
			{
				curLine += pCharacter->mName + "'s total attack damage permanently increased to " + std::to_string(pCharacter->getBaseDamage()) + " ";
			}
			if (characterSnapshot.didAttackDamageModifierChange())
			{
				const int curDamageChange = characterSnapshot.getAttackDamageModifierChange(pCharacter->getBaseDamage() + baseDamageChange);
				if (curDamageChange < 0)
				{
					curLine += pCharacter->mName + "'s total attack damage dropped to " + std::to_string(pCharacter->getCurDamage()) + " ";
				}
				else if (curDamageChange > 0)
				{
					curLine += pCharacter->mName + "'s total attack damage increased to " + std::to_string(pCharacter->getCurDamage()) + " ";
				}
			}

			const int stunChange = characterSnapshot.mStunChange;
			if (stunChange > 0)
			{
				curLine += pCharacter->mName + " lost " + std::to_string(stunChange) + (stunChange == 1 ? " turn " : " turns ");
			}
		}
		else if (characterSnapshot.mSpawned && combatManager.getRoundNum() > 0)
		{
			curLine += pCharacter->mName + " spawned with " + std::to_string(pCharacter->getCurHealth()) + " health";
		}
		else if (characterSnapshot.mDied)
		{
			curLine += pCharacter->mName + " took " + std::to_string(std::abs(characterSnapshot.mHealthChange)) + " damage and died";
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