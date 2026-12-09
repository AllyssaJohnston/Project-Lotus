#pragma once
#include "movementHelpers.h"
#include "movementState.h"

class StandingState : public MovementState
{
	MovementData& mMovementData;
public:
	StandingState(PositionData&, MovementData&, AttemptMove&);
	void calcMove(const bool moveHorizontal);
	void autoMove() override;
};