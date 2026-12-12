#include "miniGameStatePlayerWaitForMoveInput.h"

MiniGamePlayerWaitForMoveInput::MiniGamePlayerWaitForMoveInput(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager) : MiniGameState(keyboardData, data, worldData, mouseObjects, levelManager) { ; }

void MiniGamePlayerWaitForMoveInput::selectTile(Tile* pTile)
{
	if (pTile != nullptr && isPlayableTile(*pTile))
	{
		pTile->setMode(ECombatTileMode_SELECTED);
		moveToTile(*pTile);
	}
	pTile = nullptr;
}

void MiniGamePlayerWaitForMoveInput::moveToTile(Tile& givenTile)
{
	const Grid& grid = mWorldData.getStage()->mGrid;
	const CombatMovementManager& movementManager = mData.getCharacter()->mCombatMovementManager;
	if (grid.withinPattern(*movementManager.getCurTile(), givenTile, movementManager.mMovePattern, EDirection_ALL) && !mWorldData.getStage()->mCombatManager.isCharacterOnTile(givenTile) && isPlayableTile(givenTile))
	{
		postTick(givenTile);
	}
}

void MiniGamePlayerWaitForMoveInput::postTick(Tile& tileToMoveTo)
{
	mData.mNextMiniGameState = EMiniGameState_PLAYER_MOVE_CHARACTER;
	mData.mpTileToMoveTo = &tileToMoveTo;
}