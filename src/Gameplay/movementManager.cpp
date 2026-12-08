#include "movementManager.h"

extern const int numMovementStates;

MovementManager::MovementManager()
{
	mvpMovementStates[EMovementStateIndex_STANDING]		= new StandingState(	mPositionData, mMovementData,				mAttemptMove);
	mvpMovementStates[EMovementStateIndex_WALKING]		= new WalkingState(		mPositionData, mMovementData,				mAttemptMove);
	mvpMovementStates[EMovementStateIndex_JUMPING]		= new JumpingState(		mPositionData, mMovementData, mJumpingData,	mAttemptMove);
	mvpMovementStates[EMovementStateIndex_FLYING]		= new FlyingState(		mPositionData, mMovementData,				mAttemptMove);
	mvpMovementStates[EMovementStateIndex_FALLING]		= new FallingState(		mPositionData, mMovementData, mJumpingData,	mAttemptMove);
	mvpMovementStates[EMovementStateIndex_STATIONARY]	= new StationaryState(	mPositionData, mMovementData,				mAttemptMove);
}

MovementManager::~MovementManager()
{
	for (int i = 0; i < (int)mvpMovementStates.size(); i++)
	{
		delete mvpMovementStates[i];
		mvpMovementStates[i] = nullptr;
	}
}

void MovementManager::setupMovementManager(const Vect2 startPosition, const EntityPreset& preset)
{
	setUpMovementManagerInternal(startPosition, preset);
	mPositionData.mHitbox = Hitbox(mStartPosition, preset.mWidth, preset.mHeight);
	mAttemptMove.mWantToMoveTo = mPositionData.mHitbox.getTopLeft();
}

void MovementManager::setupMovementManager(const Vect2 startPosition, const EntityPreset& preset, const EDirection curDirection)
{
	setUpMovementManagerInternal(startPosition, preset);
	mPositionData.mHitbox = Hitbox(mStartPosition, preset.mWidth, preset.mHeight);
	mMovementData.mCurDirection = curDirection;
	mPositionData.mFacing = curDirection;
	mAttemptMove.mWantToMoveTo = mPositionData.mHitbox.getTopLeft();
}

void MovementManager::setupMovementManager(const Vect2 startPosition, const EntityPreset& preset, const int widthInput, const int heightInput)
{
	setUpMovementManagerInternal(startPosition, preset);
	mPositionData.mHitbox = Hitbox(mStartPosition, widthInput, heightInput);
	mAttemptMove.mWantToMoveTo = mPositionData.mHitbox.getTopLeft();
}

void MovementManager::setupMovementManager(const Vect2 startPosition, const EntityPreset& preset, const EEntityMovementPath path, const EDirection curDirection, const int widthInput, const int heightInput)
{
	setUpMovementManagerInternal(startPosition, preset);
	mPositionData.mHitbox = Hitbox(mStartPosition, widthInput, heightInput);
	mMovementData.mPath   = path;
	mMovementData.mCurDirection = curDirection;
	mAttemptMove.mWantToMoveTo = mPositionData.mHitbox.getTopLeft();
}

void MovementManager::setupMovementManager(const Vect2 startPosition, const Vect2 movementVect, const EntityPreset& preset, const EDirection curDirectionX, const EDirection curDirectionY)
{
	setUpMovementManagerInternal(startPosition, preset);
	mPositionData.mHitbox = Hitbox(mStartPosition, preset.mWidth, preset.mHeight);
	mMovementData.mCurDirection = curDirectionX;
	mMovementData.mCurDirectionY = curDirectionY;
	mMovementData.mBaseMovementVect2 = movementVect;
	mMovementData.mCurMovementVect2 = movementVect;
	mAttemptMove.mWantToMoveTo = mPositionData.mHitbox.getTopLeft();
}

