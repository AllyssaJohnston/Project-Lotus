#include "physicsWorld.h"
#include "physicsConversion.h"
#include <box2d/box2d.h>
#include <algorithm>
#include <sstream>

namespace
{
const int kLevelBoundThicknessPixels = 32;

bool everyEdgeMissing(const HitboxEdges& edges)
{
	return edges.mTop == EEntityEdgeType_NON_EXISTENT
		&& edges.mBottom == EEntityEdgeType_NON_EXISTENT
		&& edges.mLeft == EEntityEdgeType_NON_EXISTENT
		&& edges.mRight == EEntityEdgeType_NON_EXISTENT;
}

EEntityEdgeType edgeOnSide(const HitboxEdges& edges, EBoxSide side)
{
	switch (side)
	{
	case EBoxSide_TOP: return edges.mTop;
	case EBoxSide_BOTTOM: return edges.mBottom;
	case EBoxSide_LEFT: return edges.mLeft;
	case EBoxSide_RIGHT: return edges.mRight;
	default: return EEntityEdgeType_INVALID;
	}
}

b2AABB aabbFromHitbox(const Hitbox& hitbox)
{
	const Vect2 topLeft = hitbox.getTopLeft();
	const Vect2 bottomRight = hitbox.getBottomRight();
	// Game Y grows downward. Box2D's lower bound is the smaller meter Y,
	// which is the game bottom.
	const b2Vec2 lower = pixelsToMeters(Vect2(topLeft.getX(), bottomRight.getY()));
	const b2Vec2 upper = pixelsToMeters(Vect2(bottomRight.getX(), topLeft.getY()));
	return { lower, upper };
}

struct OverlapQuery
{
	std::vector<const PhysicsShapeRecord*>* mHits = nullptr;
};

const char* sideName(EBoxSide side)
{
	switch (side)
	{
	case EBoxSide_TOP: return "TOP";
	case EBoxSide_BOTTOM: return "BOTTOM";
	case EBoxSide_LEFT: return "LEFT";
	case EBoxSide_RIGHT: return "RIGHT";
	default: return "INVALID";
	}
}

bool shapeIsUsed(const PhysicsShapeRecord& shape, PhysicsShapeFilter filter, void* context)
{
	return filter == nullptr || filter(shape, context);
}

bool skipsSensor(const PhysicsShapeRecord& shape, bool stopOnUpdrafts)
{
	if (!shape.mSensor)
	{
		return false;
	}
	return !(stopOnUpdrafts && shape.mUpdraft);
}

bool faceBlocks(const PhysicsShapeRecord& shape, EBoxSide side, bool stopOnUpdrafts)
{
	if (stopOnUpdrafts && shape.mUpdraft)
	{
		return true;
	}
	return edgeOnSide(shape.mEdges, side) != EEntityEdgeType_NON_EXISTENT;
}

bool blockingContact(const Hitbox& query, const PhysicsShapeRecord& shape, EBoxSide& side)
{
	if (shape.mSensor || !query.overlap(shape.mHitbox))
	{
		return false;
	}
	Hitbox queryCopy = query;
	Hitbox shapeCopy = shape.mHitbox;
	side = queryCopy.separate(shapeCopy, false);
	return edgeOnSide(shape.mEdges, side) != EEntityEdgeType_NON_EXISTENT;
}

Hitbox pushOutOfSolids(Hitbox mover, const std::vector<const PhysicsShapeRecord*>& shapes, PhysicsShapeFilter filter, void* context)
{
	for (const PhysicsShapeRecord* shape : shapes)
	{
		if (!shapeIsUsed(*shape, filter, context))
		{
			continue;
		}
		EBoxSide side = EBoxSide_INVALID;
		if (!blockingContact(mover, *shape, side))
		{
			continue;
		}
		const int xPenetration = rangeOverlapDistance(
			mover.getTopLeft().getX(), mover.getBottomRight().getX(),
			shape->mHitbox.getTopLeft().getX(), shape->mHitbox.getBottomRight().getX());
		const int yPenetration = rangeOverlapDistance(
			mover.getTopLeft().getY(), mover.getBottomRight().getY(),
			shape->mHitbox.getTopLeft().getY(), shape->mHitbox.getBottomRight().getY());
		if (xPenetration <= 0 && yPenetration <= 0)
		{
			continue;
		}
		Hitbox shapeCopy = shape->mHitbox;
		mover.separate(shapeCopy, true);
	}
	return mover;
}

int clipHorizontal(const Hitbox& mover, int deltaX, const std::vector<const PhysicsShapeRecord*>& shapes, PhysicsShapeFilter filter, void* context, int bottomChamfer = 0, bool stopOnUpdrafts = false)
{
	const int startX = mover.getTopLeft().getX();
	if (deltaX == 0)
	{
		return startX;
	}

	int resolvedX = startX + deltaX;
	const int width = mover.getWidth();
	const int top = mover.getTopLeft().getY();
	const int bottom = mover.getBottomRight().getY();
	for (const PhysicsShapeRecord* shape : shapes)
	{
		if (!shapeIsUsed(*shape, filter, context) || skipsSensor(*shape, stopOnUpdrafts))
		{
			continue;
		}
		const Hitbox& box = shape->mHitbox;
		if (rangeOverlapDistance(top, bottom, box.getTopLeft().getY(), box.getBottomRight().getY()) <= 0)
		{
			continue;
		}
		// A floor seam only cuts the bottom corner. A wall reaches above it.
		const int cornerDip = bottom - box.getTopLeft().getY();
		if (bottomChamfer > 0 && cornerDip > 0 && cornerDip <= bottomChamfer)
		{
			continue;
		}

		if (deltaX > 0)
		{
			const int face = box.getTopLeft().getX();
			if (startX + width > face)
			{
				continue;
			}
			if (!faceBlocks(*shape, EBoxSide_LEFT, stopOnUpdrafts))
			{
				continue;
			}
			const int allowed = face - width;
			if (allowed < resolvedX)
			{
				resolvedX = allowed;
			}
		}
		else
		{
			const int face = box.getBottomRight().getX();
			if (startX < face)
			{
				continue;
			}
			if (!faceBlocks(*shape, EBoxSide_RIGHT, stopOnUpdrafts))
			{
				continue;
			}
			if (face > resolvedX)
			{
				resolvedX = face;
			}
		}
	}
	return resolvedX;
}

int clipVertical(const Hitbox& mover, int deltaY, const std::vector<const PhysicsShapeRecord*>& shapes, PhysicsShapeFilter filter, void* context, bool stopOnUpdrafts = false)
{
	const int startY = mover.getTopLeft().getY();
	if (deltaY == 0)
	{
		return startY;
	}

	int resolvedY = startY + deltaY;
	const int height = mover.getHeight();
	const int left = mover.getTopLeft().getX();
	const int right = mover.getBottomRight().getX();
	for (const PhysicsShapeRecord* shape : shapes)
	{
		if (!shapeIsUsed(*shape, filter, context) || skipsSensor(*shape, stopOnUpdrafts))
		{
			continue;
		}
		const Hitbox& box = shape->mHitbox;
		if (rangeOverlapDistance(left, right, box.getTopLeft().getX(), box.getBottomRight().getX()) <= 0)
		{
			continue;
		}

		if (deltaY > 0)
		{
			const int face = box.getTopLeft().getY();
			if (startY + height > face)
			{
				continue;
			}
			if (!faceBlocks(*shape, EBoxSide_TOP, stopOnUpdrafts))
			{
				continue;
			}
			const int allowed = face - height;
			if (allowed < resolvedY)
			{
				resolvedY = allowed;
			}
		}
		else
		{
			const int face = box.getBottomRight().getY();
			if (startY < face)
			{
				continue;
			}
			if (!faceBlocks(*shape, EBoxSide_BOTTOM, stopOnUpdrafts))
			{
				continue;
			}
			if (face > resolvedY)
			{
				resolvedY = face;
			}
		}
	}
	return resolvedY;
}

bool contactLess(const PhysicsContactId& a, const PhysicsContactId& b)
{
	if (a.mOwner != b.mOwner)
	{
		return a.mOwner < b.mOwner;
	}
	return a.mSide < b.mSide;
}

bool sameContact(const PhysicsContactId& a, const PhysicsContactId& b)
{
	return a.mOwner == b.mOwner && a.mSide == b.mSide;
}

void normalizeContacts(std::vector<PhysicsContactId>& contacts)
{
	std::sort(contacts.begin(), contacts.end(), contactLess);
	contacts.erase(std::unique(contacts.begin(), contacts.end(), sameContact), contacts.end());
}

void appendContacts(std::ostringstream& out, const std::vector<PhysicsContactId>& contacts)
{
	if (contacts.empty())
	{
		out << "none";
		return;
	}
	for (size_t index = 0; index < contacts.size(); ++index)
	{
		if (index > 0)
		{
			out << ", ";
		}
		out << contacts[index].mOwner << " " << sideName(contacts[index].mSide);
	}
}
}

