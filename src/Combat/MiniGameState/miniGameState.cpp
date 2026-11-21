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
	else if (character.didFriendDied())
	{
		rage = 1;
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