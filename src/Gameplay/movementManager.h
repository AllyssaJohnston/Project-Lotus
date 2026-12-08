#pragma once
#include <array>
#include <vector>
#include <cmath>
#include <chrono>
#include "globals.h"
#include "helpers.h"
#include "entityPresets.h"
#include "movementHelpers.h"
#include "movementState.h"
#include "movementStanding.h"
#include "movementWalk.h"
#include "movementJump.h"
#include "movementFalling.h"
#include "movementFly.h"
#include "movementStationary.h"
#include "keyboard.h"
#include "physicsWorld.h"


const int numMovementStates = 6;

class MovementManager 
{
private:

	Vect2 mStartPosition{ Vect2() };
	Vect2 mCheckpointPosition{ Vect2() };

	std::array<MovementState*, numMovementStates> mvpMovementStates{};
	EMovementStateIndex mCurMovementState{  EMovementStateIndex_STANDING };
	EMovementStateIndex mLastMovementState{ EMovementStateIndex_STANDING };
	EMovementStateIndex mNextMovementState{ EMovementStateIndex_INVALID };

	PositionData		mPositionData{ PositionData() };
	MovementData		mMovementData{ MovementData() };
	JumpingData			mJumpingData{ JumpingData() };
	AttemptMove         mAttemptMove{ AttemptMove() };

	int                 mCurHitboxEdgesInterval{	 0 };
	int                 mCurHitboxEdgesIntervalLeft{ 0 };

	int	const			mCurVect2Interval{			 5 };
	int					mCurVect2IntervalLeft{		 0 };

	bool				mShouldTrap{ false };
	const float			mTrapTimeTrigger{			 .25f };
	const int			mTrapTimeTriggerMS{			 251 };
	bool				mIsTrapped{					 false };
	bool				mCollidedThisFrame{			 false };
	bool			    mSwappedDirThisFrame{		 false };
	std::chrono::time_point<std::chrono::steady_clock> mTimeOfLastDirSwitch{ std::chrono::high_resolution_clock::now() - std::chrono::milliseconds(mTrapTimeTriggerMS) };

	bool				mReceivedInputThisFrame{	 false };
	bool				mInputDriven{				 false };

	bool				mMoveHorizontal{			 true };
	bool				mAutoMove{					 false };
	Vect2				mAutoMoveVect2{				 Vect2(0, 0) };
	bool				mCalcXDirection{			 false };

	bool				mHaveStatusEffect{			 false };

	enum class AirVentPhase
	{
		None,
		Rising
	};

	AirVentPhase		mAirVentPhase{ AirVentPhase::None };
	int					mAirVentHeight{ 0 };
	int					mAirVentFrames{ 0 };
	int					mAirVentFrameIndex{ 0 };
	bool				mAirVentFinishPending{ false };
	bool				mAirVentWaitForFall{ false };

public:
	MovementManager();
	~MovementManager();

	void setupMovementManager(const Vect2 startPosition, const EntityPreset& preset);
	void setupMovementManager(const Vect2 startPosition, const EntityPreset& preset, const EDirection curDirection);
	void setupMovementManager(const Vect2 startPosition, const EntityPreset& preset, const int widthInput, const int heightInput);
	void setupMovementManager(const Vect2 startPosition, const EntityPreset& preset, const EEntityMovementPath path, const EDirection curDirection, const int widthInput, const int heightInput);
	void setupMovementManager(const Vect2 startPosition, const Vect2 movementVect, const EntityPreset& preset, const EDirection curDirectionX, const EDirection curDirectionY);

	void setNextCharacterMode(const ECharacterModes nextCharacterCode);
	void setNextMovementState(const EMovementStateIndex nextMovementState);

	std::array<MovementState*, numMovementStates> getMovementStates() const;
	EMovementStateIndex getCurMovementState() const;

	void setCheckpointStats();
	void resetStats();
	void resetToCheckpoint();


	void preTick();
	void tick();
	void postTick(bool useCharacterCodeForNextState);


	void useInput(const std::vector<KeyData>& vEventVect, const bool useHorizontalInput, const bool canWallJump);


	void moveToWantToMoveTo();

	void push(const int changeMovement, const EDirection givenDirection);
	
	void collided(const EDirection direction);

	// Upward wind. Height is pixels, frames is how long the rise takes.
	// A launch in progress does not start again. The next one waits until the
	// player has fallen from the top of this rise.
	void beginAirVentLaunch(const int height, const int frames);
	int consumeAirVentRise();
	bool finishAirVentRise();
	void clearAirVentWait(const bool touching, const bool onGround);
	bool airVentWaitingToFall() const;
	bool wantsAirVentLaunch() const;


	void setOnGroundFalse();
	void setOnGroundTrue(const int curGroundMovementEffect, const std::vector<EEntityCharacteristicsTypes> vCurGroundCharacteristics, const EEntityEdgeType curGroundTop);

	bool isOnGround() const;
	int getMovementEffect() const;
	bool inGroundCharacteristics(const EEntityCharacteristicsTypes type) const;
		

	bool inJump() const;
	bool collideWithBouncy();
	void startWallJump();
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

	EDirection getLastFrameDirection() const;
	EDirection getLastFrameDirectionY() const;

	bool getDidSwitchedDir() const;

	
	EEntityMovements getMovementCode() const;
	EEntityMovementPath getPath() const;
	ECharacterModes getCurMode() const;


	HitboxEdges getHitboxEdges() const;
	void setCurHitboxEdges(const HitboxEdges& edges, const int interval);
	void permSetHitboxEdges(const HitboxEdges& edges);
	void resetCurHitboxEdges();

	EEntityEdgeType getEdgeType(const EBoxSide boxSide) const;


	bool haveStatusEffect();


	void setStartPosition(const Vect2 newStartingPosition);

	
	AttemptMove& getAttemptMove();


	bool getReceivedInputThisFrame() const;

	void printState() const;

private:
	void setUpMovementManagerInternal(const Vect2 startPosition, const EntityPreset& preset);

	void setMovementState(const EMovementStateIndex index);
	void setMovementStateToCharacterMode();
	
	void clearAirVentLaunch();
	void releaseGroundForAirVent();

	void calcMovement();
	void move();

	void calculateXDirection();
	void calculateYDirection();

	void left();
	void right();

	void setCurDirection(const EDirection dir);

	void jump(const float jumpMultipler);
};