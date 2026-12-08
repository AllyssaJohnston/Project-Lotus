#include "movementHelpers.h"

bool PositionData::inGroundCharacteristics(const EEntityCharacteristicsTypes type) const { return (std::find(mvCurGroundCharacteristics.begin(), mvCurGroundCharacteristics.end(), type) != mvCurGroundCharacteristics.end()); }



void MovementData::setUp(const std::vector<EEntityMovements>& vMovementCodes,  const EEntityMovements& curMovementCode, const int& movementCodeInterval, const ECharacterModes& curCharacterMode)
{
	mvMovementCodes = vMovementCodes;
	setCurMovementCode(curMovementCode);
	mOrgMovementCode = curMovementCode;
	mCurMovementCode = curMovementCode;
	mCheckpointMovementCode = curMovementCode;
	mMovementCodeCountDown = movementCodeInterval;
	mMovementCodeInterval = movementCodeInterval;
	mCheckpointMovementCodeCountDown = movementCodeInterval;
	

	mOriginalCharacterMode = curCharacterMode;
	mCheckpointCharacterMode = curCharacterMode;
	mCharacterMode = curCharacterMode;
}

// tick movementCodeCountDown and update the cur movement code if neccessary
void MovementData::updateCurMovementCode(const bool onGround) 
{ 
	if (mvMovementCodes.size() > 1)
	{
		mMovementCodeCountDown -= 1;
		if (mMovementCodeCountDown < 0 && onGround)
		{
			tickCurMovementCode();
			return;
		}
	}
}

void MovementData::resetMovementCodeCountDown() { mMovementCodeCountDown = mMovementCodeInterval; }

void MovementData::tickCurMovementCode()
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


void MovementData::setCurCharacterMode(const ECharacterModes curMode) { mCharacterMode = curMode; }

// queue this as the next character mode
void MovementData::setNextCharacterMode(ECharacterModes nextCharacterMode) { mNextCharacterMode = nextCharacterMode; }

// update to nextCharacterMode (if not invalid)
void MovementData::updateCharacterMode()
{
	if (mCharacterMode != mNextCharacterMode && mNextCharacterMode != ECharacterModes_INVALID)
	{
		mCharacterMode = mNextCharacterMode;
	}
	mNextCharacterMode = ECharacterModes_INVALID;
}

ECharacterModes MovementData::getCharacterMode() const { return mCharacterMode; }




void MovementData::resetStats()
{
	resetMovementCodeCountDown();
	setCurCharacterMode(mOriginalCharacterMode);
	setCurMovementCode(mOrgMovementCode);
}

void MovementData::resetCheckpoint()
{
	mMovementCodeCountDown = mCheckpointMovementCodeCountDown;
	setCurCharacterMode(mCheckpointCharacterMode);
	setCurMovementCode(mCheckpointMovementCode);
}

void MovementData::setCheckpointStats()
{
	mCheckpointMovementCode				= mCurMovementCode;
	mCheckpointMovementCodeCountDown	= mMovementCodeCountDown;
	mCheckpointCharacterMode			= mCharacterMode;
}


void JumpingData::stopJump()
{
	mAmJump = false;
	mAmWallJump = false;
	mWallJumpDirection = EDirection_NONE;

	mJumpDistanceLeft = 0;
}