void MovementManager::setUpMovementManagerInternal(const Vect2 startPosition, const EntityPreset& preset)
{
	mStartPosition							=	startPosition;
	mCheckpointPosition						=	startPosition;
	mPositionData.mLastFramePosition		=	startPosition;

	mInputDriven							=   preset.mInputDriven;
	mMovementData.setUp(preset.mvMovementCodes, preset.mvMovementCodes[0], preset.mMovementCodeInterval, preset.mCharacterMode);
	mMovementData.mMovementAutoMoveRule     =	preset.mAutoMoveRule;
	mCalcXDirection							=	preset.mCalcXDirection;
	mMovementData.mBaseMovementVect2		=	preset.mMovementVect2;
	mMovementData.mCurMovementVect2			=	preset.mMovementVect2;

	mJumpingData.mJumpDistance				=	preset.mJumpDistance;
	mJumpingData.mNumCurJumps				=	0;
	mJumpingData.mNumMaxJumps				=	1;

	mShouldTrap								=   preset.mShouldTrap;
	mMovementData.mUseMovementEffect		=	preset.mUseMovementEffect;

	mMovementData.mPath						=	preset.mMovementPath;
	mPositionData.mOriginalHitboxEdges		=	preset.mHitboxEdges;
	mPositionData.mCurHitboxEdges			=	preset.mHitboxEdges;
}




EEntityMovements MovementManager::getMovementCode() const { return mMovementData.getCurMovementCode(); }

void MovementManager::setNextMovementState(const EMovementStateIndex nextMovementState) { mNextMovementState = nextMovementState; }

void MovementManager::setMovementState(const EMovementStateIndex newState)
{
	if (mMovementData.getCharacterMode() == ECharacterModes_STATIC)
	{
		return;
	}
	if (mCurMovementState != newState)
	{
		mCurMovementState = newState;
		mvpMovementStates[mCurMovementState]->startedState();
	}
	mNextMovementState = EMovementStateIndex_INVALID;
}

void MovementManager::setMovementStateToCharacterMode()
{
	mMoveHorizontal = true;
	switch (getMovementCode())
	{
	case EEntityMovements_FLY:
		setMovementState(EMovementStateIndex_FLYING);
		mMoveHorizontal = false;
		break;
	case EEntityMovements_JUMP:
		// can only jump if on the ground. If not on the ground, finish falling first
		if (mPositionData.mOnGround)
		{
			setMovementState(EMovementStateIndex_JUMPING);
			jump(1.0f);
		}
		else if (!mJumpingData.mAmJump)
		{
			setMovementState(EMovementStateIndex_FALLING);
		}
		break;
	case EEntityMovements_WALK:
		setMovementState(EMovementStateIndex_WALKING);
		break;
	case EEntityMovements_FALL:
		setMovementState(EMovementStateIndex_FALLING);
		mMoveHorizontal = false;
		break;
	case EEntityMovements_NONE:
		// if not on the ground (and not static) finish falling before freezing
		if (mMovementData.getCharacterMode() != ECharacterModes_STATIC && !mPositionData.mOnGround)
		{
			setMovementState(EMovementStateIndex_FALLING);
			mMoveHorizontal = true;
		}
		else
		{
			setMovementState(EMovementStateIndex_STATIONARY);
			mMoveHorizontal = false;
		}
		break;
	default:
		break;
	}
}

std::array<MovementState*, numMovementStates> MovementManager::getMovementStates() const { return mvpMovementStates; }

EMovementStateIndex MovementManager::getCurMovementState() const { return mCurMovementState; }


void MovementManager::setCheckpointStats()
{
	mMovementData.setCheckpointStats();
	mCheckpointPosition = mPositionData.mHitbox.getTopLeft();
}

