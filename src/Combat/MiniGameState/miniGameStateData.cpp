#include "miniGameStateData.h"

MiniGameStateData::~MiniGameStateData()
{
	mpCharacter = nullptr;
	mpTargetCharacter = nullptr;
	mpTileToMoveTo = nullptr;
	mpTileLastMovedTo = nullptr;
	mvpTilesToAttack.clear();
	mpCurAttack = nullptr;
	mpFocalCharacter = nullptr;
	mvpCombinedCharacterVisionRangeTiles.clear();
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
	mpCharacter = nullptr;
	mCharacterIndex = -1;
	mpTargetCharacter = nullptr;
	mpFocalCharacter = nullptr;
	mpTileToMoveTo = nullptr;
	mvpTilesToAttack.clear();
	mpCurAttack = nullptr;
	mCurAttackDirection = EDirection_INVALID;
	mActionPlan = EMiniGameStateAction_INVALID;
	mNextMiniGameState = EMiniGameState_INVALID;
	mPostBufferGameState = EMiniGameState_INVALID;
	mTicks = 0;
	mvpCombinedCharacterVisionRangeTiles.clear();
}