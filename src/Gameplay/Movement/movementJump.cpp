#include "movementJump.h"



JumpingState::JumpingState(PositionData& pos, MovementData& mov, NextMovementStateData& next, JumpingData& jump, AttemptMove& move) 
	: mJumpData(jump), MovementState(pos, move, mov, next) { mStateName = "JumpingState"; }

void JumpingState::startedState()
{
	if (mNextStateData.mJumpMultiplier > FLT_EPSILON)
	{
		mJumpData.startJump(mNextStateData.mJumpMultiplier);
	}
	else if (mNextStateData.mWallJumpDirection != EDirection_NONE)
	{
		EDirection dir = mNextStateData.mWallJumpDirection;
		mMovementData.mCurDirection = dir;
		mPositionData.mFacing = dir;
		mJumpData.startWallJump(dir);
	}
	else
	{
		SDL_assert(false);
	}
	MovementState::startedState();
}

void JumpingState::calcMove(const bool moveHorizontal)
{
	// Update Y
	mAttemptMove.mWantToMoveTo = mPositionData.mHitbox.getTopLeft();
	mAttemptMove.mWantToMoveTo.changeY(-mMovementData.mMovementVect2.getY() * 2);
	mJumpData.updateJumpDistanceLeft(mMovementData.mMovementVect2.getY());

	// Update X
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