void MovementManager::resetStats()
{
	mPositionData.mHitbox.setTopLeft(mStartPosition);
	mJumpingData.stopJump();

	mPositionData.mOnGround					=	false;
	mPositionData.mCurGroundMovementEffect	=   0;
	mPositionData.mvCurGroundCharacteristics.clear();

	mMovementData.mCurDirection				=	EDirection_LEFT;
	mMovementData.mLastFrameDirection       =	EDirection_LEFT;
	mMovementData.mCurDirectionY			=	EDirection_DOWN;
	mMovementData.mLastFrameDirectionY      =	EDirection_DOWN;

	mIsTrapped								=	false;
	mCollidedThisFrame						=	false;
	mTimeOfLastDirSwitch					=	std::chrono::high_resolution_clock::now() - std::chrono::milliseconds(mTrapTimeTriggerMS);
	mReceivedInputThisFrame					=	false;
	
	mMovementData.resetStats();
	clearAirVentLaunch();
}

void MovementManager::resetToCheckpoint()
{
	mPositionData.mHitbox.setTopLeft(mCheckpointPosition);
	mJumpingData.stopJump();

	mPositionData.mOnGround						=	false;
	mPositionData.mCurGroundMovementEffect		=	0;
	mPositionData.mvCurGroundCharacteristics.clear();

	mMovementData.mCurDirection					=	EDirection_LEFT;
	mMovementData.mLastFrameDirection		    =	EDirection_LEFT;
	mMovementData.mCurDirectionY				=	EDirection_DOWN;
	mMovementData.mLastFrameDirectionY			=	EDirection_DOWN;

	mIsTrapped									=	false;
	mCollidedThisFrame							=	false;
	mReceivedInputThisFrame						=	false;
	mTimeOfLastDirSwitch						=	std::chrono::high_resolution_clock::now() - std::chrono::milliseconds(mTrapTimeTriggerMS);

	mMovementData.resetCheckpoint();
	clearAirVentLaunch();
}



void MovementManager::preTick()
{
	mNextMovementState					= mCurMovementState;
	mCollidedThisFrame					= false;
	mSwappedDirThisFrame				= false;
	
	if (mIsTrapped)
	{
		TimeInfo timeInfo = TimeInfo(mTimeOfLastDirSwitch);
		mIsTrapped = !timerDone(timeInfo.mDuration, .25f); // less than 1/4 second has passed, stay trapped
	}
	
	mPositionData.mLastFramePosition	= mPositionData.mHitbox.getTopLeft();

	if (mPositionData.mOnGround and !mJumpingData.mAmJump)
	{
		mJumpingData.mNumCurJumps = 0;
	}

	mCurHitboxEdgesIntervalLeft -= 1;
	if (mCurHitboxEdgesIntervalLeft <= 0)
	{
		resetCurHitboxEdges();
	}
}

void MovementManager::tick() 
{
	if (!mIsTrapped)
	{
		calcMovement();
	}
}

void MovementManager::postTick(bool useCharacterCodeForNextState)
{
	mMovementData.updateCharacterMode();
	if (mMovementData.getCharacterMode() == ECharacterModes_STATIC)
	{
		return;
	}

	// update movement state
	mMovementData.updateCurMovementCode(mPositionData.mOnGround);
	if (useCharacterCodeForNextState)
	{
		setMovementStateToCharacterMode();
	}
	else if (mCurMovementState != mNextMovementState && mNextMovementState != EMovementStateIndex_INVALID)
	{
		setMovementState(mNextMovementState);
	}

	// update direction
	if (mCalcXDirection)
	{
		calculateXDirection();
	}
	mMovementData.mLastFrameDirection = mMovementData.mCurDirection;
	mMovementData.mLastFrameDirectionY = mMovementData.mCurDirectionY;
	mLastMovementState = mCurMovementState;
	switch (mMovementData.getCurMovementCode())
	{
	case EEntityMovements_NONE:
	case EEntityMovements_FLY:
		return;

	default:
		calculateYDirection();
		break;
	}

	// update ground info
	if (!mPositionData.mOnGround)
	{
		mPositionData.mCurGroundMovementEffect = 0;
		mPositionData.mvCurGroundCharacteristics.clear();
	}
}



