#include "movementStationary.h"
#include "movementHelpers.h"

StationaryState::StationaryState(PositionData& pos, MovementData& mov, AttemptMove& move) : mMovementData(mov), MovementState(pos, move) { mStateName = "StationaryState"; }

void StationaryState::calcMove(const bool moveHorizontal) { mAttemptMove.mWantToMoveTo = mPositionData.mHitbox.getTopLeft(); }