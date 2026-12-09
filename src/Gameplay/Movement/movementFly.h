#pragma once
#include "movementHelpers.h"
#include "movementState.h"

class FlyingState : public MovementState
{	
	MovementData& mMovementData;
public:
	FlyingState(PositionData&, MovementData&, AttemptMove&);
	virtual void calcMove(const bool moveHorizontal);
};