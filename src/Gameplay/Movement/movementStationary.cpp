#include "movementStationary.h"
#include "movementHelpers.h"

StationaryState::StationaryState(PositionData& pos, MovementData& mov, NextMovementStateData& next, AttemptMove& move) 
    : MovementState(pos, move, mov, next) { mStateName = "StationaryState"; }

void StationaryState::calcMove(const bool moveHorizontal) { mAttemptMove.mWantToMoveTo = mPositionData.mHitbox.getTopLeft(); }