int airVentRiseStep(int height, int frameIndex, int frameCount)
{
	if (height <= 0 || frameCount <= 0 || frameIndex < 0 || frameIndex >= frameCount)
	{
		return 0;
	}
	const int consumed = (height * frameIndex) / frameCount;
	const int next = (height * (frameIndex + 1)) / frameCount;
	return next - consumed;
}

extern "C" bool lotusPhysicsOverlapCallback(b2ShapeId shapeId, void* context)
{
	OverlapQuery* query = static_cast<OverlapQuery*>(context);
	void* userData = b2Shape_GetUserData(shapeId);
	if (userData != nullptr && query != nullptr && query->mHits != nullptr)
	{
		query->mHits->push_back(static_cast<const PhysicsShapeRecord*>(userData));
	}
	return true;
}

PhysicsWorld::~PhysicsWorld()
{
	destroy();
}

void PhysicsWorld::create()
{
	destroy();
	b2WorldDef def = b2DefaultWorldDef();
	def.gravity = { 0.0f, 0.0f };
	def.workerCount = 1;
	mWorld = b2CreateWorld(&def);
}

void PhysicsWorld::destroy()
{
	if (b2World_IsValid(mWorld))
	{
		b2DestroyWorld(mWorld);
	}
	mWorld = {};
	mMover = {};
	mMoverWidth = 0;
	mMoverHeight = 0;
	mShapes.clear();
	mPlatformBodies.clear();
	mCrateBodies.clear();
}

bool PhysicsWorld::isActive() const
{
	return b2World_IsValid(mWorld);
}

b2WorldId PhysicsWorld::id() const
{
	return mWorld;
}

int PhysicsWorld::shapeCount() const
{
	return (int)mShapes.size();
}

bool PhysicsWorld::addStaticBox(const Hitbox& hitbox, const HitboxEdges& edges, Entity* entity)
{
	if (everyEdgeMissing(edges))
	{
		return false;
	}
	return addStaticShape(hitbox, edges, entity, false, false);
}

