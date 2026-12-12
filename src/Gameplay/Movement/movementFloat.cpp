#include "movementFloat.h"

FloatingState::FloatingState(PositionData& pos, MovementData& mov, NextMovementStateData& next, AirVentData& airVentData, AttemptMove& move)
	: mAirVentData(airVentData), MovementState(pos, move, mov, next) { mStateName = "FloatingState"; }

void FloatingState::startedState()
{
	SDL_assert(mNextStateData.mFloatHeight > 0 && mNextStateData.mFloatFrames > 0);
	mAirVentData.startAirVentLaunch(mNextStateData.mFloatHeight, mNextStateData.mFloatFrames);
	mPositionData.mOnGround = false;
	mPositionData.mCurGroundMovementEffect = 0;
	mPositionData.mvCurGroundCharacteristics.clear();
	mMovementData.mCurDirectionY = EDirection_UP;
	mNextStateData.clearData();
	MovementState::startedState();
}

void FloatingState::calcMove(const bool moveHorizontal)
{
	mAttemptMove.mWantToMoveTo = mPositionData.mHitbox.getTopLeft();

	if (moveHorizontal)
	{
		const int movementEffect = mMovementData.mUseMovementEffect ? mPositionData.mCurGroundMovementEffect : 0;
		const int moveX = mMovementData.mMovementVect2.getX() + movementEffect;
		if (mMovementData.mCurDirection == EDirection_LEFT)
		{
			mAttemptMove.mWantToMoveTo.changeX(-moveX);
		}
		else if (mMovementData.mCurDirection == EDirection_RIGHT)
		{
			mAttemptMove.mWantToMoveTo.changeX(moveX);
		}
	}

	if (mAirVentData.inAirVentLaunch())
	{
		mAttemptMove.mWantToMoveTo.changeY(-mAirVentData.airVentRiseStep());
	}
}

void FloatingState::tickUpdate(const bool moveHorizontal)
{
	mAirVentData.tickAirVentLaunch();
	MovementState::tickUpdate(moveHorizontal);
}

void FloatingState::autoMove()
{
	const int movementEffect = mMovementData.mUseMovementEffect ? mPositionData.mCurGroundMovementEffect : 0;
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