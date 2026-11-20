#pragma once
#include "movementHelpers.h"
#include "movementState.h"

class FallingState : public MovementState
{
	MovementData& mMovementData;
	JumpingData& mJumpData;

public:
	FallingState(PositionData&, MovementData&, JumpingData&, AttemptMove&);
	void calcMove(const bool moveHorizontal);
	bool canJump();
	void startedState() override;
	void tickUpdate(const bool moveHorizontal) override;

protected:
	void updateAccelerationY() override;
};