void MovementManager::calcMovement()
{
	// static entity
	if (mMovementData.getCharacterMode() == ECharacterModes_STATIC)
	{
		mAttemptMove.mWantToMoveTo = mPositionData.mHitbox.getTopLeft();
		mAttemptMove.mMoveTo = mPositionData.mHitbox.getTopLeft();
		return;
	}

	// Dynamic Entity

	mvpMovementStates[mCurMovementState]->tickUpdate(mMoveHorizontal);

	if (mAirVentPhase == AirVentPhase::Rising && !mAirVentFinishPending)
	{
		const int rise = consumeAirVentRise();
		mAttemptMove.mWantToMoveTo.setY(mPositionData.mHitbox.getTopLeft().getY() - rise);
	}


	// Transition states if needed.
	if (mMovementData.getCurMovementCode() == EEntityMovements_FLY)
	{
		return;
	}
	else if (mCurMovementState == EMovementStateIndex_JUMPING)
	{
		// Is jump over, start falling
		if (((JumpingState*)mvpMovementStates[mCurMovementState])->isOver())
		{
			setMovementState(EMovementStateIndex_FALLING);
		}
	}
	else if (mPositionData.mOnGround && mCurMovementState == EMovementStateIndex_FALLING)
	{
		setMovementState(EMovementStateIndex_STANDING);
	}
	else if (!mPositionData.mOnGround)// falling
	{
		setMovementState(EMovementStateIndex_FALLING);
	}
}

void MovementManager::move() { mPositionData.mHitbox.setTopLeft(mAttemptMove.mMoveTo); }

void MovementManager::moveToWantToMoveTo()  { mPositionData.mHitbox.setTopLeft(mAttemptMove.mWantToMoveTo); }


void MovementManager::push(const int changeMovement, const EDirection newDirection)
{
	int movementX = 0;
	int movementY = 0;
	switch (newDirection)
	{
	case EDirection_UP:
		movementY = -changeMovement - mMovementData.mBaseMovementVect2.getY();
		mMovementData.mCurDirectionY = newDirection;
		break;
	case EDirection_DOWN:
		movementY = changeMovement;
		mMovementData.mCurDirectionY = newDirection;
		break;
	case EDirection_LEFT:
		movementX = -changeMovement;
		mMovementData.mCurDirection = newDirection;
		break;
	default:
		movementX = changeMovement;
		mMovementData.mCurDirection = newDirection;
		break;
	}

	mPositionData.mHitbox.updateTopLeft(Vect2(movementX, movementY));
}

void MovementManager::clearAirVentLaunch()
{
	mAirVentPhase = AirVentPhase::None;
	mAirVentHeight = 0;
	mAirVentFrames = 0;
	mAirVentFrameIndex = 0;
	mAirVentFinishPending = false;
	mAirVentWaitForFall = false;
}

void MovementManager::releaseGroundForAirVent()
{
	setOnGroundFalse();
	((JumpingState*)mvpMovementStates[EMovementStateIndex_JUMPING])->endJump();
	mMovementData.mCurDirectionY = EDirection_UP;
	setMovementState(EMovementStateIndex_FALLING);
}

void MovementManager::beginAirVentLaunch(const int height, const int frames)
{
	if (height <= 0 || frames <= 0 || mAirVentPhase == AirVentPhase::Rising || mAirVentFinishPending)
	{
		return;
	}
	mAirVentPhase = AirVentPhase::Rising;
	mAirVentHeight = height;
	mAirVentFrames = frames;
	mAirVentFrameIndex = 0;
	mAirVentFinishPending = false;
	mAirVentWaitForFall = false;
	releaseGroundForAirVent();
}

