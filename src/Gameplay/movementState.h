#pragma once
#include "movementHelpers.h"

class MovementState
{
protected:
	std::string mStateName;
	AttemptMove& mAttemptMove;
	PositionData& mPositionData;

public:
	int mFramesInState = 0;
	MovementState(PositionData& pos, AttemptMove& move);
	void printState();
	virtual void calcMove(const bool moveHorizontal) = 0;
	virtual void startedState();
	virtual void tickUpdate(const bool moveHorizontal);
	virtual void left() { ; }
	virtual void right() { ; }
	virtual void landed() { ; }
	virtual void autoMove() { ; }

protected:
	virtual void updateAccelerationY() { ; }
};