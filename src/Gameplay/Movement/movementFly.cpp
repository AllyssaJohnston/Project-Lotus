#include "movementFly.h"

FlyingState::FlyingState(PositionData& pos, MovementData& mov, NextMovementStateData& next, AttemptMove& move) 
	: MovementState(pos, move, mov, next) { mStateName = "FlyingState"; }

void FlyingState::calcMove(const bool moveHorizontal) {
	
	int curMovementX = 0;
	int curMovementY = 0;
	if (mMovementData.mPath == EEntityMovementPath_HORIZONTAL or mMovementData.mPath == EEntityMovementPath_DIAGONAL)
	{
		const int multiplier = mMovementData.mCurDirection == EDirection_LEFT ? -1 : 1;
		curMovementX = mMovementData.mMovementVect2.getX() * multiplier;
	}
	if (mMovementData.mPath == EEntityMovementPath_VERTICAL or mMovementData.mPath == EEntityMovementPath_DIAGONAL)
	{
		const int multiplier = mMovementData.mCurDirectionY == EDirection_UP ? -1 : 1;
		curMovementY = mMovementData.mMovementVect2.getY() * multiplier;
	}

	mAttemptMove.mWantToMoveTo = mPositionData.mHitbox.getTopLeft() + Vect2(curMovementX, curMovementY);
}