int MovementManager::consumeAirVentRise()
{
	if (mAirVentPhase != AirVentPhase::Rising || mAirVentFinishPending)
	{
		return 0;
	}
	const int rise = airVentRiseStep(mAirVentHeight, mAirVentFrameIndex, mAirVentFrames);
	mAirVentFrameIndex += 1;
	mMovementData.mCurDirectionY = EDirection_UP;
	mPositionData.mOnGround = false;
	if (mAirVentFrameIndex >= mAirVentFrames)
	{
		mAirVentFinishPending = true;
	}
	return rise;
}

bool MovementManager::finishAirVentRise()
{
	if (!mAirVentFinishPending)
	{
		return false;
	}
	mAirVentFinishPending = false;
	mAirVentPhase = AirVentPhase::None;
	mAirVentWaitForFall = true;
	return true;
}

void MovementManager::clearAirVentWait(const bool touching, const bool onGround)
{
	if (mAirVentWaitForFall && (!touching || onGround))
	{
		mAirVentWaitForFall = false;
	}
}

bool MovementManager::airVentWaitingToFall() const { return mAirVentWaitForFall; }

bool MovementManager::wantsAirVentLaunch() const
{
	if (mAirVentPhase == AirVentPhase::Rising || mAirVentFinishPending || mAirVentWaitForFall)
	{
		return false;
	}
	return true;
}

void MovementManager::collided(const EDirection directionOfCollision)
{
	if (mMovementData.getCurMovementCode() == EEntityMovements_FALL || mCollidedThisFrame)
	{
		return;
	}
	if (mIsTrapped)
	{
		return;
	}

	// Face away from the blocked side. A toggle would reverse again on the next
	// blocked frame, and two reversals inside a quarter second pause movement.
	bool relevant = false;
	switch (mMovementData.mPath)
	{
	case EEntityMovementPath_HORIZONTAL:
	case EEntityMovementPath_HORIZONTAL_CAN_FALL:
		if (directionOfCollision == EDirection_LEFT || directionOfCollision == EDirection_RIGHT)
		{
			relevant = true;
			const EDirection away = returnOppositeDirection(directionOfCollision);
			if (mMovementData.mCurDirection != away)
			{
				mSwappedDirThisFrame = true;
				mMovementData.mCurDirection = away;
			}
		}
		break;

	case EEntityMovementPath_VERTICAL:
		if (directionOfCollision == EDirection_UP || directionOfCollision == EDirection_DOWN)
		{
			relevant = true;
			const EDirection away = returnOppositeDirection(directionOfCollision);
			if (mMovementData.mCurDirectionY != away)
			{
				mSwappedDirThisFrame = true;
				mMovementData.mCurDirectionY = away;
			}
		}
		else if (directionOfCollision == EDirection_LEFT || directionOfCollision == EDirection_RIGHT)
		{
			// A side bump still reverses the patrol, once. Remember the horizontal
			// facing so a body that does not travel on X is not bumped again next frame.
			relevant = true;
			const EDirection away = returnOppositeDirection(directionOfCollision);
			if (mMovementData.mCurDirection != away)
			{
				mSwappedDirThisFrame = true;
				mMovementData.mCurDirection = away;
				mMovementData.mCurDirectionY = returnOppositeDirection(mMovementData.mCurDirectionY);
			}
		}
		break;

	case EEntityMovementPath_DIAGONAL:
		switch (directionOfCollision)
		{
		case EDirection_LEFT:
		case EDirection_RIGHT:
			relevant = true;
			mMovementData.mCurDirection = returnOppositeDirection(directionOfCollision);
			break;
		case EDirection_UP:
		case EDirection_DOWN:
			relevant = true;
			mMovementData.mCurDirectionY = returnOppositeDirection(directionOfCollision);
			break;
		default:
			SDL_assert(false);
			break;
		}
		break;

	default:
		break;
	}

	if (relevant)
	{
		mCollidedThisFrame = true;
		if (mShouldTrap)
		{
			TimeInfo timeInfo = TimeInfo(mTimeOfLastDirSwitch);
			mIsTrapped = !timerDone(timeInfo.mDuration, .25f); // less than 1/4 second has passed, set trapped
			mTimeOfLastDirSwitch = std::chrono::high_resolution_clock::now();
		}
	}
}


