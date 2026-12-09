#include "movementWalk.h"

WalkingState::WalkingState(PositionData& pos, MovementData& movData, AttemptMove& move) : mMovementData(movData), MovementState(pos, move) { mStateName = "WalkingState"; }

void WalkingState::calcMove(bool moveHorizontal) 
{
	// Attempt to fall 
	mAttemptMove.mWantToMoveTo = mPositionData.mHitbox.getTopLeft();
	mAttemptMove.mWantToMoveTo.changeY(int(mMovementData.mMovementVect2.getY() * mMovementData.mAccelerationY));

	if (moveHorizontal)
	{
		const int movementEffect = mMovementData.mUseMovementEffect ? mPositionData.mCurGroundMovementEffect : 0;
		const int moveX = mMovementData.mMovementVect2.getX() + movementEffect;
		const int multiplier = mMovementData.mCurDirection == EDirection_LEFT ? -1 : 1;
		mAttemptMove.mWantToMoveTo.changeX(moveX * multiplier);
	}
}

void WalkingState::autoMove()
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