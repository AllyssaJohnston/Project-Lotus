#include "movementStanding.h"

StandingState::StandingState(PositionData& pos, MovementData& data, AttemptMove& move) : mMovementData(data), MovementState(pos, move) { mStateName = "StandingState"; }

void StandingState::calcMove(const bool moveHorizontal) 
{
	mAttemptMove.mWantToMoveTo = mPositionData.mHitbox.getTopLeft();
	mAttemptMove.mWantToMoveTo.changeY(mMovementData.mCurMovementVect2.getY());
}