#include "movementHelpers.h"

void NextMovementStateData::clearData()
{
	mFloatHeight = 0;
	mFloatFrames = 0;
	mJumpMultiplier = 0.0f;
	mWallJumpDirection = EDirection_NONE;
	mNextMovementState = EMovementStateIndex_INVALID;
}



void PositionData::preTick()
{
	mLastFramePosition = mHitbox.getTopLeft();
	mCurHitboxEdgesIntervalLeft -= 1;
	if (mHaveStatusEffect && mCurHitboxEdgesIntervalLeft <= 0)
	{
		resetCurHitboxEdges();
	}
}

bool PositionData::inGroundCharacteristics(const EEntityCharacteristicsTypes type) const { return (std::find(mvCurGroundCharacteristics.begin(), mvCurGroundCharacteristics.end(), type) != mvCurGroundCharacteristics.end()); }

void PositionData::setCurHitboxEdges(const HitboxEdges& edges, int interval)
{
	mCurHitboxEdges = edges;
	mCurHitboxEdgesInterval = interval;
	mCurHitboxEdgesIntervalLeft = interval;
	mHaveStatusEffect = true;
}

void PositionData::permSetHitboxEdges(const HitboxEdges& edges)
{
	mOriginalHitboxEdges = edges;
	mCurHitboxEdges		 = edges;
}

HitboxEdges PositionData::getCurHitboxEdges() const { return mCurHitboxEdges; }

EEntityEdgeType PositionData::getEdgeType(const EBoxSide boxSide) const
{
	switch (boxSide)
	{
	case EBoxSide_TOP:		return mCurHitboxEdges.mTop;
	case EBoxSide_BOTTOM:	return mCurHitboxEdges.mBottom;
	case EBoxSide_LEFT:		return mCurHitboxEdges.mLeft;
	case EBoxSide_RIGHT:	return mCurHitboxEdges.mRight;
	default:
		SDL_assert(false);
		return EEntityEdgeType_INVALID;
	}
}

bool PositionData::haveStatusEffect() const { return mHaveStatusEffect; }

void PositionData::resetCurHitboxEdges()
{
	mCurHitboxEdges = mOriginalHitboxEdges;
	mHaveStatusEffect = false;
	mCurHitboxEdgesIntervalLeft = 0;
}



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
	mLastDirectionalDirection = EDirection_LEFT;
}

void MovementData::resetCheckpoint()
{
	mMovementCodeCountDown = mCheckpointMovementCodeCountDown;
	setCurCharacterMode(mCheckpointCharacterMode);
	setCurMovementCode(mCheckpointMovementCode);
	mLastDirectionalDirection = mCheckpointLastDirectionalDirection;
}

void MovementData::setCheckpointStats()
{
	mCheckpointMovementCode				= mCurMovementCode;
	mCheckpointMovementCodeCountDown	= mMovementCodeCountDown;
	mCheckpointCharacterMode			= mCharacterMode;
	mCheckpointLastDirectionalDirection = mLastDirectionalDirection;
}



void JumpingData::setUp(const int jumpDist, int maxJumps)
{
	mJumpDistance = jumpDist;
	mNumMaxJumps = maxJumps;
	mNumCurJumps = 0;
}

bool JumpingData::isJumping() const { return mAmJump; }

bool JumpingData::isWallJumping() const { return mAmWallJump; }

int JumpingData::getCurJumps() const { return mNumCurJumps; }

int JumpingData::getMaxJumps() const { return mNumMaxJumps; }

void JumpingData::updateJumpDistanceLeft(int jumpStepDist)
{
	mJumpDistanceLeft -= jumpStepDist;
	if (mJumpDistanceLeft <= 0)
	{
		stopJump();
	}
}

void JumpingData::startJump(const float jumpMultiplier)
{
	if (mNumCurJumps < mNumMaxJumps)
	{
		mAmJump = true;
		mJumpDistanceLeft = int(mJumpDistance * jumpMultiplier);
		mNumCurJumps += 1;
	}
}

