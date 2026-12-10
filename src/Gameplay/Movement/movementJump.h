#pragma once
#include "movementHelpers.h"
#include "movementState.h"

class JumpingState : public MovementState
{
	JumpingData& mJumpData;
public:
	JumpingState(PositionData&, MovementData&, NextMovementStateData&, JumpingData&, AttemptMove&);
	void startedState() override;
	void calcMove(const bool moveHorizontal);
};