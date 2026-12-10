#pragma once
#include "movementHelpers.h"
#include "movementState.h"

class WalkingState : public MovementState
{
public:
	WalkingState(PositionData&, MovementData&, NextMovementStateData&, AttemptMove&);
	void calcMove(const bool moveHorizontal);
	void autoMove() override;
};