void MovementManager::useInput(const std::vector <KeyData>& vEventVect, const bool useHorizontalInput, const bool canWallJump)
{
	// Ignore input while in the walljump
	if (mCurMovementState == EMovementStateIndex_JUMPING and mJumpingData.mAmWallJump) 
	{
		return;
	}
		

	mReceivedInputThisFrame = false;
	mMovementData.mCurDirection = EDirection_NONE;
	for (int count = 0; count < vEventVect.size(); count++)
	{
		switch (vEventVect[count].mKey)
		{
		case EKeyboardInput_LEFT:
		case EKeyboardInput_A:
			if (useHorizontalInput)
			{
				left();
				mReceivedInputThisFrame = true;
			}
			break;

		case EKeyboardInput_RIGHT:
		case EKeyboardInput_D:
			if (useHorizontalInput)
			{
				right();
				mReceivedInputThisFrame = true;
			}
			break;

		case EKeyboardInput_UP:
		case EKeyboardInput_W:
		case EKeyboardInput_SPACE_BAR:
			if (vEventVect[count].mRepeat == 2)  // Only jump when key pressed down for at least 2 frames.
			{
				if (canWallJump) 
				{
					startWallJump();
				}
				else 
				{
					jump(1.0f);
				}
				
				mReceivedInputThisFrame = true;
			}
			break;

		default:
			break;
		}
	}

	// if input driven, haven't received input, are on the ground and haven't just started jumping
	if (mInputDriven && !mReceivedInputThisFrame && mPositionData.mOnGround && !(mCurMovementState == EMovementStateIndex_JUMPING && 
			(mvpMovementStates[EMovementStateIndex_JUMPING]->mFramesInState < 2)))
	{	
		// Transition to standing
		setMovementState(EMovementStateIndex_STANDING);
	}
}


void MovementManager::setOnGroundFalse()
{
	mPositionData.mOnGround = false;
	mPositionData.mCurGroundMovementEffect  = 0;
	mPositionData.mvCurGroundCharacteristics.clear();
}

void MovementManager::setOnGroundTrue(const int curGroundMovementEffect, const std::vector <EEntityCharacteristicsTypes> curGroundCharacteristics, const EEntityEdgeType curGroundTop)
{
	if (getMovementCode() == EEntityMovements_NONE && mMovementData.getCharacterMode() == ECharacterModes_STATIC)
	{
		return;
	}
	
	mPositionData.mOnGround = true;
	mPositionData.mCurGroundMovementEffect   = curGroundMovementEffect;
	mPositionData.mvCurGroundCharacteristics = curGroundCharacteristics;
	mPositionData.mCurGroundTop              = curGroundTop;

	if (getMovementCode() == EEntityMovements_FLY)
	{
		return;
	}

	if (mCurMovementState == EMovementStateIndex_JUMPING && (mvpMovementStates[EMovementStateIndex_JUMPING]->mFramesInState < 2))
	{
		// keep jumping
	}
	else
	{
		mJumpingData.stopJump();
	}
	


	if (mInputDriven)
	{
		if (mReceivedInputThisFrame)
		{
			setMovementState(EMovementStateIndex_WALKING);
		}
		else
		{
			setMovementState(EMovementStateIndex_STANDING);
		}
	}
}

bool MovementManager::isOnGround() const { return mPositionData.mOnGround; }

int MovementManager::getMovementEffect() const { return mPositionData.mCurGroundMovementEffect; }

bool MovementManager::inGroundCharacteristics(const EEntityCharacteristicsTypes type) const { return mPositionData.inGroundCharacteristics(type); }


bool MovementManager::inJump() const { return mJumpingData.mAmJump; }

