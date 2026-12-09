#include "movementState.h"

MovementState::MovementState(PositionData& pos, AttemptMove& move) : mPositionData(pos), mAttemptMove(move) { ; }

void MovementState::tickUpdate(const bool moveHorizontal)
{
	mFramesInState++;
	calcMove(moveHorizontal);
	mAttemptMove.mInterrupted = false;
}

void MovementState::startedState() { mFramesInState = 0; }

void MovementState::printState()
{
	if (mFramesInState <= 1)
	{
		LoggingManager::get().Log(ELogType_INFO, ELogCategory_MOVEMENT, mStateName);
	}
}
