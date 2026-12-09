#pragma once
#include "movementHelpers.h"
#include "movementState.h"

class WalkingState : public MovementState
{
	MovementData& mMovementData;
public:
	WalkingState(PositionData&, MovementData&, AttemptMove&);
	void calcMove(const bool moveHorizontal);
	void autoMove() override;
};