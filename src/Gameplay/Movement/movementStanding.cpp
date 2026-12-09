#include "movementStanding.h"

StandingState::StandingState(PositionData& pos, MovementData& data, AttemptMove& move) : mMovementData(data), MovementState(pos, move) { mStateName = "StandingState"; }

void StandingState::calcMove(const bool moveHorizontal) 
{
	mAttemptMove.mWantToMoveTo = mPositionData.mHitbox.getTopLeft();
	mAttemptMove.mWantToMoveTo.changeY(mMovementData.mMovementVect2.getY());
}

void StandingState::autoMove()
{
	const int movementEffect = mMovementData.mUseMovementEffect ? mPositionData.mCurGroundMovementEffect : 0;

	// TODO fix box on ice

	EDirection dir = mMovementData.mMovementAutoMoveRule == EMovementAutoMoveRule_USE_FACING_DIRECTION ? mPositionData.mFacing : mMovementData.mLastDirectionalDirection;

	if (dir == EDirection_LEFT)
	{
		mAttemptMove.mWantToMoveTo.changeX(-1 * (mMovementData.mMovementVect2.getX() + movementEffect));
		mMovementData.mCurDirection = EDirection_LEFT;
	}
	else if (dir == EDirection_RIGHT)
	{
		mAttemptMove.mWantToMoveTo.changeX((mMovementData.mMovementVect2.getX() + movementEffect));
		mMovementData.mCurDirection = EDirection_RIGHT;
	}
}