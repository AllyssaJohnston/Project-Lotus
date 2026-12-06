#pragma once
#include "hitbox.h"
#include <box2d/id.h>
#include <memory>
#include <string>
#include <vector>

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

// Pixels to move up on this frame of a rise that covers `height` in `frameCount` frames.
// Steps are non-negative and sum to `height`. Y is down, so the caller subtracts the result.
int airVentRiseStep(int height, int frameIndex, int frameCount);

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

StaticContactEffects effectsForStaticContact(EBoxSide side, EEntityEdgeType edge, EDirection verticalDirection, EEntityCharacterTypes character);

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
	Entity* mEntity = nullptr;
	Hitbox mHitbox;
	HitboxEdges mEdges;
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
	std::vector<Entity*> mGroup;
};

// A hitbox the slash or a projectile can overlap. Not a solid fixture.
struct OverlapBody
{
	Entity* mpEntity = nullptr;
	Hitbox mHitbox;

	OverlapBody(Entity& entity, Hitbox& hitbox);

	~OverlapBody();
};

std::vector<Entity*> overlapHitboxes(const Hitbox& query, const std::vector<OverlapBody>& bodies);

// True when the mover is above a weight-sensitive top.
// A side hit and a mover below the plate do not count. The plate itself stays solid.
bool restsOnWeightSensitive(const Hitbox& mover, const Hitbox& plate, EEntityEdgeType plateTop);

// Moves the higher crate up until its bottom sits on the lower crate's top.
// The lower crate stays put. The same center Y treats `current` as the higher crate.
void seatCrateOnSupport(Hitbox& current, Hitbox& other);

// Seats each vertical overlap. A sideways overlap stays put, and the lower crate never moves down.
void settleCrateStacks(const std::vector<Hitbox*>& crates);

// One Box2D world for the level that is currently playing.
// Empty until create(). Gravity stays zero. Static fixtures do not move.
// The player body is placed by moveKinematic(). A moving platform is placed
// by syncPlatformBody(). A crate is a rotation-locked dynamic body placed by
// syncCrateBody(). Box2D does not solve these contacts. Each move is an
// integer sweep, a rider is carried by carriedRiderTopLeft(), and a sideways
// crate push is one shared slide from resolveCrateGroupSlide(). Enemies and
// projectiles use the same sweep. footHasGround() is the ledge cast.
// Collectibles and wind are sensor volumes from addSensorBox(). An upward
// wind volume stays a sensor. The player sweep can stop on it. A pressure
// plate stays a solid box, and restsOnWeightSensitive() is its trigger.
class PhysicsWorld
{
public:
	PhysicsWorld() = default;
	~PhysicsWorld();

	PhysicsWorld(const PhysicsWorld&) = delete;
	PhysicsWorld& operator=(const PhysicsWorld&) = delete;

	void create();
	void destroy();

	bool isActive() const;
	b2WorldId id() const;
	int shapeCount() const;

	// Static box at the hitbox. Skips a zero-area box and a platform whose
	// four edges are all NON_EXISTENT. entity is stored and not owned.
	bool addStaticBox(const Hitbox& hitbox, const HitboxEdges& edges, Entity* entity);

	// Overlap volume. A sweep passes through it, and it does not support feet.
	// entity is stored and not owned. A zero-area box is skipped.
	// updraft marks an upward wind column the player sweep can stop on.
	bool addSensorBox(const Hitbox& hitbox, Entity* entity, bool updraft = false);

	// Solid left, right, and top walls. The inner faces sit on x = 0, the
	// level's right edge, and y = 0. The bottom is a pit and has no wall.
	void addLevelBounds(const Hitbox& levelHitbox);

	// Shapes whose hitboxes overlap the query. Level bounds are included.
	std::vector<const PhysicsShapeRecord*> overlap(const Hitbox& query) const;

	// Sensor entities whose volumes overlap the query.
	std::vector<Entity*> overlappingSensors(const Hitbox& query) const;

	// Sweep start toward desiredTopLeft. X is clipped first, then Y, so a
	// floor does not steal horizontal speed and a wall does not steal the fall.
	// Does not move a body. stopOnUpdrafts keeps the mover out of upward wind.
	KinematicMove sweepKinematic(const Hitbox& start, Vect2 desiredTopLeft, PhysicsShapeFilter filter, void* context, bool stopOnUpdrafts = false);

	// Sweep, then park the player body on the resolved hitbox.
	KinematicMove moveKinematic(const Hitbox& start, Vect2 desiredTopLeft, PhysicsShapeFilter filter, void* context, bool stopOnUpdrafts = false);

	// Park a kinematic actor other than the player (platform, enemy, projectile).
	// The body is not a sweep fixture. Its shape userData stays null, so overlap
	// keeps reading the static records only.
	b2BodyId syncPlatformBody(Entity* entity, const Hitbox& resolved, Vect2 appliedDelta);
	b2BodyId platformBody(const Entity* entity) const;

	// Rotation-locked dynamic body. Not a sweep fixture.
	b2BodyId syncCrateBody(Entity* entity, const Hitbox& resolved, Vect2 appliedDelta);
	b2BodyId crateBody(const Entity* entity) const;

	// Limit a sideways push by the closest static hit along the group.
	// A slide of zero leaves the crates where they are and stops the player on the first crate.
	// The crate's bottom corner is chamfered, so a floor seam or a small step does not stop the push.
	CrateGroupSlide resolveCrateGroupSlide(const std::vector<CrateMover>& crates, const Hitbox& player, int desiredDeltaX, PhysicsShapeFilter filter, void* context) const;

	// Pixels to move a crate up onto a floor that overlaps only its bottom corner.
	// Zero when the crate is clear, or the overlap is tall enough to be a wall.
	int crateCornerRise(const Hitbox& box, PhysicsShapeFilter filter, void* context) const;

	// True when a solid top continues in front of the feet. The probe sits
	// just past the leading side, `reach` pixels wide and `depth` pixels down.
	// A missing top and a wall whose top is not under the feet do not count.
	bool footHasGround(const Hitbox& body, EDirection facing, int reach, int depth, PhysicsShapeFilter filter, void* context) const;

	// True when a solid top is already under the body, with that top in
	// [feet - 1, feet + depth]. Open air does not count, and neither does a
	// wall beside the feet whose top is not under them.
	bool feetOnGround(const Hitbox& body, int depth, PhysicsShapeFilter filter, void* context) const;

	b2BodyId kinematicBody() const;

private:
	struct PlatformBody
	{
		Entity* mEntity = nullptr;
		b2BodyId mBody{};
		int mWidth = 0;
		int mHeight = 0;
	};

	bool addStaticShape(const Hitbox& hitbox, const HitboxEdges& edges, Entity* entity, bool levelBound, bool sensor = false, bool updraft = false);
	void parkKinematicBody(b2BodyId& body, int& storedWidth, int& storedHeight, const Hitbox& resolved, Vect2 appliedDelta, bool dynamicBody = false, bool lockRotation = false);
	void syncKinematicBody(const Hitbox& resolved, Vect2 appliedDelta);

	b2WorldId mWorld{};
	b2BodyId mMover{};
	int mMoverWidth = 0;
	int mMoverHeight = 0;
	std::vector<std::unique_ptr<PhysicsShapeRecord>> mShapes;
	std::vector<PlatformBody> mPlatformBodies;
	std::vector<PlatformBody> mCrateBodies;
};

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
