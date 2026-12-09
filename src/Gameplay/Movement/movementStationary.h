#pragma once
#include "movementHelpers.h"
#include "movementState.h"

class StationaryState : public MovementState
{
	MovementData& mMovementData;
public:
	StationaryState(PositionData&, MovementData&, AttemptMove&);
	void calcMove(const bool moveHorizontal);
};