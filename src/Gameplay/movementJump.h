#pragma once
#include "movementHelpers.h"
#include "movementState.h"

class JumpingState : public MovementState
{
	MovementData& mMovementData;
	JumpingData& mJumpData;
public:
	JumpingState(PositionData&, MovementData&, JumpingData&, AttemptMove&);
	void calcMove(const bool moveHorizontal);
};