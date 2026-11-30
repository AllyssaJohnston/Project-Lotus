#include "miniGameState.h"
#include "settingsManager.h"

MiniGameState::MiniGameState(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager)
		: mKeyboardData(keyboardData), mData(data), mWorldData(worldData), mMouseObjects(mouseObjects), mLevelManager(levelManager), mDerageManager(worldData) {}

void MiniGameState::start()
{
	setCombinedPlayerVisionTiles();
}

void MiniGameState::tick()
{
	mCurTicksBeforeFocalInput = std::max(mCurTicksBeforeFocalInput - 1, 0);
}

void MiniGameState::resetState()
{
	setCombinedPlayerVisionTiles();
}

void MiniGameState::useInput(const EMiniGameState curStateEnum, const ScreenObject& screenObject) 
{	
	if (curStateEnum == EMiniGameState_PLAYER_WAIT_FOR_MOVE_INPUT or curStateEnum == EMiniGameState_PLAYER_WAIT_FOR_ATTACK_TILE_INPUT)
	{
		highlightTile(mMouseObjects.mpMouseTile);
		if (mKeyboardData.mKeyState[int(EKeyboardInput_MOUSE_LEFT)])
		{
			selectTile(mMouseObjects.mpMouseTile);
		}
	}
	if		((( (mKeyboardData.mKeyState[int(EKeyboardInput_A)]		&& mKeyboardData.mKeyStateRepeat[int(EKeyboardInput_A)]		>= 2)
			|| (mKeyboardData.mKeyState[int(EKeyboardInput_LEFT)]	&& mKeyboardData.mKeyStateRepeat[int(EKeyboardInput_LEFT)]	>= 2)) 
			&& mCurTicksBeforeFocalInput == 0) // key held
			|| (mKeyboardData.mKeyState[int(EKeyboardInput_A)]		&& !mKeyboardData.mLastFrameKeyState[int(EKeyboardInput_A)])
			|| (mKeyboardData.mKeyState[int(EKeyboardInput_LEFT)]	&& !mKeyboardData.mLastFrameKeyState[int(EKeyboardInput_LEFT)])) // key tapped
	{
		mCurTicksBeforeFocalInput = mTicksBeforeFocalInput;
		rotateFocalCharacter(EDirection_LEFT);
	}
	else if ((((mKeyboardData.mKeyState[int(EKeyboardInput_D)]		&& mKeyboardData.mKeyStateRepeat[int(EKeyboardInput_D)]		>= 2)
			|| (mKeyboardData.mKeyState[int(EKeyboardInput_RIGHT)]	&& mKeyboardData.mKeyStateRepeat[int(EKeyboardInput_RIGHT)] >= 2))
			&& mCurTicksBeforeFocalInput == 0) // key held
			|| (mKeyboardData.mKeyState[int(EKeyboardInput_D)]		&& !mKeyboardData.mLastFrameKeyState[int(EKeyboardInput_D)])
			|| (mKeyboardData.mKeyState[int(EKeyboardInput_RIGHT)]	&& !mKeyboardData.mLastFrameKeyState[int(EKeyboardInput_RIGHT)])) // key tapped
	{
		mCurTicksBeforeFocalInput = mTicksBeforeFocalInput;
		rotateFocalCharacter(EDirection_RIGHT);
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
	Grid& grid = mWorldData.getStage()->mGrid;
	CombatManager& combatManager = mWorldData.getStage()->mCombatManager;

	setCombinedPlayerVisionTiles();

	int oldIndex = mData.getCharacterIndex();
	int index = -1;
	CombatCharacter* pNextCharacter = combatManager.tickToNextAliveCharacter(*mData.getCharacter(), index); // used to update index
	if (index < oldIndex)
	{
		// wrapped back around to the start, ended a round
		for (CombatCharacter* pCharacter : combatManager.getCurAliveCharacters())
		{
			postTickCharacter(*pCharacter);
		}
		combatManager.endRound(mData.mvpCombinedCharacterVisionRangeTiles);
	}
	combatManager.postTick(mData.mvpCombinedCharacterVisionRangeTiles);
	if (!pNextCharacter->isAlive())
	{
		pNextCharacter = combatManager.tickToNextAliveCharacter(*mData.getCharacter(), index);
	}
	mData.setCharacter(pNextCharacter, index);	
	updateChunksSeen(*pNextCharacter, grid);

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
	else if (mDerageManager.shouldDerage(character))
	{
		rage = -1;
	}
	character.postTickRound(rage);
}

void MiniGameState::setCombinedPlayerVisionTiles()
{
	Grid& grid = mWorldData.getStage()->mGrid;
	CombatManager& combatManager = mWorldData.getStage()->mCombatManager;
	std::set<Tile*> combinedCharacterVisionRangeTiles{};
	for (CombatCharacter* pCharacter : combatManager.getCurAlivePlayers())
	{
		std::vector<Tile*> vpTiles = grid.getPatternTiles(*pCharacter->mCombatMovementManager.getCurTile(), pCharacter->mCombatMovementManager.mVisionPattern, EDirection_ALL);
		combinedCharacterVisionRangeTiles.insert(vpTiles.begin(), vpTiles.end());
		combinedCharacterVisionRangeTiles.insert(pCharacter->mCombatMovementManager.getCurTile());
	}
	mData.mvpCombinedCharacterVisionRangeTiles.clear();
	mData.mvpCombinedCharacterVisionRangeTiles.assign(combinedCharacterVisionRangeTiles.begin(), combinedCharacterVisionRangeTiles.end());
}

void MiniGameState::switchFocalCharacter(CombatCharacter* pCharacter)
{
	mData.mpFocalCharacter = pCharacter;
	changeGridFocalPoint(mWorldData.getStage()->mCombatManager, mWorldData.getStage()->mGrid, *pCharacter, mData.mvpCombinedCharacterVisionRangeTiles);
}

void MiniGameState::rotateFocalCharacter(EDirection direction)
{
	if (mData.mpFocalCharacter == nullptr)
	{
		mData.mpFocalCharacter = mData.getCharacter();
		SDL_assert(mData.getCharacter() != nullptr);
		if (mData.getCharacter() == nullptr)
		{
			return;
		}
	}
	CombatCharacter* pCharacter = nullptr;
	switch (direction)
	{
	case EDirection_LEFT:
		pCharacter = mWorldData.getStage()->mCombatManager.returnPrevAliveCharacter(*mData.mpFocalCharacter);
		break;
	case EDirection_RIGHT:
		pCharacter = mWorldData.getStage()->mCombatManager.returnNextAliveCharacter(*mData.mpFocalCharacter);
		break;
	default:
		SDL_assert(false);
		break;
	}
	switchFocalCharacter(pCharacter);
}