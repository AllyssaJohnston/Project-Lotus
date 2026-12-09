#pragma once
#include "movementHelpers.h"
#include "movementState.h"

class FallingState : public MovementState
{
	MovementData& mMovementData;

public:
	FallingState(PositionData&, MovementData&, AttemptMove&);
	void calcMove(const bool moveHorizontal);
	void startedState() override;
	void tickUpdate(const bool moveHorizontal) override;
	void autoMove() override;

private:
	void updateAccelerationY();
};