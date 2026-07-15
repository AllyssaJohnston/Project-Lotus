#include "miniGameState.h"
#include "settingsManager.h"

MiniGameState::MiniGameState(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, LevelManager& levelManager) 
		: mKeyboardData(keyboardData), mData(data), mWorldData(worldData), mLevelManager(levelManager){}

void MiniGameState::useInput(const EMiniGameState curStateEnum, const ScreenObject& screenObject) 
{
	if (mKeyboardData.mKeyState[int(SettingsManager::skipLevel)] && !mKeyboardData.mLastFrameKeyState[int(SettingsManager::skipLevel)])
	{
		std::cout << "skip level" << std::endl;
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
	mData.getCharacter()->mCombatMovementManager.setMoveTiles();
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

void MiniGamePlayerWaitForAttackOptionInput::postTick(Attack& attack)
{
	mData.mpCurAttack = &attack;
	switch (attack.mNumTilesToAttack)
	{
	case ECombatNumTilesToAttack_ALL:
		mData.mCurAttackDirection = EDirection_ALL;
		mData.mNextMiniGameState = EMiniGameState_PLAYER_COMPLETE_ACTION_ATTACK;
		break;
	case ECombatNumTilesToAttack_DIRECTION:
		mData.mNextMiniGameState = EMiniGameState_PLAYER_WAIT_FOR_ATTACK_DIRECTION_INPUT;
		break;
	case ECombatNumTilesToAttack_ONE:
		if (attack.mType == ECombatActionGridPattern_WHOLE_GRID)
		{
			mData.mNextMiniGameState = EMiniGameState_PLAYER_WAIT_FOR_ATTACK_CHARACTER_INPUT;
			mData.mTargetCharacterType = mData.mpCurAttack->mAttackTargetType;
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
		if (mData.mpCurAttack->mType == ECombatActionGridPattern_WHOLE_GRID)
		{
			vpTilesToAttack = grid.getAllTiles();
		}
		else if (mData.mvpTilesToAttack.size() > 0)
		{
			vpTilesToAttack = mData.mvpTilesToAttack;
		}
		else
		{
			const std::vector <TileCoords> vTileCoords = returnTileCoords(*mData.getCharacter()->mCombatMovementManager.getCurTile(), mData.mpCurAttack->mType, mData.mpCurAttack->mNum, mData.mpCurAttack->mOut, mData.mCurAttackDirection);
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
	MiniGameStage*			pCurStage		= mWorldData.getStage();
	const Grid&				grid			= pCurStage->mGrid;
	const CombatManager&	combatManager	= pCurStage->mCombatManager;
	CombatCharacter&		curEnemy		= *mData.getCharacter();
	mData.mTicks = 0;

	// get all tiles that enemy can actually move to
	std::vector <Tile*> vpAllPossibleMoveTiles = getPlayableTiles(curEnemy, grid, combatManager);

	switch (curEnemy.mCombatMovementManager.getCurAttackBehavior())
	{
	case EAttackBehavior_AGGRESSIVE_MELEE:	aggressiveMeleeMove(vpAllPossibleMoveTiles);	break;
	case EAttackBehavior_AGGRESSIVE_RANGED:	aggressiveRangedMove(vpAllPossibleMoveTiles);	break;
	case EAttackBehavior_DEFENSIVE_MELEE:	defensiveMeleeMove(vpAllPossibleMoveTiles);		break;
	case EAttackBehavior_DEFENSIVE_RANGED:	defensiveRangedMove(vpAllPossibleMoveTiles);	break;
	case EAttackBehavior_SUPPORTIVE:		supportiveMove(vpAllPossibleMoveTiles);	break;
	default:	
		SDL_assert(false);
		break;
	}

	if (mData.mpTileToMoveTo == nullptr)
	{
		SDL_assert(false);
	}
}

void MiniGameEnemyMoveCharacter::aggressiveMeleeMove(std::vector <Tile*>& vpAllPossibleMoveTiles)
{
	const Grid& grid = mWorldData.getStage()->mGrid;
	const CombatManager& combatManager = mWorldData.getStage()->mCombatManager;
	mData.mpTileToMoveTo = getMostAggressiveTile(vpAllPossibleMoveTiles, combatManager, grid, *mData.getCharacter(), true);
}

void MiniGameEnemyMoveCharacter::aggressiveRangedMove(std::vector <Tile*>& vpAllPossibleMoveTiles)
{
	const Grid& grid = mWorldData.getStage()->mGrid;
	const CombatManager& combatManager = mWorldData.getStage()->mCombatManager;
	mData.mpTileToMoveTo = getMostAggressiveTile(vpAllPossibleMoveTiles, combatManager, grid, *mData.getCharacter(), false);
}

void MiniGameEnemyMoveCharacter::defensiveMeleeMove(std::vector <Tile*>& vpAllPossibleMoveTiles)
{
	const Grid& grid = mWorldData.getStage()->mGrid;
	const CombatManager& combatManager = mWorldData.getStage()->mCombatManager;
	mData.mpTileToMoveTo = getMostDefensiveTile(vpAllPossibleMoveTiles, combatManager, grid, *mData.getCharacter(), true);
}

void MiniGameEnemyMoveCharacter::defensiveRangedMove(std::vector <Tile*>& vpAllPossibleMoveTiles)
{
	const Grid& grid = mWorldData.getStage()->mGrid;
	const CombatManager& combatManager = mWorldData.getStage()->mCombatManager;
	mData.mpTileToMoveTo = getMostDefensiveTile(vpAllPossibleMoveTiles, combatManager, grid, *mData.getCharacter(), false);
}

void MiniGameEnemyMoveCharacter::pactPacticsMove(std::vector <Tile*>& vpAllPossibleMoveTiles) 
{ 
	const Grid& grid = mWorldData.getStage()->mGrid;
	const CombatManager& combatManager = mWorldData.getStage()->mCombatManager;
	mData.mpTileToMoveTo = getPactTacticsTile(vpAllPossibleMoveTiles, combatManager, grid, *mData.getCharacter());
}

void MiniGameEnemyMoveCharacter::supportiveMove(std::vector <Tile*>& vpAllPossibleMoveTiles) 
{
	const Grid& grid = mWorldData.getStage()->mGrid;
	const CombatManager& combatManager = mWorldData.getStage()->mCombatManager;
	mData.mpTileToMoveTo = getMostSupportiveTile(vpAllPossibleMoveTiles, combatManager, grid, *mData.getCharacter());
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
	switch (mData.getCharacter()->mCombatMovementManager.getCurAttackBehavior())
	{
	case EAttackBehavior_AGGRESSIVE_MELEE:
	case EAttackBehavior_AGGRESSIVE_RANGED:
		planAggressiveAction();
		break;
	case EAttackBehavior_DEFENSIVE_MELEE:
	case EAttackBehavior_DEFENSIVE_RANGED:
		planDefensiveAction();
		break;
	case EAttackBehavior_PACT_TACTICS:
	case EAttackBehavior_SUPPORTIVE:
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
	Attack* pBestAttack					= nullptr;
	std::vector<Tile*> vpBestTilesToAttack;
	float maxDamageOutput	= -1.0f;
	EDirection attackDir	= EDirection_NONE;

	// figure out if enemy can attack any characters
	// choose the attack with the highest damage output
	for (Attack& attack : mData.getCharacter()->mCombatMovementManager.getAttacks())
	{
		if (!attack.canUse())
		{
			continue;
		}
		Tile* pTile = nullptr;
		std::vector <Tile*> vpTilesToAttackWithCharacters;
		EDirection curBestDirection = EDirection_INVALID;
		
		switch (attack.mNumTilesToAttack)
		{
		case ECombatNumTilesToAttack_ALL:
			curBestDirection = EDirection_ALL;
			vpTilesToAttackWithCharacters = returnTilesFromAttackWithPlayersOnThem(combatManager, grid, mData.getCharacter()->mCombatMovementManager.getCurTile(), attack, EDirection_ALL);
			break;
		case ECombatNumTilesToAttack_DIRECTION:
			for (int i = 0; i < 4; i++)
			{
				const std::vector <Tile*> vpCurDirectionalTilesToAttackWithCharacters = returnTilesFromAttackWithPlayersOnThem(combatManager, grid, mData.getCharacter()->mCombatMovementManager.getCurTile(), attack, (EDirection)i);
				if (vpCurDirectionalTilesToAttackWithCharacters.size() > vpTilesToAttackWithCharacters.size())
				{
					vpTilesToAttackWithCharacters = vpCurDirectionalTilesToAttackWithCharacters;
					curBestDirection = (EDirection)i;
				}
			}
			break;
		case ECombatNumTilesToAttack_ONE:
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
		if (damageOutput > maxDamageOutput && ((int)vpTilesToAttackWithCharacters.size() != 0) && !(attack.mCategory == ECombatAttackCategoryType_ATTACK && ((int)damageOutput) == 0))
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
	Attack* pBestAttack = nullptr;
	std::vector<Tile*> vpBestTilesToAttack;
	EDirection attackDir = EDirection_NONE;
	float maxDamageOutput = 0.0f;
	// figure out if enemy can attack any characters
	// choose the attack with the highest damage output
	for (Attack& attack : mData.getCharacter()->mCombatMovementManager.getAttacks())
	{
		if (!attack.canUse())
		{
			continue;
		}
		Tile* pTile = nullptr;
		std::vector <Tile*> vpTilesToAttackWithCharacters;
		EDirection curBestDirection = EDirection_INVALID;

		switch (attack.mNumTilesToAttack)
		{
		case ECombatNumTilesToAttack_ALL:
			curBestDirection = EDirection_ALL;
			vpTilesToAttackWithCharacters = returnTilesFromSupportiveAttack(combatManager, grid, mData.getCharacter()->mCombatMovementManager.getCurTile(), attack, EDirection_ALL);
			break;
		case ECombatNumTilesToAttack_DIRECTION:
			for (int i = 0; i < 4; i++)
			{
				const std::vector <Tile*> vpCurDirectionalTilesToAttackWithCharacters = returnTilesFromSupportiveAttack(combatManager, grid, mData.getCharacter()->mCombatMovementManager.getCurTile(), attack, (EDirection)i);
				if (vpCurDirectionalTilesToAttackWithCharacters.size() > vpTilesToAttackWithCharacters.size())
				{
					vpTilesToAttackWithCharacters = vpCurDirectionalTilesToAttackWithCharacters;
					curBestDirection = (EDirection)i;
				}
			}
			break;
		case ECombatNumTilesToAttack_ONE:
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
		if (damageOutput > maxDamageOutput && ((int)vpTilesToAttackWithCharacters.size() != 0) && !(attack.mCategory == ECombatAttackCategoryType_ATTACK && ((int)damageOutput) == 0))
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
		for (const Attack& attack : pCharacter->mCombatMovementManager.getAttacks())
		{
			if (attack.mCurCooldown != 0 || !characterTypeFit(attack.mAttackTargetType, attack.mAttackTargetAlive, ECombatCharacterType_ENEMY, true))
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
		// TODO, make support separate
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
	mData.getCharacter()->mCombatMovementManager.cycleAttackBehavior();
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