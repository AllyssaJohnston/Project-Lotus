#include "movementJump.h"



JumpingState::JumpingState(PositionData& pos, MovementData& movData, JumpingData& jump, AttemptMove& move) : mMovementData(movData), mJumpData(jump), MovementState(pos, move) { mStateName = "JumpingState"; }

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
