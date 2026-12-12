#pragma once
#include "movementHelpers.h"
#include "movementState.h"

class StationaryState : public MovementState
{
public:
	StationaryState(PositionData&, MovementData&, NextMovementStateData&, AttemptMove&);
	void calcMove(const bool moveHorizontal);
};