bool PhysicsWorld::addSensorBox(const Hitbox& hitbox, Entity* entity, bool updraft)
{
	const HitboxEdges open(
		EEntityEdgeType_NON_EXISTENT,
		EEntityEdgeType_NON_EXISTENT,
		EEntityEdgeType_NON_EXISTENT,
		EEntityEdgeType_NON_EXISTENT);
	return addStaticShape(hitbox, open, entity, false, true, updraft);
}

void PhysicsWorld::addLevelBounds(const Hitbox& levelHitbox)
{
	const int right = levelHitbox.getBottomRight().getX();
	const int bottom = levelHitbox.getBottomRight().getY();
	if (right <= 0 || bottom <= 0)
	{
		return;
	}

	const HitboxEdges solid(
		EEntityEdgeType_NEUTRAL,
		EEntityEdgeType_NEUTRAL,
		EEntityEdgeType_NEUTRAL,
		EEntityEdgeType_NEUTRAL);

	// Left wall. Inner face is x = 0, matching the window clamp.
	addStaticShape(Hitbox(Vect2(-kLevelBoundThicknessPixels, 0), kLevelBoundThicknessPixels, bottom), solid, nullptr, true);
	// Right wall. Inner face is the level hitbox's right edge.
	addStaticShape(Hitbox(Vect2(right, 0), kLevelBoundThicknessPixels, bottom), solid, nullptr, true);
	// Ceiling. Inner face is y = 0. There is no floor, because the bottom is a pit.
	addStaticShape(Hitbox(Vect2(0, -kLevelBoundThicknessPixels), right, kLevelBoundThicknessPixels), solid, nullptr, true);
}

bool PhysicsWorld::addStaticShape(const Hitbox& hitbox, const HitboxEdges& edges, Entity* entity, bool levelBound, bool sensor, bool updraft)
{
	if (!isActive() || hitbox.getWidth() <= 0 || hitbox.getHeight() <= 0)
	{
		return false;
	}

	const PhysicsBox box = hitboxToPhysics(hitbox);
	const float halfWidth = box.mWidthMeters * 0.5f;
	const float halfHeight = box.mHeightMeters * 0.5f;
	if (halfWidth <= 0.0f || halfHeight <= 0.0f)
	{
		return false;
	}

	auto record = std::make_unique<PhysicsShapeRecord>();
	record->mEntity = entity;
	record->mHitbox = hitbox;
	record->mEdges = edges;
	record->mIsLevelBound = levelBound;
	record->mSensor = sensor;
	record->mUpdraft = sensor && updraft;

	b2BodyDef bodyDef = b2DefaultBodyDef();
	bodyDef.type = b2_staticBody;
	bodyDef.position = box.mCenterMeters;
	const b2BodyId bodyId = b2CreateBody(mWorld, &bodyDef);
	if (!b2Body_IsValid(bodyId))
	{
		return false;
	}

	b2ShapeDef shapeDef = b2DefaultShapeDef();
	shapeDef.userData = record.get();
	shapeDef.isSensor = sensor;
	shapeDef.invokeContactCreation = false;
	const b2Polygon polygon = b2MakeBox(halfWidth, halfHeight);
	const b2ShapeId shapeId = b2CreatePolygonShape(bodyId, &shapeDef, &polygon);
	if (!b2Shape_IsValid(shapeId))
	{
		b2DestroyBody(bodyId);
		return false;
	}

	mShapes.push_back(std::move(record));
	return true;
}

std::vector<const PhysicsShapeRecord*> PhysicsWorld::overlap(const Hitbox& query) const
{
	std::vector<const PhysicsShapeRecord*> hits;
	if (!isActive() || query.getWidth() <= 0 || query.getHeight() <= 0)
	{
		return hits;
	}

	OverlapQuery context;
	context.mHits = &hits;
	const b2AABB aabb = aabbFromHitbox(query);
	b2World_OverlapAABB(mWorld, b2Pos_zero, aabb, b2DefaultQueryFilter(), lotusPhysicsOverlapCallback, &context);

	hits.erase(std::remove_if(hits.begin(), hits.end(), [&](const PhysicsShapeRecord* shape)
	{
		return shape == nullptr || !query.overlap(shape->mHitbox);
	}), hits.end());
	return hits;
}

std::vector<Entity*> PhysicsWorld::overlappingSensors(const Hitbox& query) const
{
	std::vector<Entity*> sensors;
	for (const PhysicsShapeRecord* shape : overlap(query))
	{
		if (shape->mSensor && shape->mEntity != nullptr)
		{
			sensors.push_back(shape->mEntity);
		}
	}
	return sensors;
}

bool trySolidContact(const Hitbox& query, const PhysicsShapeRecord& shape, PhysicsContactId& out)
{
	if (shape.mSensor || shape.mIsLevelBound || shape.mEntity == nullptr || !query.overlap(shape.mHitbox))
	{
		return false;
	}

	Hitbox queryCopy = query;
	Hitbox shapeCopy = shape.mHitbox;
	const EBoxSide side = queryCopy.separate(shapeCopy, false);
	if (edgeOnSide(shape.mEdges, side) == EEntityEdgeType_NON_EXISTENT)
	{
		return false;
	}

	out.mOwner = shape.mEntity;
	out.mSide = side;
	return true;
}

b2BodyId PhysicsWorld::kinematicBody() const
{
	return mMover;
}

