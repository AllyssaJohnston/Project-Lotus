#pragma once
#include "hitbox.h"
#include <box2d/id.h>
#include <memory>
#include <string>
#include <vector>
#include <sstream>

class Entity;


// One static shape. The pointer stays valid until the world is destroyed.
// A platform with a NON_EXISTENT edge still has one volume. The compare
// treats that side as non-solid, which matches Hitbox::separate.
struct PhysicsShapeRecord
{
	Entity* mpEntity = nullptr;
	Hitbox mHitbox;
	HitboxEdges mEdges;
	bool mIsLevelBound = false;
	// Overlaps, and does not stop a sweep or support feet.
	bool mSensor = false;
	// Upward wind. A player sweep can stop on it. Other sweeps still pass through.
	bool mUpdraft = false;

	~PhysicsShapeRecord();
};

// Owner pointer plus the side Hitbox::separate would report for the query.
struct PhysicsContactId
{
	const void* mpOwner = nullptr;
	EBoxSide mSide = EBoxSide_INVALID;

	~PhysicsContactId();
};

// What a static contact should do to the kinematic mover.
// Hazard resistances stay with willKillCharacter; mKillsMover only means the edge can kill.
struct StaticContactEffects
{
	bool mGround = false;
	bool mWallJump = false;
	bool mSolid = false;
	bool mKillsMover = false;
	bool mCrumble = false;
	bool mBouncy = false;
	bool mTeleporter = false;
	bool mGate = false;
	bool mTargetGate = false;
	// Standing on a weight-sensitive top. The plate stays solid.
	bool mWeightPlate = false;
};

struct KinematicContact
{
	const PhysicsShapeRecord* mpShape = nullptr;
	EBoxSide mSide = EBoxSide_INVALID;

	~KinematicContact();
};

struct KinematicMove
{
	Hitbox mResolved;
	std::vector<KinematicContact> mvContacts;
};

// Return false to ignore a fixture. A null filter blocks on every fixture.
typedef bool (*PhysicsShapeFilter)(const PhysicsShapeRecord& shape, void* context);

// One crate the group slide can push. The caller owns the entity.
struct CrateMover
{
	Entity* mpEntity = nullptr;
	Hitbox mHitbox;
	HitboxEdges mEdges;

	~CrateMover();
};

// A sideways push of the crate touched by the player, the line beside it,
// and the pile resting on that line. mGap is how far the player travels
// before meeting the first crate. The group then moves by mGroupDeltaX,
// and the player by mGap plus that slide.
struct CrateGroupSlide
{
	bool mPushing = false;
	int mGap = 0;
	int mPlayerDeltaX = 0;
	int mGroupDeltaX = 0;
	std::vector<Entity*> mvpGroup;

	~CrateGroupSlide();
};

// A hitbox the slash or a projectile can overlap. Not a solid fixture.
struct OverlapBody
{
	Entity* mpEntity = nullptr;
	Hitbox mHitbox;

	OverlapBody(Entity* pEntity, const Hitbox& hitbox);

	~OverlapBody();
};

struct OverlapQuery
{
	std::vector<const PhysicsShapeRecord*>* mvpHits = nullptr;

	~OverlapQuery();
};

struct PlatformBody
{
	Entity* mpEntity = nullptr;
	b2BodyId mBody{};
	int mWidth = 0;
	int mHeight = 0;

	~PlatformBody();
};

StaticContactEffects effectsForStaticContact(EBoxSide side, EEntityEdgeType edge, EDirection verticalDirection, EEntityCharacterTypes character);

std::vector<Entity*> overlapHitboxes(const Hitbox& query, const std::vector<OverlapBody>& bodies);

// True when the mover is above a weight-sensitive top.
// A side hit and a mover below the plate do not count. The plate itself stays solid.
bool restsOnWeightSensitive(const Hitbox& mover, const Hitbox& plate, EEntityEdgeType plateTop);

// Moves the higher crate up until its bottom sits on the lower crate's top.
// The lower crate stays put. The same center Y treats `current` as the higher crate.
void seatCrateOnSupport(Hitbox& current, Hitbox& other);

