#include "movementState.h"

MovementState::MovementState(PositionData& pos, AttemptMove& move, MovementData& mov, NextMovementStateData& next) : mPositionData(pos), mAttemptMove(move), mMovementData(mov), mNextStateData(next) { ; }

void MovementState::tickUpdate(const bool moveHorizontal)
{
	mFramesInState++;
	calcMove(moveHorizontal);
	mAttemptMove.mInterrupted = false;
}

void MovementState::startedState() 
{ 
	mFramesInState = 0; 
	mNextStateData.clearData();
}

void MovementState::printState()
{
	if (mFramesInState <= 1)
	{
		LoggingManager::get().Log(ELogType_INFO, ELogCategory_MOVEMENT, mStateName);
	}
}
