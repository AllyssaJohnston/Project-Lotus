#pragma once
#include "movementHelpers.h"
#include "movementState.h"

class StandingState : public MovementState
{
public:
	StandingState(PositionData&, MovementData&, NextMovementStateData&, AttemptMove&);
	void calcMove(const bool moveHorizontal);
	void autoMove() override;
};