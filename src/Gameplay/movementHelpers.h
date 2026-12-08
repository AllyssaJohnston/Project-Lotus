#pragma once
#include "globals.h"
#include "helpers.h"
#include "hitbox.h"
#include "loggingManager.h"
#include <iostream>
#include <vector>

enum EMovementAutoMoveRule
{
	EMovementAutoMoveRule_INVALID = -1,
	EMovementAutoMoveRule_USE_FACING_DIRECTION,
	EMovementAutoMoveRule_USE_CUR_DIRECTION,
	EMovementAutoMoveRule_MAX
};

enum EMovementStateIndex 
{ 
	EMovementStateIndex_INVALID = -1,
	EMovementStateIndex_STANDING, 
	EMovementStateIndex_WALKING, 
	EMovementStateIndex_JUMPING, 
	EMovementStateIndex_FLYING, 
	EMovementStateIndex_FALLING,
	EMovementStateIndex_STATIONARY,
	EMovementStateIndex_MAX
};

enum EEntityType
{
	EEntityType_INVALID = -1,
	EEntityType_STATIC,
	EEntityType_NON_STATIC,
	EEntityType_MAX
};

enum ECharacterModes
{
	ECharacterModes_INVALID = -1,
	ECharacterModes_STATIC,
	ECharacterModes_MOVING,
	ECharacterModes_MAX
};

enum EEntityMovements
{
	EEntityMovements_INVALID = -1,
	EEntityMovements_NONE,
	EEntityMovements_INPUT,
	EEntityMovements_FALL,
	EEntityMovements_WALK,
	EEntityMovements_WALK_AND_JUMP,
	EEntityMovements_WALK_AND_HIDE,
	EEntityMovements_WALK_AND_SHOOT,
	EEntityMovements_WALK_AND_LEAVE_TRAIL,
	EEntityMovements_FLY,
	EEntityMovements_JUMP,
	EEntityMovements_WALL_CLIMB,
	EEntityMovements_MAX
};

enum EEntityMovementPath
{
	EEntityMovementPath_INVALID = -1,
	EEntityMovementPath_NONE,
	EEntityMovementPath_HORIZONTAL,
	EEntityMovementPath_HORIZONTAL_CAN_FALL,
	EEntityMovementPath_VERTICAL,
	EEntityMovementPath_DIAGONAL,
	EEntityMovementPath_MAX
};

struct PositionData
{
	Hitbox		mHitbox;
	HitboxEdges mOriginalHitboxEdges;
	HitboxEdges	mCurHitboxEdges;
	
	bool		mOnGround = false;
	std::vector <EEntityCharacteristicsTypes>	mvCurGroundCharacteristics;
	int											mCurGroundMovementEffect	= 0;  // Addition to X velocity
	EEntityEdgeType								mCurGroundTop				= EEntityEdgeType_INVALID;
	
	EDirection  mFacing = EDirection_RIGHT;

	Vect2 mCurPosition;
	Vect2 mLastFramePosition;

	bool inGroundCharacteristics(const EEntityCharacteristicsTypes type) const;
};

class MovementData
{
public:
	EDirection				mCurDirection			= EDirection_NONE;
	EDirection				mCurDirectionY			= EDirection_NONE;

	EDirection				mLastFrameDirection		= EDirection_NONE;
	EDirection				mLastFrameDirectionY	= EDirection_NONE;
	Vect2					mBaseMovementVect2;  // Base velocity of entity
	Vect2					mCurMovementVect2;   // Current base velocity of entity

	const int				mMinFramesToAccelerate	= 120;
	float					mAccelerationY			= 1.0f;

	bool					mUseMovementEffect      = true; // is entity immune to ground movement effects
	EMovementAutoMoveRule	mMovementAutoMoveRule	= EMovementAutoMoveRule_INVALID;
	
	EEntityMovementPath		mPath = EEntityMovementPath_INVALID;

private:
	std::vector<EEntityMovements>	mvMovementCodes;
	EEntityMovements				mOrgMovementCode = EEntityMovements_INVALID;
	EEntityMovements				mCurMovementCode = EEntityMovements_INVALID;
	int								mCurMovementCodeIndex = 0;
	int								mMovementCodeCountDown = -1; //how long before switching movement codes
	int								mMovementCodeInterval = -1;

	EEntityMovements				mCheckpointMovementCode = EEntityMovements_INVALID;
	int								mCheckpointMovementCodeCountDown = -1;

	ECharacterModes					mOriginalCharacterMode = ECharacterModes_INVALID;
	ECharacterModes					mCheckpointCharacterMode = ECharacterModes_INVALID;
	ECharacterModes					mCharacterMode = ECharacterModes_INVALID;
	ECharacterModes					mNextCharacterMode = ECharacterModes_INVALID;

public:
	void setUp(const std::vector<EEntityMovements>& vMovementCodes,  const EEntityMovements& curMovementCode, const int& movementCodeInterval, const ECharacterModes& characterMode);

	ECharacterModes getCharacterMode() const;

	// queue this as the next character mode
	void setNextCharacterMode(ECharacterModes nextCharacterMode);

	// update to nextCharacterMode (if not invalid)
	void updateCharacterMode();

	
	// tick movementCodeCountDown and update the cur movement code if neccessary
	void updateCurMovementCode(const bool onGround);

	EEntityMovements getCurMovementCode() const;


	void resetStats();

	void resetCheckpoint();

	void setCheckpointStats();

private:
	void setCurCharacterMode(const ECharacterModes newMode);


	void setCurMovementCode(const EEntityMovements curCode);

	void tickCurMovementCode();

	void resetMovementCodeCountDown();
};

struct JumpingData
{
	int			mNumCurJumps			= 0;
	int			mNumMaxJumps			= 1;
	int			mJumpDistance			= 0;
	int			mJumpDistanceLeft		= 0;
	bool		mAmJump					= false;
	bool		mAmWallJump				= false;
	EDirection	mWallJumpDirection		= EDirection_NONE;
	void stopJump();
};

struct AttemptMove
{
	Vect2 mWantToMoveTo;
	Vect2 mMoveTo;
	bool mInterrupted = false;

	AttemptMove() { ; }
	AttemptMove(const Vect2 wantToMoveTo) : mWantToMoveTo(wantToMoveTo) { ; }
};