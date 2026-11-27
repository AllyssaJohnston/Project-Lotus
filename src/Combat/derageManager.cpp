#include "derageManager.h"

DerageManager::DerageManager(const MiniGameWorldData& worldData) : mWorldData(worldData) { ; }


bool DerageManager::shouldDerage(const CombatCharacter& character)
{
	if (character.mType != ECombatCharacterType_ENEMY)
	{
		return false;
	}

	switch (character.mCombatMovementManager.getLastActionBehavior())
	{
	case EActionBehavior_AGGRESSIVE_MELEE:		return !didPlayerAttack(character) || !playersInVisionRange(character);
	case EActionBehavior_AGGRESSIVE_RANGED:		return !didPlayerAttack(character) || canMoveAwayFromPlayers(character);
	case EActionBehavior_DEFENSIVE_MELEE:		return closeToEnemy(character) || !playersInVisionRange(character);
	case EActionBehavior_DEFENSIVE_RANGED:		return closeToEnemy(character) || canMoveAwayFromPlayers(character);
	case EActionBehavior_PACT_TACTICS:			return closeToEnemy(character) || !arePlayersClose(character);
	case EActionBehavior_SUPPORTIVE:			return canSeeEnemy(character) || canMoveAwayFromPlayers(character);
	case EActionBehavior_CURIOUS:				return playersInVisionRange(character) || didPlayerAttack(character);
	case EActionBehavior_LONER:					return !canSeeEnemy(character) || !didPlayerAttack(character);
	case EActionBehavior_INVALID:
	default:
		SDL_assert(false);
		return false;
	}
}

bool DerageManager::didPlayerAttack(const CombatCharacter& character)
{
	// if no player attacked
	for (CombatCharacter* pPlayer : mWorldData.getStage()->mCombatManager.getCurAlivePlayers())
	{
		if (pPlayer->didAttack())
		{
			return true;
		}
	}
	return false;
}

bool DerageManager::canSeeEnemy(const CombatCharacter& character)
{
	// return true if all players within vision range are close to each other
	for (const CombatCharacter* pCurEnemy : mWorldData.getStage()->mCombatManager.getCurAliveEnemies())
	{
		if (pCurEnemy == &character)
		{
			continue;
		}
		if (mWorldData.getStage()->mGrid.withinPattern(*character.mCombatMovementManager.getCurTile(), *pCurEnemy->mCombatMovementManager.getCurTile(), character.mCombatMovementManager.mVisionPattern, EDirection_ALL))
		{
			return true;
		}
	}
	return false;
}

bool DerageManager::closeToEnemy(const CombatCharacter& character)
{
	// if close to another enemy
	for (CombatCharacter* pEnemy : mWorldData.getStage()->mCombatManager.getCurAliveEnemies())
	{
		if (pEnemy == &character)
		{
			continue;
		}
		if (getDistanceBetweenTiles(*character.mCombatMovementManager.getCurTile(), *pEnemy->mCombatMovementManager.getCurTile()) <= mEnemiesClose)
		{
			return true;
		}
	}
	return false;
}

bool DerageManager::playersInVisionRange(const CombatCharacter& character)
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

bool DerageManager::canMoveAwayFromPlayers(const CombatCharacter& character)
{
	// check all movement tiles
	// return true if a tile moves away from all players

	// get current distance closest player
	float closestDistanceFromPlayer = FLT_MAX;
	for (const CombatCharacter* pCurCharacter : mWorldData.getStage()->mCombatManager.getCurAlivePlayers())
	{
		if (pCurCharacter == &character)
		{
			continue;
		}
		const Tile& playerTile = *pCurCharacter->mCombatMovementManager.getCurTile();
		const float curDistanceFromPlayer = getDistanceBetweenTiles(*character.mCombatMovementManager.getCurTile(), playerTile);
		closestDistanceFromPlayer = std::min(closestDistanceFromPlayer, curDistanceFromPlayer);
	}


	for (const Tile* pMoveTile : mWorldData.getStage()->mGrid.getPatternTiles(*character.mCombatMovementManager.getCurTile(), character.mCombatMovementManager.mMovePattern, EDirection_ALL))
	{
		bool furtherFromPlayer = true;
		for (const CombatCharacter* pCurCharacter : mWorldData.getStage()->mCombatManager.getCurAlivePlayers())
		{
			if (pCurCharacter == &character)
			{
				continue;
			}
			const Tile& playerTile = *pCurCharacter->mCombatMovementManager.getCurTile();
			const float curDistanceFromPlayer = getDistanceBetweenTiles(*pMoveTile, playerTile);
			if (curDistanceFromPlayer <= closestDistanceFromPlayer)
			{
				furtherFromPlayer = false;
				break;
			}
		}
		if (furtherFromPlayer)
		{
			return true;
		}
	}
	return false;
}

bool DerageManager::shouldDeragePackTacticsCharacter(const CombatCharacter& character)
{
	// return true if players are far from each other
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

bool DerageManager::arePlayersClose(const CombatCharacter& character)
{
	// return true if all players within vision range are close to each other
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
					if (getDistanceBetweenTiles(characterTile, otherCharacterTile) > mPlayersClose)
					{
						return false;
					}
				}
			}
		}
	}
	return true;
}