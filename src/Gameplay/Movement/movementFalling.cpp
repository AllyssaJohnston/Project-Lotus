#include "movementFalling.h"

FallingState::FallingState(PositionData& pos, MovementData& mov, JumpingData& jump, AttemptMove& move) : mMovementData(mov), mJumpData(jump), MovementState(pos, move) {  mStateName = "FallingState"; }

void FallingState::tickUpdate(const bool moveHorizontal)
{
	updateAccelerationY();
	MovementState::tickUpdate(moveHorizontal);
}

void FallingState::calcMove(const bool moveHorizontal)
{
	mAttemptMove.mWantToMoveTo = mPositionData.mHitbox.getTopLeft();
	mAttemptMove.mWantToMoveTo.changeY(int(mMovementData.mMovementVect2.getY() * mMovementData.mAccelerationY));
	mMovementData.mCurDirectionY = EDirection_DOWN;

	if (moveHorizontal)
	{
		if (mMovementData.mCurDirection == EDirection_LEFT)
		{
			mAttemptMove.mWantToMoveTo.changeX(-mMovementData.mMovementVect2.getX());
		}
		else if (mMovementData.mCurDirection == EDirection_RIGHT)
		{
			mAttemptMove.mWantToMoveTo.changeX(mMovementData.mMovementVect2.getX());
		}
	}
}

void FallingState::startedState()
{
	MovementState::startedState();
	mMovementData.mAccelerationY = 1.0f;
}

void FallingState::updateAccelerationY()
{
	if (mFramesInState >= mMovementData.mMinFramesToAccelerate && !mPositionData.mOnGround)
	{
		const int framesSinceAccelerating = mFramesInState - mMovementData.mMinFramesToAccelerate;
		mMovementData.mAccelerationY = 1.0f + (float(framesSinceAccelerating) / 60.0f);
		if (ceil(mMovementData.mMovementVect2.getY() * mMovementData.mAccelerationY) > 12.0f)
		{
			mMovementData.mAccelerationY = 12.0f / (float)mMovementData.mMovementVect2.getY();
		}
	}
	else
	{
		mMovementData.mAccelerationY = 1.0f;
	}
}

void FallingState::autoMove()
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