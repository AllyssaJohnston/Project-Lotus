#pragma once
#include "hitbox.h"
#include "physicsWorldHelpers.h"
#include "physicsConversion.h"
#include <box2d/id.h>
#include <box2d/box2d.h>
#include <memory>
#include <string>
#include <vector>
#include <algorithm>
#include <sstream>

class Entity;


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
	bool addStaticShape(const Hitbox& hitbox, const HitboxEdges& edges, Entity* entity, bool levelBound, bool sensor = false, bool updraft = false);
	void parkKinematicBody(b2BodyId& body, int& storedWidth, int& storedHeight, const Hitbox& resolved, Vect2 appliedDelta, bool dynamicBody = false, bool lockRotation = false);
	void syncKinematicBody(const Hitbox& resolved, Vect2 appliedDelta);

	b2WorldId mWorld{};
	b2BodyId mMover{};
	int mMoverWidth = 0;
	int mMoverHeight = 0;
	std::vector<std::unique_ptr<PhysicsShapeRecord>> mShapes;
	std::vector<PlatformBody> mvPlatformBodies;
	std::vector<PlatformBody> mvCrateBodies;

	// Crates drop a few pixels into the floor before the push is solved.
	// The bottom corner rides that sink and a small step where two floors meet.
	const int mCrateCornerPixels = 8;
	const int mLevelBoundThicknessPixels = 32;
};

b2AABB aabbFromHitbox(const Hitbox& hitbox);