void MovementManager::jump(float jumpMultiplier)
{
	if (std::find(mPositionData.mvCurGroundCharacteristics.begin(), mPositionData.mvCurGroundCharacteristics.end(), EEntityCharacteristicsTypes_MAGNETIC) != mPositionData.mvCurGroundCharacteristics.end())
	{
		return; // on magnetic
	}

	bool jump = false;
	switch (mCurMovementState) 
	{
	case EMovementStateIndex_STANDING:
	case EMovementStateIndex_WALKING:
	case EMovementStateIndex_JUMPING:
		jump = true;
		setMovementState(EMovementStateIndex_JUMPING);
		break;
	case EMovementStateIndex_FALLING:
		if (((FallingState*)mvpMovementStates[mCurMovementState])->canJump() or mPositionData.mOnGround)
		{
			jump = true;
			setMovementState(EMovementStateIndex_JUMPING);
		}
		break;
	default:
		break;
	}

	if (jump)
	{
		((JumpingState*)mvpMovementStates[mCurMovementState])->startJump(jumpMultiplier);
	}
}

bool MovementManager::collideWithBouncy()
{
	setMovementState(EMovementStateIndex_JUMPING);

	if (getMovementCode() == EEntityMovements_JUMP or getMovementCode() == EEntityMovements_WALK_AND_JUMP)
	{
		((JumpingState*)mvpMovementStates[mCurMovementState])->startJump(3.0f);

	}
	else
	{
		((JumpingState*)mvpMovementStates[mCurMovementState])->startJump(1.5f);
	}
	return true;
}

void MovementManager::startWallJump()
{
	setMovementState(EMovementStateIndex_JUMPING);
	((JumpingState*)mvpMovementStates[mCurMovementState])->startWallJump();
}

int MovementManager::getCurJumps() { return mJumpingData.mNumCurJumps; }

void MovementManager::setMaxJumps(int maxJumps) { mJumpingData.mNumMaxJumps = maxJumps; }



void MovementManager::left()
{
	// First frame, just switch direction
	mMovementData.mCurDirection = EDirection_NONE;
	if (mPositionData.mFacing != EDirection_LEFT)
	{
		mPositionData.mFacing = EDirection_LEFT;
		return;
	}
	
	// Second frame on, start moving.
	if (mCurMovementState == EMovementStateIndex_STANDING)
	{
		setMovementState(EMovementStateIndex_WALKING);
	}
	
	mMovementData.mCurDirection = EDirection_LEFT;
	
}

void MovementManager::right()
{
	// First frame, just switch direction
	mMovementData.mCurDirection = EDirection_NONE;
	if (mPositionData.mFacing != EDirection_RIGHT)
	{
		mPositionData.mFacing = EDirection_RIGHT;
		return;
	}

	// Second frame on, start moving.
	if (mCurMovementState == EMovementStateIndex_STANDING)
	{
		setMovementState(EMovementStateIndex_WALKING);
	}
	
	mMovementData.mCurDirection = EDirection_RIGHT;
}

int MovementManager::getXChange() const { return mPositionData.mHitbox.getTopLeft().getX() - mPositionData.mLastFramePosition.getX(); }

int MovementManager::getYChange() const { return mPositionData.mHitbox.getTopLeft().getY() - mPositionData.mLastFramePosition.getY(); }

Vect2 MovementManager::getMovementVect2() const { return mMovementData.mCurMovementVect2; }

Hitbox& MovementManager::getHitbox() { return mPositionData.mHitbox; }


EDirection MovementManager::getCurFacingDirection() const { return mPositionData.mFacing; }

void MovementManager::setCurFacingDirection(const EDirection direction) { mPositionData.mFacing = direction; }

EDirection MovementManager::getCurDirection()  const { return mMovementData.mCurDirection; }

EDirection MovementManager::getCurDirectionY()  const { return mMovementData.mCurDirectionY; }

