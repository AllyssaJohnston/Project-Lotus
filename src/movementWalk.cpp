#include "movementWalk.h"

WalkingState::WalkingState(PositionData& pos, MovementData& movData, AttemptMove& move) : mMovementData(movData), MovementState(pos, move) { mStateName = "WalkingState"; }

void WalkingState::calcMove(bool moveHorizontal) 
{
	// Attempt to fall 
	mAttemptMove.mWantToMoveTo = mPositionData.mHitbox.getTopLeft();
	mAttemptMove.mWantToMoveTo.changeY(int(mMovementData.mCurMovementVect2.getY() * mMovementData.mAccelerationY));

	if (moveHorizontal)
	{
		const int movementEffect = mMovementData.mUseMovementEffect ? mPositionData.mCurGroundMovementEffect : 0;
		const int moveX = mMovementData.mCurMovementVect2.getX() + movementEffect;
		const int multiplier = mMovementData.mCurDirection == EDirection_LEFT ? -1 : 1;
		mAttemptMove.mWantToMoveTo.changeX(moveX * multiplier);
	}
}

void WalkingState::autoMove()
{
	const int movementEffect = mMovementData.mUseMovementEffect ? mPositionData.mCurGroundMovementEffect : 0;

	// TODO fix box on ice
	
	if (mPositionData.mFacing == EDirection_LEFT)
	{
		mPositionData.mHitbox.updateTopLeftX(-1 * (mMovementData.mCurMovementVect2.getX() + movementEffect));
		mMovementData.mCurDirection = EDirection_LEFT;
	}
	else if (mPositionData.mFacing == EDirection_RIGHT)
	{
		mPositionData.mHitbox.updateTopLeftX(mMovementData.mCurMovementVect2.getX() + movementEffect);
		mMovementData.mCurDirection = EDirection_RIGHT;
	}
}