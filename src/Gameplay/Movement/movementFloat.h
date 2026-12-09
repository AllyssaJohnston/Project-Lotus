#pragma once
#include "movementHelpers.h"
#include "movementState.h"

class FloatingState : public MovementState
{
	MovementData& mMovementData;
	AirVentData& mAirVentData;

public:
	FloatingState(PositionData&, MovementData&, AirVentData&, AttemptMove&);
	void calcMove(const bool moveHorizontal);
	void tickUpdate(const bool moveHorizontal) override;
	void autoMove() override;
};