void PhysicsWorld::parkKinematicBody(b2BodyId& body, int& storedWidth, int& storedHeight, const Hitbox& resolved, Vect2 appliedDelta, bool dynamicBody, bool lockRotation)
{
	if (!isActive() || resolved.getWidth() <= 0 || resolved.getHeight() <= 0)
	{
		return;
	}

	const PhysicsBox box = hitboxToPhysics(resolved);
	if (!b2Body_IsValid(body) || storedWidth != resolved.getWidth() || storedHeight != resolved.getHeight())
	{
		if (b2Body_IsValid(body))
		{
			b2DestroyBody(body);
			body = {};
		}

		b2BodyDef bodyDef = b2DefaultBodyDef();
		bodyDef.type = dynamicBody ? b2_dynamicBody : b2_kinematicBody;
		bodyDef.position = box.mCenterMeters;
		bodyDef.gravityScale = dynamicBody ? 0.0f : bodyDef.gravityScale;
		if (lockRotation)
		{
			bodyDef.motionLocks.angularZ = true;
		}
		body = b2CreateBody(mWorld, &bodyDef);
		if (!b2Body_IsValid(body))
		{
			return;
		}

		b2ShapeDef shapeDef = b2DefaultShapeDef();
		shapeDef.invokeContactCreation = false;
		const b2Polygon polygon = b2MakeBox(box.mWidthMeters * 0.5f, box.mHeightMeters * 0.5f);
		b2CreatePolygonShape(body, &shapeDef, &polygon);
		storedWidth = resolved.getWidth();
		storedHeight = resolved.getHeight();
	}

	b2Body_SetTransform(body, box.mCenterMeters, b2Rot_identity);
	b2Vec2 velocity = pixelsToMeters(Vect2(appliedDelta.getX(), appliedDelta.getY()));
	const float stepsPerSecond = 60.0f;
	velocity.x *= stepsPerSecond;
	velocity.y *= stepsPerSecond;
	b2Body_SetLinearVelocity(body, velocity);
}

void PhysicsWorld::syncKinematicBody(const Hitbox& resolved, Vect2 appliedDelta)
{
	parkKinematicBody(mMover, mMoverWidth, mMoverHeight, resolved, appliedDelta);
}

b2BodyId PhysicsWorld::platformBody(const Entity* entity) const
{
	for (const PlatformBody& slot : mPlatformBodies)
	{
		if (slot.mEntity == entity)
		{
			return slot.mBody;
		}
	}
	return {};
}

b2BodyId PhysicsWorld::syncPlatformBody(Entity* entity, const Hitbox& resolved, Vect2 appliedDelta)
{
	if (!isActive() || entity == nullptr || resolved.getWidth() <= 0 || resolved.getHeight() <= 0)
	{
		return {};
	}

	PlatformBody* slot = nullptr;
	for (PlatformBody& candidate : mPlatformBodies)
	{
		if (candidate.mEntity == entity)
		{
			slot = &candidate;
			break;
		}
	}
	if (slot == nullptr)
	{
		mPlatformBodies.push_back(PlatformBody{});
		slot = &mPlatformBodies.back();
		slot->mEntity = entity;
	}

	parkKinematicBody(slot->mBody, slot->mWidth, slot->mHeight, resolved, appliedDelta);
	return slot->mBody;
}

b2BodyId PhysicsWorld::crateBody(const Entity* entity) const
{
	for (const PlatformBody& slot : mCrateBodies)
	{
		if (slot.mEntity == entity)
		{
			return slot.mBody;
		}
	}
	return {};
}

b2BodyId PhysicsWorld::syncCrateBody(Entity* entity, const Hitbox& resolved, Vect2 appliedDelta)
{
	if (!isActive() || entity == nullptr || resolved.getWidth() <= 0 || resolved.getHeight() <= 0)
	{
		return {};
	}

	PlatformBody* slot = nullptr;
	for (PlatformBody& candidate : mCrateBodies)
	{
		if (candidate.mEntity == entity)
		{
			slot = &candidate;
			break;
		}
	}
	if (slot == nullptr)
	{
		mCrateBodies.push_back(PlatformBody{});
		slot = &mCrateBodies.back();
		slot->mEntity = entity;
	}

	const bool dynamicBody = true;
	const bool lockRotation = true;
	parkKinematicBody(slot->mBody, slot->mWidth, slot->mHeight, resolved, appliedDelta, dynamicBody, lockRotation);
	return slot->mBody;
}

KinematicMove PhysicsWorld::sweepKinematic(const Hitbox& start, Vect2 desiredTopLeft, PhysicsShapeFilter filter, void* context, bool stopOnUpdrafts)
{
	KinematicMove result;
	result.mResolved = start;
	if (!isActive() || start.getWidth() <= 0 || start.getHeight() <= 0)
	{
		return result;
	}

	std::vector<const PhysicsShapeRecord*> shapes;
	shapes.reserve(mShapes.size());
	for (const std::unique_ptr<PhysicsShapeRecord>& shape : mShapes)
	{
		shapes.push_back(shape.get());
	}

	Hitbox mover = pushOutOfSolids(start, shapes, filter, context);
	const int resolvedX = clipHorizontal(mover, desiredTopLeft.getX() - mover.getTopLeft().getX(), shapes, filter, context, 0, stopOnUpdrafts);
	mover.setTopLeftX(resolvedX);
	const int resolvedY = clipVertical(mover, desiredTopLeft.getY() - mover.getTopLeft().getY(), shapes, filter, context, stopOnUpdrafts);
	mover.setTopLeft(Vect2(resolvedX, resolvedY));

	for (const PhysicsShapeRecord* shape : shapes)
	{
		if (!shapeIsUsed(*shape, filter, context))
		{
			continue;
		}
		EBoxSide side = EBoxSide_INVALID;
		if (!blockingContact(mover, *shape, side))
		{
			continue;
		}
		result.mContacts.push_back(KinematicContact{ shape, side });
	}

	result.mResolved = mover;
	return result;
}

