#pragma once
#include "movementHelpers.h"
#include "movementState.h"

class FlyingState : public MovementState
{	
public:
	FlyingState(PositionData&, MovementData&, NextMovementStateData&, AttemptMove&);
	virtual void calcMove(const bool moveHorizontal);
};