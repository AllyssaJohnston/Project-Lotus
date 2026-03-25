#include "gameStateHelpers.h"

void GameStateData::setNextLevelData(const LevelData* pNextLevelData)
{
	SDL_assert(pNextLevelData != nullptr);
	if (pNextLevelData != nullptr)
	{
		mpNextLevelData = pNextLevelData;
		mNextGameState = pNextLevelData->mType == ELevelType_PLATFORMING ? EGameState_PLAY : EGameState_PLAY_MINI_GAME;
		mCleanNextState = true;
	}
}

void GameStateData::resetNextLevelData() { mpNextLevelData = nullptr; }

const LevelData* GameStateData::getNextLevelData() { return mpNextLevelData; }