KinematicMove PhysicsWorld::moveKinematic(const Hitbox& start, Vect2 desiredTopLeft, PhysicsShapeFilter filter, void* context, bool stopOnUpdrafts)
{
	KinematicMove result = sweepKinematic(start, desiredTopLeft, filter, context, stopOnUpdrafts);
	if (!isActive() || start.getWidth() <= 0 || start.getHeight() <= 0)
	{
		return result;
	}

	const Vect2 applied(
		result.mResolved.getTopLeft().getX() - start.getTopLeft().getX(),
		result.mResolved.getTopLeft().getY() - start.getTopLeft().getY());
	syncKinematicBody(result.mResolved, applied);
	return result;
}

EDirection platformCarryVertical(EDirection vertical, bool jumping)
{
	if (jumping)
	{
		return EDirection_UP;
	}
	return vertical;
}

bool riderStandsOnPlatform(const Hitbox& rider, EDirection riderVertical, const Hitbox& platform, EEntityEdgeType platformTop)
{
	if (platformTop == EEntityEdgeType_NON_EXISTENT)
	{
		return false;
	}
	if (riderVertical != EDirection_NONE && riderVertical != EDirection_DOWN)
	{
		return false;
	}
	if (rider.getWidth() <= 0 || rider.getHeight() <= 0 || platform.getWidth() <= 0 || platform.getHeight() <= 0)
	{
		return false;
	}

	const int xOverlap = rangeOverlapDistance(
		rider.getTopLeft().getX(), rider.getBottomRight().getX(),
		platform.getTopLeft().getX(), platform.getBottomRight().getX());
	if (xOverlap <= 0)
	{
		return false;
	}

	const int platformTopY = platform.getTopLeft().getY();
	return rider.getBottomRight().getY() >= platformTopY && rider.getTopLeft().getY() < platformTopY;
}

Vect2 carriedRiderTopLeft(const Hitbox& riderStart, Vect2 riderDesiredTopLeft, EDirection riderVertical, const Hitbox& platformStart, const Hitbox& platformResolved, EEntityEdgeType platformTop)
{
	if (!riderStandsOnPlatform(riderStart, riderVertical, platformStart, platformTop))
	{
		return riderDesiredTopLeft;
	}

	const int deltaX = platformResolved.getTopLeft().getX() - platformStart.getTopLeft().getX();
	const int feetY = platformResolved.getTopLeft().getY() - riderStart.getHeight();
	return Vect2(riderDesiredTopLeft.getX() + deltaX, feetY);
}

namespace
{
int positiveDistance(int value)
{
	return value < 0 ? -value : value;
}

bool boxesOverlapX(const Hitbox& a, const Hitbox& b)
{
	return rangeOverlapDistance(a.getTopLeft().getX(), a.getBottomRight().getX(), b.getTopLeft().getX(), b.getBottomRight().getX()) > 0;
}

bool boxesOverlapY(const Hitbox& a, const Hitbox& b)
{
	return rangeOverlapDistance(a.getTopLeft().getY(), a.getBottomRight().getY(), b.getTopLeft().getY(), b.getBottomRight().getY()) > 0;
}

bool cratesSideBySide(const CrateMover& a, const CrateMover& b)
{
	if (!boxesOverlapY(a.mHitbox, b.mHitbox))
	{
		return false;
	}
	const int aLeft = a.mHitbox.getTopLeft().getX();
	const int aRight = a.mHitbox.getBottomRight().getX();
	const int bLeft = b.mHitbox.getTopLeft().getX();
	const int bRight = b.mHitbox.getBottomRight().getX();
	if (aRight < bLeft || bRight < aLeft)
	{
		return false;
	}
	const int aCenter = a.mHitbox.getCenter().getX();
	const int bCenter = b.mHitbox.getCenter().getX();
	if (aCenter == bCenter)
	{
		return false;
	}
	if (aCenter < bCenter)
	{
		return a.mEdges.mRight == EEntityEdgeType_MOVEABLE && b.mEdges.mLeft == EEntityEdgeType_MOVEABLE;
	}
	return b.mEdges.mRight == EEntityEdgeType_MOVEABLE && a.mEdges.mLeft == EEntityEdgeType_MOVEABLE;
}

bool crateRestsOn(const CrateMover& upper, const CrateMover& lower)
{
	if (lower.mEdges.mTop == EEntityEdgeType_NON_EXISTENT)
	{
		return false;
	}
	if (!boxesOverlapX(upper.mHitbox, lower.mHitbox))
	{
		return false;
	}
	return upper.mHitbox.getBottomRight().getY() >= lower.mHitbox.getTopLeft().getY()
		&& upper.mHitbox.getTopLeft().getY() < lower.mHitbox.getTopLeft().getY();
}

// Crates drop a few pixels into the floor before the push is solved.
// The bottom corner rides that sink and a small step where two floors meet.
const int kCrateCornerPixels = 8;

int clippedDelta(const Hitbox& box, int deltaX, const std::vector<const PhysicsShapeRecord*>& shapes, PhysicsShapeFilter filter, void* context, int bottomChamfer = 0)
{
	if (deltaX == 0 || box.getWidth() <= 0 || box.getHeight() <= 0)
	{
		return 0;
	}
	const int resolved = clipHorizontal(box, deltaX, shapes, filter, context, bottomChamfer);
	return resolved - box.getTopLeft().getX();
}

int sameDirectionDistance(int travel, int direction)
{
	if ((direction > 0 && travel < 0) || (direction < 0 && travel > 0))
	{
		return 0;
	}
	return positiveDistance(travel);
}
}

