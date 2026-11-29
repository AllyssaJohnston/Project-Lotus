#include "miniGameState.h"
#include "settingsManager.h"

MiniGameState::MiniGameState(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager)
		: mKeyboardData(keyboardData), mData(data), mWorldData(worldData), mMouseObjects(mouseObjects), mLevelManager(levelManager), mDerageManager(worldData) {}

void MiniGameState::preTick()
{
	setCombinedPlayerVisionTiles();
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
	// switch characters
	int oldIndex = mData.getCharacterIndex();
	int index = -1;
	CombatCharacter* pNextCharacter = combatManager.returnNextAliveCharacter(*mData.getCharacter(), index); // used to update index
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
		pNextCharacter = combatManager.returnNextAliveCharacter(*mData.getCharacter(), index);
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