void MovementManager::setCurDirection(const EDirection dir) { mMovementData.mCurDirection = dir; mPositionData.mFacing = dir; }

EDirection MovementManager::getLastFrameDirection() const { return mMovementData.mLastFrameDirection; }

EDirection MovementManager::getLastFrameDirectionY() const { return mMovementData.mLastFrameDirectionY; }

bool MovementManager::getDidSwitchedDir() const { return mSwappedDirThisFrame; }

void MovementManager::calculateXDirection()
{
	if (mPositionData.mHitbox.getTopLeft().getX() > mPositionData.mLastFramePosition.getX())
	{
		mMovementData.mCurDirection = EDirection_RIGHT;
	}
	else if (mPositionData.mHitbox.getTopLeft().getX() == mPositionData.mLastFramePosition.getX())
	{
		mMovementData.mCurDirection = EDirection_NONE;
	}
	else
	{
		mMovementData.mCurDirection = EDirection_LEFT;
	}
}

void MovementManager::calculateYDirection()
{
	if (mInputDriven)
	{
		return;
	}


	if (mPositionData.mHitbox.getTopLeft().getY() > mPositionData.mLastFramePosition.getY())
	{
		mMovementData.mCurDirectionY = EDirection_DOWN;
	}
	else if (mPositionData.mHitbox.getTopLeft().getY() == mPositionData.mLastFramePosition.getY())
	{
		if (mMovementData.mPath == EEntityMovementPath_VERTICAL)
		{
			// pass
		}
		else
		{
			mMovementData.mCurDirectionY = EDirection_NONE;
		}
	}
	else
	{
		mMovementData.mCurDirectionY = EDirection_UP;
	}
}


void MovementManager::setNextCharacterMode(const ECharacterModes nextCharacterMode) {  mMovementData.setNextCharacterMode(nextCharacterMode);  }


ECharacterModes MovementManager::getCurMode() const { return mMovementData.getCharacterMode(); }

EEntityMovementPath MovementManager::getPath() const { return mMovementData.mPath; }



HitboxEdges MovementManager::getHitboxEdges() const { return mPositionData.mCurHitboxEdges; }

void MovementManager::setCurHitboxEdges(const HitboxEdges& edges, int interval)
{
	mPositionData.mCurHitboxEdges = edges;
	mCurHitboxEdgesInterval		  = interval;
	mCurHitboxEdgesIntervalLeft   = interval;
	mHaveStatusEffect             = true;
}

void MovementManager::permSetHitboxEdges(const HitboxEdges& edges)
{
	mPositionData.mOriginalHitboxEdges = edges;
	mPositionData.mCurHitboxEdges      = edges;
}

void MovementManager::resetCurHitboxEdges()
{
	mPositionData.mCurHitboxEdges = mPositionData.mOriginalHitboxEdges;
	mHaveStatusEffect			  = false;
}

EEntityEdgeType MovementManager::getEdgeType(const EBoxSide boxSide) const
{
	switch (boxSide) 
	{
	case EBoxSide_TOP:		return mPositionData.mCurHitboxEdges.mTop;
	case EBoxSide_BOTTOM:	return mPositionData.mCurHitboxEdges.mBottom;
	case EBoxSide_LEFT:		return mPositionData.mCurHitboxEdges.mLeft;
	case EBoxSide_RIGHT:	return mPositionData.mCurHitboxEdges.mRight;
	default:
		SDL_assert(false);
		return EEntityEdgeType_INVALID;
	}
}


bool MovementManager::haveStatusEffect() { return mHaveStatusEffect;  }


void MovementManager::setStartPosition(const Vect2 newStartingPosition) { mStartPosition = newStartingPosition; }


AttemptMove& MovementManager::getAttemptMove() { return mAttemptMove; }


bool MovementManager::getReceivedInputThisFrame() const { return mReceivedInputThisFrame; }

void MovementManager::printState() const { mvpMovementStates[mCurMovementState]->printState(); }