#pragma once
#include "movementHelpers.h"
#include "movementState.h"

class FallingState : public MovementState
{
public:
	FallingState(PositionData&, MovementData&, NextMovementStateData&, AttemptMove&);
	void startedState() override;
	void calcMove(const bool moveHorizontal);
	void tickUpdate(const bool moveHorizontal) override;
	void autoMove() override;

private:
	void updateAccelerationY();
};