// Seats each vertical overlap. A sideways overlap stays put, and the lower crate never moves down.
void settleCrateStacks(const std::vector<Hitbox*>& crates);

bool cratesStackedVertically(const Hitbox& current, const Hitbox& other);

// True when the rider began the frame on the platform top.
// Vertical direction UP is a jump and does not count. A NON_EXISTENT top does not count.
// Flush contact counts: the rider bottom is on the platform top, and the rider top is above it.
bool riderStandsOnPlatform(const Hitbox& rider, EDirection riderVertical, const Hitbox& platform, EEntityEdgeType platformTop);

// Direction passed to the platform carry. An active jump is UP so the platform
// does not keep the rider, whether they were standing or walking.
EDirection platformCarryVertical(EDirection vertical, bool jumping);

// When the rider is standing, X is the rider's desired X plus the platform delta,
// and Y puts the feet on the platform's resolved top. The rider's own Y is ignored,
// so a rising platform does not open a gap and a falling one does not add the rider's fall.
// Otherwise the desired top-left is unchanged.
Vect2 carriedRiderTopLeft(const Hitbox& riderStart, Vect2 riderDesiredTopLeft, EDirection riderVertical, const Hitbox& platformStart, const Hitbox& platformResolved, EEntityEdgeType platformTop);

// True when the query overlaps the shape on a side whose edge is solid.
// Level bounds and a null entity are not gameplay contacts.
bool trySolidContact(const Hitbox& query, const PhysicsShapeRecord& shape, PhysicsContactId& out);

// Empty when the two sets are the same, ignoring order and duplicates.
std::string describeStaticContactDifference(std::vector<PhysicsContactId> oldContacts, std::vector<PhysicsContactId> physicsContacts);



bool shapeIsUsed(const PhysicsShapeRecord& shape, PhysicsShapeFilter filter, void* context);

bool skipsSensor(const PhysicsShapeRecord& shape, bool stopOnUpdrafts);

bool faceBlocks(const PhysicsShapeRecord& shape, EBoxSide side, bool stopOnUpdrafts);

bool blockingContact(const Hitbox& query, const PhysicsShapeRecord& shape, EBoxSide& side);

Hitbox pushOutOfSolids(Hitbox mover, const std::vector<const PhysicsShapeRecord*>& vpShapes, PhysicsShapeFilter filter, void* context);

int clipHorizontal(const Hitbox& mover, int deltaX, const std::vector<const PhysicsShapeRecord*>& vpShapes, PhysicsShapeFilter filter, void* context, int bottomChamfer = 0, bool stopOnUpdrafts = false);

int clipVertical(const Hitbox& mover, int deltaY, const std::vector<const PhysicsShapeRecord*>& shapes, PhysicsShapeFilter filter, void* context, bool stopOnUpdrafts = false);

bool contactLess(const PhysicsContactId& a, const PhysicsContactId& b);

bool sameContact(const PhysicsContactId& a, const PhysicsContactId& b);

void normalizeContacts(std::vector<PhysicsContactId>& vContacts);

void appendContacts(std::ostringstream& out, const std::vector<PhysicsContactId>& vContacts);


int positiveDistance(int value);

bool boxesOverlapX(const Hitbox& a, const Hitbox& b);

bool boxesOverlapY(const Hitbox& a, const Hitbox& b);

bool cratesSideBySide(const CrateMover& a, const CrateMover& b);

bool crateRestsOn(const CrateMover& upper, const CrateMover& lower);

// A neighbor counts only when it is in front of the push. The crate under the
// player, behind the contact, stays where it is.
bool crateAhead(const CrateMover& from, const CrateMover& other, bool pushRight);

int clippedDelta(const Hitbox& box, int deltaX, const std::vector<const PhysicsShapeRecord*>& shapes, PhysicsShapeFilter filter, void* context, int bottomChamfer = 0);

int sameDirectionDistance(int travel, int direction);

// Several crates in one column can overlap the player. Keep the ones overlapped
// the most. When that tie is a stack, keep the upper crate so the support stays put.
void keepContactedSeeds(const std::vector<CrateMover>& crates, const Hitbox& player, std::vector<int>& seeds);