CrateGroupSlide PhysicsWorld::resolveCrateGroupSlide(const std::vector<CrateMover>& crates, const Hitbox& player, int desiredDeltaX, PhysicsShapeFilter filter, void* context) const
{
	CrateGroupSlide slide;
	if (desiredDeltaX == 0 || player.getWidth() <= 0 || player.getHeight() <= 0)
	{
		return slide;
	}

	const int budget = positiveDistance(desiredDeltaX);
	const int playerLeft = player.getTopLeft().getX();
	const int playerRight = player.getBottomRight().getX();
	int nearestGap = budget;
	std::vector<int> seeds;
	for (size_t index = 0; index < crates.size(); ++index)
	{
		const CrateMover& crate = crates[index];
		if (crate.mHitbox.getWidth() <= 0 || crate.mHitbox.getHeight() <= 0 || !boxesOverlapY(player, crate.mHitbox))
		{
			continue;
		}
		const bool pushRight = desiredDeltaX > 0;
		if (pushRight && crate.mEdges.mLeft != EEntityEdgeType_MOVEABLE)
		{
			continue;
		}
		if (!pushRight && crate.mEdges.mRight != EEntityEdgeType_MOVEABLE)
		{
			continue;
		}

		int gap = pushRight
			? crate.mHitbox.getTopLeft().getX() - playerRight
			: playerLeft - crate.mHitbox.getBottomRight().getX();
		if (gap < 0)
		{
			if (!boxesOverlapX(player, crate.mHitbox))
			{
				continue;
			}
			gap = 0;
		}
		if (gap >= budget || gap > nearestGap)
		{
			continue;
		}
		if (gap < nearestGap)
		{
			nearestGap = gap;
			seeds.clear();
		}
		seeds.push_back((int)index);
	}
	if (seeds.empty() || nearestGap >= budget)
	{
		return slide;
	}

	std::vector<int> group;
	group.reserve(crates.size());
	std::vector<char> inGroup(crates.size(), 0);
	for (int seed : seeds)
	{
		if (inGroup[(size_t)seed])
		{
			continue;
		}
		inGroup[(size_t)seed] = 1;
		group.push_back(seed);
	}
	for (size_t cursor = 0; cursor < group.size(); ++cursor)
	{
		for (size_t other = 0; other < crates.size(); ++other)
		{
			if (inGroup[other] || !cratesSideBySide(crates[(size_t)group[cursor]], crates[other]))
			{
				continue;
			}
			inGroup[other] = 1;
			group.push_back((int)other);
		}
	}
	bool addedPile = true;
	while (addedPile)
	{
		addedPile = false;
		for (size_t other = 0; other < crates.size(); ++other)
		{
			if (inGroup[other])
			{
				continue;
			}
			for (int member : group)
			{
				if (!crateRestsOn(crates[other], crates[(size_t)member]))
				{
					continue;
				}
				inGroup[other] = 1;
				group.push_back((int)other);
				addedPile = true;
				break;
			}
		}
	}

	std::vector<const PhysicsShapeRecord*> staticShapes;
	staticShapes.reserve(mShapes.size());
	for (const std::unique_ptr<PhysicsShapeRecord>& shape : mShapes)
	{
		staticShapes.push_back(shape.get());
	}

	std::vector<PhysicsShapeRecord> blockers;
	blockers.reserve(crates.size());
	for (size_t index = 0; index < crates.size(); ++index)
	{
		if (inGroup[index])
		{
			continue;
		}
		PhysicsShapeRecord blocker;
		blocker.mEntity = crates[index].mEntity;
		blocker.mHitbox = crates[index].mHitbox;
		blocker.mEdges = crates[index].mEdges;
		blockers.push_back(blocker);
	}

	const int maxSlide = budget - nearestGap;
	int groupDistance = maxSlide;
	for (int member : group)
	{
		std::vector<const PhysicsShapeRecord*> shapes = staticShapes;
		shapes.reserve(staticShapes.size() + blockers.size());
		for (const PhysicsShapeRecord& blocker : blockers)
		{
			shapes.push_back(&blocker);
		}
		const int travel = clippedDelta(crates[(size_t)member].mHitbox, desiredDeltaX > 0 ? groupDistance : -groupDistance, shapes, filter, context, kCrateCornerPixels);
		const int distance = sameDirectionDistance(travel, desiredDeltaX);
		if (distance < groupDistance)
		{
			groupDistance = distance;
		}
	}

	const int playerDistance = sameDirectionDistance(clippedDelta(player, desiredDeltaX, staticShapes, filter, context), desiredDeltaX);
	int playerTravel = playerDistance;
	if (playerTravel > nearestGap + groupDistance)
	{
		playerTravel = nearestGap + groupDistance;
	}
	int groupTravel = playerTravel - nearestGap;
	if (groupTravel < 0)
	{
		groupTravel = 0;
	}

	const int sign = desiredDeltaX > 0 ? 1 : -1;
	slide.mPushing = true;
	slide.mGap = nearestGap;
	slide.mPlayerDeltaX = sign * playerTravel;
	slide.mGroupDeltaX = sign * groupTravel;
	slide.mGroup.reserve(group.size());
	for (int member : group)
	{
		slide.mGroup.push_back(crates[(size_t)member].mEntity);
	}
	return slide;
}

