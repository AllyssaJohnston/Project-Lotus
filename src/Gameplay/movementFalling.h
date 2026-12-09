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
	void startedState() override;
	void tickUpdate(const bool moveHorizontal) override;
	void autoMove() override;

protected:
	void updateAccelerationY() override;
};