void JumpingData::startWallJump(const EDirection wallJumpingDirection)
{
	mAmJump = true;
	mAmWallJump = true;
	mJumpDistanceLeft = (int)(mJumpDistance * mWallJumpMultiplier);
	mWallJumpDirection = wallJumpingDirection;
	mNumCurJumps = 0;
}

void JumpingData::stopJump()
{
	mAmJump = false;
	mAmWallJump = false;
	mWallJumpDirection = EDirection_NONE;
	mJumpDistanceLeft = 0;
}

void JumpingData::landed() { mNumCurJumps = 0; }

void JumpingData::setMaxJumps(int maxJumps) { mNumMaxJumps = maxJumps; }



void TrapData::setShouldTrap(const bool shouldTrap) { mShouldTrap = shouldTrap; }

void TrapData::preTick()
{
	mCollidedThisFrame = false;
	mSwappedDirThisFrame = false;

	if (mIsTrapped)
	{
		TimeInfo timeInfo = TimeInfo(mTimeOfLastDirSwitch);
		mIsTrapped = !timerDone(timeInfo.mDuration, .25f); // less than 1/4 second has passed, stay trapped
	}
}

void TrapData::trap()
{
	mCollidedThisFrame = true;
	if (mShouldTrap)
	{
		TimeInfo timeInfo = TimeInfo(mTimeOfLastDirSwitch);
		mIsTrapped = !timerDone(timeInfo.mDuration, .25f); // less than 1/4 second has passed, set trapped
		mTimeOfLastDirSwitch = std::chrono::high_resolution_clock::now();
	}
}

bool TrapData::isTrapped() const { return mIsTrapped; }

bool TrapData::hasCollidedThisFrame() const { return mCollidedThisFrame; }

void TrapData::resetStats()
{
	mIsTrapped = false;
	mCollidedThisFrame = false;
	mTimeOfLastDirSwitch = std::chrono::high_resolution_clock::now() - std::chrono::milliseconds(mTrapTimeTriggerMS);
}



void AirVentData::clearAirVentLaunch()
{
	mAirVentPhase = EAirVentPhase_NONE;
	mHeight = 0;
	mFrames = 0;
	mCurIndex = 0;
	mFinishPending = false;
	mWaitForFall = false;
}

void AirVentData::startAirVentLaunch(const int height, const int frames)
{
	mAirVentPhase = EAirVentPhase_RISING;
	mHeight = height;
	mFrames = frames;
	mCurIndex = 0;
	mFinishPending = false;
	mWaitForFall = false;
}


void AirVentData::tickAirVentLaunch()
{
	mCurIndex += 1;
	if (mCurIndex >= mFrames)
	{
		mFinishPending = true;
	}
}

bool AirVentData::finishAirVentLaunch()
{
	if (!mFinishPending)
	{
		// still launching
		return false;
	}
	mFinishPending = false;
	mAirVentPhase = EAirVentPhase_NONE;
	mWaitForFall = true;
	return true;
}

bool AirVentData::canAirVentLaunch() const { return (mAirVentPhase == EAirVentPhase_NONE && !mFinishPending); }

bool AirVentData::wantsAirVentLaunch() const
{
	if (mAirVentPhase == EAirVentPhase_RISING || mFinishPending || mWaitForFall)
	{
		return false;
	}
	return true;
}

bool AirVentData::inAirVentLaunch() const { return mAirVentPhase == EAirVentPhase_RISING && !mFinishPending; }

EAirVentPhase AirVentData::getAirVentPhase() const { return mAirVentPhase; }

int AirVentData::airVentRiseStep() const
{
	if (mHeight <= 0 || mFrames <= 0 || mCurIndex < 0 || mCurIndex >= mFrames || (mAirVentPhase == EAirVentPhase_NONE && !mFinishPending))
	{
		return 0;
	}
	const int consumed = (mHeight * mCurIndex) / mFrames;
	const int next = (mHeight * (mCurIndex + 1)) / mFrames;
	return next - consumed;
}

void AirVentData::setAirVentWait(const bool airVentWaitForFall) { mWaitForFall = airVentWaitForFall; }

bool AirVentData::isWaitingForFall() const { return mWaitForFall; }