int PhysicsWorld::crateCornerRise(const Hitbox& box, PhysicsShapeFilter filter, void* context) const
{
	if (!isActive() || box.getWidth() <= 0 || box.getHeight() <= 0)
	{
		return 0;
	}

	std::vector<const PhysicsShapeRecord*> shapes;
	shapes.reserve(mShapes.size());
	for (const std::unique_ptr<PhysicsShapeRecord>& shape : mShapes)
	{
		shapes.push_back(shape.get());
	}

	const int bottom = box.getBottomRight().getY();
	const int left = box.getTopLeft().getX();
	const int right = box.getBottomRight().getX();
	int surface = bottom;
	bool found = false;
	for (const PhysicsShapeRecord* shape : shapes)
	{
		if (!shapeIsUsed(*shape, filter, context) || shape->mSensor || shape->mEdges.mTop == EEntityEdgeType_NON_EXISTENT)
		{
			continue;
		}
		const Hitbox& ground = shape->mHitbox;
		if (rangeOverlapDistance(left, right, ground.getTopLeft().getX(), ground.getBottomRight().getX()) <= 0)
		{
			continue;
		}
		const int top = ground.getTopLeft().getY();
		const int dip = bottom - top;
		if (dip <= 0 || dip > kCrateCornerPixels)
		{
			continue;
		}
		if (!found || top < surface)
		{
			surface = top;
			found = true;
		}
	}
	if (!found)
	{
		return 0;
	}

	int rise = bottom - surface;
	const int allowedTop = clipVertical(box, -rise, shapes, filter, context);
	const int allowedRise = box.getTopLeft().getY() - allowedTop;
	if (allowedRise < rise)
	{
		rise = allowedRise;
	}
	if (rise < 0)
	{
		return 0;
	}
	return rise;
}

bool PhysicsWorld::footHasGround(const Hitbox& body, EDirection facing, int reach, int depth, PhysicsShapeFilter filter, void* context) const
{
	if (!isActive() || reach <= 0 || depth <= 0 || body.getWidth() <= 0 || body.getHeight() <= 0)
	{
		return false;
	}

	int probeX = 0;
	if (facing == EDirection_RIGHT)
	{
		probeX = body.getBottomRight().getX();
	}
	else if (facing == EDirection_LEFT)
	{
		probeX = body.getTopLeft().getX() - reach;
	}
	else
	{
		return false;
	}

	const int feet = body.getBottomRight().getY();
	const Hitbox probe(Vect2(probeX, feet), reach, depth);
	for (const std::unique_ptr<PhysicsShapeRecord>& shape : mShapes)
	{
		if (!shapeIsUsed(*shape, filter, context) || shape->mSensor || shape->mEdges.mTop == EEntityEdgeType_NON_EXISTENT)
		{
			continue;
		}
		const Hitbox& ground = shape->mHitbox;
		if (rangeOverlapDistance(probe.getTopLeft().getX(), probe.getBottomRight().getX(), ground.getTopLeft().getX(), ground.getBottomRight().getX()) <= 0)
		{
			continue;
		}
		if (rangeOverlapDistance(probe.getTopLeft().getY(), probe.getBottomRight().getY(), ground.getTopLeft().getY(), ground.getBottomRight().getY()) <= 0)
		{
			continue;
		}
		const int top = ground.getTopLeft().getY();
		if (top < feet - 1 || top > feet + depth)
		{
			continue;
		}
		return true;
	}
	return false;
}

bool PhysicsWorld::feetOnGround(const Hitbox& body, int depth, PhysicsShapeFilter filter, void* context) const
{
	if (!isActive() || depth <= 0 || body.getWidth() <= 0 || body.getHeight() <= 0)
	{
		return false;
	}

	const int feet = body.getBottomRight().getY();
	const int left = body.getTopLeft().getX();
	const int right = body.getBottomRight().getX();
	const int probeBottom = feet + depth;
	for (const std::unique_ptr<PhysicsShapeRecord>& shape : mShapes)
	{
		if (!shapeIsUsed(*shape, filter, context) || shape->mSensor || shape->mEdges.mTop == EEntityEdgeType_NON_EXISTENT)
		{
			continue;
		}
		const Hitbox& ground = shape->mHitbox;
		if (!rangeOverlap(left, right, ground.getTopLeft().getX(), ground.getBottomRight().getX()))
		{
			continue;
		}
		if (!rangeOverlap(feet, probeBottom, ground.getTopLeft().getY(), ground.getBottomRight().getY()))
		{
			continue;
		}
		const int top = ground.getTopLeft().getY();
		if (top < feet - 1 || top > probeBottom)
		{
			continue;
		}
		return true;
	}
	return false;
}

void seatCrateOnSupport(Hitbox& current, Hitbox& other)
{
	if (current.getWidth() <= 0 || current.getHeight() <= 0 || other.getWidth() <= 0 || other.getHeight() <= 0)
	{
		return;
	}

	// Y grows downward. The smaller center is the higher crate.
	Hitbox* upper = &current;
	Hitbox* lower = &other;
	if (other.getCenter().getY() < current.getCenter().getY())
	{
		upper = &other;
		lower = &current;
	}

	const int deltaY = lower->getTopLeft().getY() - upper->getHeight() - upper->getTopLeft().getY();
	if (deltaY < 0)
	{
		upper->updateTopLeftY(deltaY);
	}
}

