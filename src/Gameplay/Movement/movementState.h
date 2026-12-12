#pragma once
#include "movementHelpers.h"

class MovementState
{
protected:
	std::string mStateName;
	AttemptMove& mAttemptMove;
	PositionData& mPositionData;
	MovementData& mMovementData;
	NextMovementStateData& mNextStateData;

public:
	int mFramesInState = 0;
	MovementState(PositionData& pos, AttemptMove& move, MovementData& mov, NextMovementStateData& next);
	void printState();
	virtual void calcMove(const bool moveHorizontal) = 0;
	virtual void startedState();
	virtual void tickUpdate(const bool moveHorizontal);
	virtual void autoMove() { ; }
};