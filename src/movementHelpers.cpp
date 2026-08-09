#include "movementHelpers.h"

MovementState::MovementState(PositionData& pos, AttemptMove& move) : mPositionData(pos), mAttemptMove(move) { ; }

void MovementState::tickUpdate(const bool moveHorizontal) 
{
	mFramesInState++;
	calcMove(moveHorizontal);
	mAttemptMove.mInterrupted = false;
}

void MovementState::startedState() {  mFramesInState = 0; }

void MovementState::printState()  
{  
	if (mFramesInState <= 1)
	{
		LoggingManager::get().Log(ELogType_INFO, ELogCategory_MOVEMENT, mStateName);
	}
}


bool PositionData::inGroundCharacteristics(const EEntityCharacteristicsTypes type) const { return (std::find(mvCurGroundCharacteristics.begin(), mvCurGroundCharacteristics.end(), type) != mvCurGroundCharacteristics.end()); }



void MovementData::setUp(const std::vector<EEntityMovements>& vMovementCodes,  const EEntityMovements& curMovementCode, const int& movementCodeInterval, const ECharacterModes& curCharacterMode)
{
	mvMovementCodes = vMovementCodes;
	mCurMovementCode = curMovementCode;
	mMovementCodeCountDown = movementCodeInterval;
	mMovementCodeInterval = movementCodeInterval;

	mCharacterMode = curCharacterMode;
}

void MovementData::setCurCharacterMode(const ECharacterModes newMode) { mCharacterMode = newMode; }

ECharacterModes MovementData::getCharacterMode() const { return mCharacterMode;  }

bool MovementData::updateMovementCodeCountDown(bool onGround)
{
	if (mvMovementCodes.size() > 1)
	{
		mMovementCodeCountDown -= 1;
		if (mMovementCodeCountDown < 0 && onGround)
		{
			updateCurMovementCode();
			return true;
		}
	}
	return false;
}

void MovementData::resetMovementCodeCountDown() { mMovementCodeCountDown = mMovementCodeInterval; }

void MovementData::updateCurMovementCode()
{
	resetMovementCodeCountDown();
	mCurMovementCodeIndex += 1;
	if (mCurMovementCodeIndex >= mvMovementCodes.size())
	{
		mCurMovementCodeIndex = 0;
	}
	mCurMovementCode = mvMovementCodes[mCurMovementCodeIndex];
}

void MovementData::setCurMovementCode(const EEntityMovements newCode)
{
	for (int count = 0; count < mvMovementCodes.size(); count++)
	{
		if (mvMovementCodes[count] == newCode)
		{
			mCurMovementCode = newCode;
			mCurMovementCodeIndex = count;
			return;
		}
	}
}

EEntityMovements MovementData::getCurMovementCode() const { return mCurMovementCode; }

void MovementData::reset()
{
	resetMovementCodeCountDown();
	setCurMovementCode(mvMovementCodes[0]);
}


void JumpingData::stopJump()
{
	mAmJump = false;
	mAmWallJump = false;
	mWallJumpDirection = EDirection_NONE;

	mJumpDistanceLeft = 0;
}