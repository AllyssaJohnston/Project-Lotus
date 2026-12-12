#pragma once
#include "movementHelpers.h"
#include "movementState.h"

class FloatingState : public MovementState
{
	AirVentData& mAirVentData;

public:
	FloatingState(PositionData&, MovementData&, NextMovementStateData&, AirVentData&, AttemptMove&);
	void startedState() override;
	void calcMove(const bool moveHorizontal);
	void tickUpdate(const bool moveHorizontal) override;
	void autoMove() override;
};