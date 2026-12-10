#pragma once
#include <array>
#include <vector>
#include <cmath>
#include <chrono>
#include "globals.h"
#include "helpers.h"
#include "Entities/entityPresets.h"
#include "movementHelpers.h"
#include "movementState.h"
#include "movementStanding.h"
#include "movementWalk.h"
#include "movementJump.h"
#include "movementFalling.h"
#include "movementFly.h"
#include "movementFloat.h"
#include "movementStationary.h"
#include "keyboard.h"
#include "physicsWorld.h"
#include "gtest/gtest_prod.h"


class MovementManager 
{
private:

	Vect2 mStartPosition{ Vect2() };
	Vect2 mCheckpointPosition{ Vect2() };

	PositionData			mPositionData{	PositionData() };
	MovementData			mMovementData{	MovementData() };
	JumpingData				mJumpingData{	JumpingData() };
	AttemptMove				mAttemptMove{	AttemptMove() };
	TrapData				mTrapData{		TrapData() };
	AirVentData				mAirVentData{	AirVentData() };
	NextMovementStateData	mNextStateData{ NextMovementStateData() };

	std::vector<MovementState*> mvpMovementStates = {	new StandingState(	mPositionData, mMovementData, mNextStateData,				mAttemptMove),
														new WalkingState(	mPositionData, mMovementData, mNextStateData,				mAttemptMove),
														new JumpingState(	mPositionData, mMovementData, mNextStateData, mJumpingData,	mAttemptMove),
														new FlyingState(	mPositionData, mMovementData, mNextStateData,				mAttemptMove),
														new FallingState(	mPositionData, mMovementData, mNextStateData,				mAttemptMove),
														new FloatingState(	mPositionData, mMovementData, mNextStateData, mAirVentData, mAttemptMove),
														new StationaryState(mPositionData, mMovementData, mNextStateData,				mAttemptMove) };
	EMovementStateIndex mCurMovementState{  EMovementStateIndex_STANDING };
	EMovementStateIndex mLastMovementState{ EMovementStateIndex_STANDING };

	bool	mReceivedInputThisFrame{	false };
	bool	mInputDriven{				false };

	bool	mMoveHorizontal{			true };
	bool	mAutoMove{					false };
	Vect2	mAutoMoveVect2{				Vect2(0, 0) };
	bool	mCalcXDirection{			false };

public:
	~MovementManager();

	void setupMovementManager(const Vect2 startPosition, const EntityPreset& preset);
	void setupMovementManager(const Vect2 startPosition, const EntityPreset& preset, const EDirection curDirection);
	void setupMovementManager(const Vect2 startPosition, const EntityPreset& preset, const int widthInput, const int heightInput);
	void setupMovementManager(const Vect2 startPosition, const EntityPreset& preset, const EEntityMovementPath path, const EDirection curDirection, const int widthInput, const int heightInput);
	void setupMovementManager(const Vect2 startPosition, const Vect2 movementVect, const EntityPreset& preset, const EDirection curDirectionX, const EDirection curDirectionY);

	void setNextCharacterMode(const ECharacterModes nextCharacterCode);
	void setNextMovementState(const EMovementStateIndex nextMovementState);

	EMovementStateIndex getCurMovementState() const;

	void setCheckpointStats();
	void resetStats();
	void resetToCheckpoint();


	void preTick();
	void tick();
	void postTick(bool useCharacterCodeForNextState);


	void useInput(const std::vector<KeyData>& vEventVect, const bool useHorizontalInput, const bool canWallJump);


	void moveToWantToMoveTo();

	void autoMove();

	void push(const int changeMovement, const EDirection givenDirection);
	
	void collided(const EDirection direction);

	// Upward wind. Height is pixels, frames is how long the rise takes.
	// A launch in progress does not start again. The next one waits until the
	// player has fallen from the top of this rise.
	void queueFloat(const int height, const int frames);
	int getRise() const;
	bool finishFloat();
	void clearFloatWait(const bool touching);
	bool floatWaitingToFall() const;
	bool wantsFloat() const;


	void setOnGroundFalse();
	void setOnGroundTrue(const int curGroundMovementEffect, const std::vector<EEntityCharacteristicsTypes> vCurGroundCharacteristics, const EEntityEdgeType curGroundTop);

	bool isOnGround() const;
	int getMovementEffect() const;
	bool inGroundCharacteristics(const EEntityCharacteristicsTypes type) const;
		

	bool inJump() const;
	bool canJump() const;
	// attempt to start jumping
	void collideWithBouncy();
	
	int getCurJumps();
	void setMaxJumps(const int maxJumps);

	int getXChange() const;
	int getYChange() const;
	Vect2 getMovementVect2() const;
	int getWidth() const;
	int getHeight() const;
	Hitbox& getHitbox();
		

	EDirection getCurFacingDirection() const;
	void setCurFacingDirection(const EDirection direction);
	EDirection getCurDirection() const;
	EDirection getCurDirectionY() const;
	
	EEntityMovements getMovementCode() const;
	EEntityMovementPath getPath() const;
	ECharacterModes getCurMode() const;


	HitboxEdges getHitboxEdges() const;
	void setCurHitboxEdges(const HitboxEdges& edges, const int interval);
	void permSetHitboxEdges(const HitboxEdges& edges);

	EEntityEdgeType getEdgeType(const EBoxSide boxSide) const;

	bool haveStatusEffect() const;


	void setStartPosition(const Vect2 newStartingPosition);

	
	AttemptMove& getAttemptMove();


	bool getReceivedInputThisFrame() const;

	int getNumFramesInState() const;

	void printState() const;

private:
	void setUpMovementManagerInternal(const Vect2 startPosition, const EntityPreset& preset);

	void setMovementState(const EMovementStateIndex index);
	void setMovementStateToCharacterMode();
	void setMovementStateBasedOnCurData();

	void calcMovement();
	void move();

	void calculateXDirection();
	void calculateYDirection();

	void left();
	void right();

	void setCurDirection(const EDirection dir);

	void queueJump(float jumpMultiplier);
	void queueWallJump();

	FRIEND_TEST(PhysicsWorld, JumpStartsFromStandingAndWalking);
};