namespace
{
bool cratesStackedVertically(const Hitbox& current, const Hitbox& other)
{
	if (current.getWidth() <= 0 || current.getHeight() <= 0 || other.getWidth() <= 0 || other.getHeight() <= 0)
	{
		return false;
	}
	if (!current.overlap(other))
	{
		return false;
	}
	Hitbox currentCopy = current;
	Hitbox otherCopy = other;
	const EBoxSide side = otherCopy.separate(currentCopy, false);
	return side == EBoxSide_TOP || side == EBoxSide_BOTTOM;
}
}

void settleCrateStacks(const std::vector<Hitbox*>& crates)
{
	const int passes = (int)crates.size();
	for (int pass = 0; pass < passes; ++pass)
	{
		for (size_t i = 0; i < crates.size(); ++i)
		{
			Hitbox* first = crates[i];
			if (first == nullptr)
			{
				continue;
			}
			for (size_t j = i + 1; j < crates.size(); ++j)
			{
				Hitbox* second = crates[j];
				if (second == nullptr || !cratesStackedVertically(*first, *second))
				{
					continue;
				}
				seatCrateOnSupport(*first, *second);
			}
		}
	}
}

bool restsOnWeightSensitive(const Hitbox& mover, const Hitbox& plate, EEntityEdgeType plateTop)
{
	if (plateTop != EEntityEdgeType_WEIGHT_SENSITIVE)
	{
		return false;
	}
	if (mover.getWidth() <= 0 || mover.getHeight() <= 0 || plate.getWidth() <= 0 || plate.getHeight() <= 0)
	{
		return false;
	}
	if (!mover.overlap(plate))
	{
		return false;
	}
	Hitbox moverCopy = mover;
	Hitbox plateCopy = plate;
	return moverCopy.separate(plateCopy, false) == EBoxSide_TOP;
}

std::vector<Entity*> overlapHitboxes(const Hitbox& query, const std::vector<OverlapBody>& bodies)
{
	std::vector<Entity*> hits;
	if (query.getWidth() <= 0 || query.getHeight() <= 0)
	{
		return hits;
	}
	for (const OverlapBody& body : bodies)
	{
		if (body.mEntity != nullptr && query.overlap(body.mHitbox))
		{
			hits.push_back(body.mEntity);
		}
	}
	return hits;
}

StaticContactEffects effectsForStaticContact(EBoxSide side, EEntityEdgeType edge, EDirection verticalDirection, EEntityCharacterTypes character)
{
	StaticContactEffects effects;
	const bool solidEdge = edge != EEntityEdgeType_NON_EXISTENT;
	effects.mGround = side == EBoxSide_TOP && solidEdge && (verticalDirection == EDirection_NONE || verticalDirection == EDirection_DOWN);
	effects.mWallJump = edge == EEntityEdgeType_WALL_JUMPABLE;
	effects.mSolid = solidEdge && edge != EEntityEdgeType_MOVEABLE;
	effects.mKillsMover = effects.mSolid && (
		edge == EEntityEdgeType_HAZARDOUS
		|| edge == EEntityEdgeType_SPIKEY
		|| edge == EEntityEdgeType_BURNING
		|| edge == EEntityEdgeType_ELECTRIC);
	effects.mBouncy = effects.mGround && edge == EEntityEdgeType_BOUNCY;
	effects.mCrumble = effects.mGround && !effects.mBouncy && edge == EEntityEdgeType_CRUMBLING;
	effects.mTeleporter = effects.mSolid && edge == EEntityEdgeType_TELEPORTER;
	effects.mWeightPlate = side == EBoxSide_TOP && edge == EEntityEdgeType_WEIGHT_SENSITIVE;
	effects.mGate = character == EEntityCharacterTypes_P_GATE;
	effects.mTargetGate = character == EEntityCharacterTypes_P_TARGET_GATE;
	return effects;
}

std::string describeStaticContactDifference(std::vector<PhysicsContactId> oldContacts, std::vector<PhysicsContactId> physicsContacts)
{
	normalizeContacts(oldContacts);
	normalizeContacts(physicsContacts);

	std::vector<PhysicsContactId> onlyOld;
	std::vector<PhysicsContactId> onlyPhysics;
	size_t oldIndex = 0;
	size_t physicsIndex = 0;
	while (oldIndex < oldContacts.size() || physicsIndex < physicsContacts.size())
	{
		if (physicsIndex == physicsContacts.size() || (oldIndex < oldContacts.size() && contactLess(oldContacts[oldIndex], physicsContacts[physicsIndex])))
		{
			onlyOld.push_back(oldContacts[oldIndex]);
			++oldIndex;
		}
		else if (oldIndex == oldContacts.size() || contactLess(physicsContacts[physicsIndex], oldContacts[oldIndex]))
		{
			onlyPhysics.push_back(physicsContacts[physicsIndex]);
			++physicsIndex;
		}
		else
		{
			++oldIndex;
			++physicsIndex;
		}
	}

	if (onlyOld.empty() && onlyPhysics.empty())
	{
		return {};
	}

	std::ostringstream out;
	out << "Only hitbox: ";
	appendContacts(out, onlyOld);
	out << ". Only Box2D: ";
	appendContacts(out, onlyPhysics);
	out << ".";
	return out.str();
}
