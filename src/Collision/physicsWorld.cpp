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
	case EBoxSide_TOP:		return edges.mTop;
	case EBoxSide_BOTTOM:	return edges.mBottom;
	case EBoxSide_LEFT:		return edges.mLeft;
	case EBoxSide_RIGHT:	return edges.mRight;
	default:				return EEntityEdgeType_INVALID;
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
	std::vector<const PhysicsShapeRecord*>* mvpHits = nullptr;
};

const char* sideName(EBoxSide side)
{
	switch (side)
	{
	case EBoxSide_TOP:		return "TOP";
	case EBoxSide_BOTTOM:	return "BOTTOM";
	case EBoxSide_LEFT:		return "LEFT";
	case EBoxSide_RIGHT:	return "RIGHT";
	default:				return "INVALID";
	}
}

bool shapeIsUsed(const PhysicsShapeRecord& shape, PhysicsShapeFilter filter, void* context) { return filter == nullptr || filter(shape, context); }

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

Hitbox pushOutOfSolids(Hitbox mover, const std::vector<const PhysicsShapeRecord*>& vpShapes, PhysicsShapeFilter filter, void* context)
{
	for (const PhysicsShapeRecord* pShape : vpShapes)
	{
		if (!shapeIsUsed(*pShape, filter, context))
		{
			continue;
		}
		EBoxSide side = EBoxSide_INVALID;
		if (!blockingContact(mover, *pShape, side))
		{
			continue;
		}
		const int xPenetration = rangeOverlapDistance(
			mover.getTopLeft().getX(), mover.getBottomRight().getX(),
			pShape->mHitbox.getTopLeft().getX(), pShape->mHitbox.getBottomRight().getX());
		const int yPenetration = rangeOverlapDistance(
			mover.getTopLeft().getY(), mover.getBottomRight().getY(),
			pShape->mHitbox.getTopLeft().getY(), pShape->mHitbox.getBottomRight().getY());
		if (xPenetration <= 0 && yPenetration <= 0)
		{
			continue;
		}
		Hitbox shapeCopy = pShape->mHitbox;
		mover.separate(shapeCopy, true);
	}
	return mover;
}

int clipHorizontal(const Hitbox& mover, int deltaX, const std::vector<const PhysicsShapeRecord*>& vpShapes, PhysicsShapeFilter filter, void* context, int bottomChamfer = 0, bool stopOnUpdrafts = false)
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
	for (const PhysicsShapeRecord* pShape : vpShapes)
	{
		if (!shapeIsUsed(*pShape, filter, context) || skipsSensor(*pShape, stopOnUpdrafts))
		{
			continue;
		}
		const Hitbox& box = pShape->mHitbox;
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
			if (!faceBlocks(*pShape, EBoxSide_LEFT, stopOnUpdrafts))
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
			if (!faceBlocks(*pShape, EBoxSide_RIGHT, stopOnUpdrafts))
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
	for (const PhysicsShapeRecord* pShape : shapes)
	{
		if (!shapeIsUsed(*pShape, filter, context) || skipsSensor(*pShape, stopOnUpdrafts))
		{
			continue;
		}
		const Hitbox& box = pShape->mHitbox;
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
			if (!faceBlocks(*pShape, EBoxSide_TOP, stopOnUpdrafts))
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
			if (!faceBlocks(*pShape, EBoxSide_BOTTOM, stopOnUpdrafts))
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
	if (a.mpOwner != b.mpOwner)
	{
		return a.mpOwner < b.mpOwner;
	}
	return a.mSide < b.mSide;
}

bool sameContact(const PhysicsContactId& a, const PhysicsContactId& b) { return a.mpOwner == b.mpOwner && a.mSide == b.mSide; }

void normalizeContacts(std::vector<PhysicsContactId>& vContacts)
{
	std::sort(vContacts.begin(), vContacts.end(), contactLess);
	vContacts.erase(std::unique(vContacts.begin(), vContacts.end(), sameContact), vContacts.end());
}

void appendContacts(std::ostringstream& out, const std::vector<PhysicsContactId>& vContacts)
{
	if (vContacts.empty())
	{
		out << "none";
		return;
	}
	for (size_t index = 0; index < vContacts.size(); ++index)
	{
		if (index > 0)
		{
			out << ", ";
		}
		out << vContacts[index].mpOwner << " " << sideName(vContacts[index].mSide);
	}
}
}

PhysicsShapeRecord::~PhysicsShapeRecord() { mpEntity = nullptr; }

PhysicsContactId::~PhysicsContactId() { mpOwner = nullptr; }

KinematicContact::~KinematicContact() { mpShape = nullptr; }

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
	OverlapQuery* pQuery = static_cast<OverlapQuery*>(context);
	void* pUserData = b2Shape_GetUserData(shapeId);
	if (pUserData != nullptr && pQuery != nullptr && pQuery->mvpHits != nullptr)
	{
		pQuery->mvpHits->push_back(static_cast<const PhysicsShapeRecord*>(pUserData));
	}
	return true;
}

PhysicsWorld::~PhysicsWorld() { destroy(); }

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

bool PhysicsWorld::isActive() const { return b2World_IsValid(mWorld); }

b2WorldId PhysicsWorld::id() const { return mWorld; }

int PhysicsWorld::shapeCount() const { return (int)mShapes.size(); }

bool PhysicsWorld::addStaticBox(const Hitbox& hitbox, const HitboxEdges& edges, Entity* pEntity)
{
	if (everyEdgeMissing(edges))
	{
		return false;
	}
	return addStaticShape(hitbox, edges, pEntity, false, false);
}

bool PhysicsWorld::addSensorBox(const Hitbox& hitbox, Entity* pEntity, bool updraft)
{
	const HitboxEdges open(
		EEntityEdgeType_NON_EXISTENT,
		EEntityEdgeType_NON_EXISTENT,
		EEntityEdgeType_NON_EXISTENT,
		EEntityEdgeType_NON_EXISTENT);
	return addStaticShape(hitbox, open, pEntity, false, true, updraft);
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

bool PhysicsWorld::addStaticShape(const Hitbox& hitbox, const HitboxEdges& edges, Entity* pEntity, bool levelBound, bool sensor, bool updraft)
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
	record->mpEntity = pEntity;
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
	context.mvpHits = &hits;
	const b2AABB aabb = aabbFromHitbox(query);
	b2World_OverlapAABB(mWorld, b2Pos_zero, aabb, b2DefaultQueryFilter(), lotusPhysicsOverlapCallback, &context);

	hits.erase(std::remove_if(hits.begin(), hits.end(), [&](const PhysicsShapeRecord* pShape)
	{
		return pShape == nullptr || !query.overlap(pShape->mHitbox);
	}), hits.end());
	return hits;
}

std::vector<Entity*> PhysicsWorld::overlappingSensors(const Hitbox& query) const
{
	std::vector<Entity*> vpSensors;
	for (const PhysicsShapeRecord* pShape : overlap(query))
	{
		if (pShape->mSensor && pShape->mpEntity != nullptr)
		{
			vpSensors.push_back(pShape->mpEntity);
		}
	}
	return vpSensors;
}

bool trySolidContact(const Hitbox& query, const PhysicsShapeRecord& shape, PhysicsContactId& out)
{
	if (shape.mSensor || shape.mIsLevelBound || shape.mpEntity == nullptr || !query.overlap(shape.mHitbox))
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

	out.mpOwner = shape.mpEntity;
	out.mSide = side;
	return true;
}

b2BodyId PhysicsWorld::kinematicBody() const { return mMover; }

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

b2BodyId PhysicsWorld::platformBody(const Entity* pEntity) const
{
	for (const PlatformBody& slot : mPlatformBodies)
	{
		if (slot.mEntity == pEntity)
		{
			return slot.mBody;
		}
	}
	return {};
}

b2BodyId PhysicsWorld::syncPlatformBody(Entity* pEntity, const Hitbox& resolved, Vect2 appliedDelta)
{
	if (!isActive() || pEntity == nullptr || resolved.getWidth() <= 0 || resolved.getHeight() <= 0)
	{
		return {};
	}

	PlatformBody* pSlot = nullptr;
	for (PlatformBody& candidate : mPlatformBodies)
	{
		if (candidate.mEntity == pEntity)
		{
			pSlot = &candidate;
			break;
		}
	}
	if (pSlot == nullptr)
	{
		mPlatformBodies.push_back(PlatformBody{});
		pSlot = &mPlatformBodies.back();
		pSlot->mEntity = pEntity;
	}

	parkKinematicBody(pSlot->mBody, pSlot->mWidth, pSlot->mHeight, resolved, appliedDelta);
	return pSlot->mBody;
}

b2BodyId PhysicsWorld::crateBody(const Entity* pEntity) const
{
	for (const PlatformBody& slot : mCrateBodies)
	{
		if (slot.mEntity == pEntity)
		{
			return slot.mBody;
		}
	}
	return {};
}

b2BodyId PhysicsWorld::syncCrateBody(Entity* pEntity, const Hitbox& resolved, Vect2 appliedDelta)
{
	if (!isActive() || pEntity == nullptr || resolved.getWidth() <= 0 || resolved.getHeight() <= 0)
	{
		return {};
	}

	PlatformBody* pSlot = nullptr;
	for (PlatformBody& candidate : mCrateBodies)
	{
		if (candidate.mEntity == pEntity)
		{
			pSlot = &candidate;
			break;
		}
	}
	if (pSlot == nullptr)
	{
		mCrateBodies.push_back(PlatformBody{});
		pSlot = &mCrateBodies.back();
		pSlot->mEntity = pEntity;
	}

	const bool dynamicBody = true;
	const bool lockRotation = true;
	parkKinematicBody(pSlot->mBody, pSlot->mWidth, pSlot->mHeight, resolved, appliedDelta, dynamicBody, lockRotation);
	return pSlot->mBody;
}

KinematicMove PhysicsWorld::sweepKinematic(const Hitbox& start, Vect2 desiredTopLeft, PhysicsShapeFilter filter, void* context, bool stopOnUpdrafts)
{
	KinematicMove result;
	result.mResolved = start;
	if (!isActive() || start.getWidth() <= 0 || start.getHeight() <= 0)
	{
		return result;
	}

	std::vector<const PhysicsShapeRecord*> vpShapes;
	vpShapes.reserve(mShapes.size());
	for (const std::unique_ptr<PhysicsShapeRecord>& shape : mShapes)
	{
		vpShapes.push_back(shape.get());
	}

	Hitbox mover = pushOutOfSolids(start, vpShapes, filter, context);
	const int resolvedX = clipHorizontal(mover, desiredTopLeft.getX() - mover.getTopLeft().getX(), vpShapes, filter, context, 0, stopOnUpdrafts);
	mover.setTopLeftX(resolvedX);
	const int resolvedY = clipVertical(mover, desiredTopLeft.getY() - mover.getTopLeft().getY(), vpShapes, filter, context, stopOnUpdrafts);
	mover.setTopLeft(Vect2(resolvedX, resolvedY));

	for (const PhysicsShapeRecord* pShape : vpShapes)
	{
		if (!shapeIsUsed(*pShape, filter, context))
		{
			continue;
		}
		EBoxSide side = EBoxSide_INVALID;
		if (!blockingContact(mover, *pShape, side))
		{
			continue;
		}
		result.mvContacts.push_back(KinematicContact{ pShape, side });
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

EDirection platformCarryVertical(EDirection vertical, bool jumping) { return jumping ? EDirection_UP : vertical; }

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
int positiveDistance(int value) { return value < 0 ? -value : value; }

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

CrateGroupSlide PhysicsWorld::resolveCrateGroupSlide(const std::vector<CrateMover>& vCrates, const Hitbox& player, int desiredDeltaX, PhysicsShapeFilter filter, void* context) const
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
	std::vector<int> vSeeds;
	for (size_t index = 0; index < vCrates.size(); ++index)
	{
		const CrateMover& crate = vCrates[index];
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
			vSeeds.clear();
		}
		vSeeds.push_back((int)index);
	}
	if (vSeeds.empty() || nearestGap >= budget)
	{
		return slide;
	}

	std::vector<int> vGroup;
	vGroup.reserve(vCrates.size());
	std::vector<char> vInGroup(vCrates.size(), 0);
	for (int seed : vSeeds)
	{
		if (vInGroup[(size_t)seed])
		{
			continue;
		}
		vInGroup[(size_t)seed] = 1;
		vGroup.push_back(seed);
	}
	for (size_t cursor = 0; cursor < vGroup.size(); ++cursor)
	{
		for (size_t other = 0; other < vCrates.size(); ++other)
		{
			if (vInGroup[other] || !cratesSideBySide(vCrates[(size_t)vGroup[cursor]], vCrates[other]))
			{
				continue;
			}
			vInGroup[other] = 1;
			vGroup.push_back((int)other);
		}
	}
	bool addedPile = true;
	while (addedPile)
	{
		addedPile = false;
		for (size_t other = 0; other < vCrates.size(); ++other)
		{
			if (vInGroup[other])
			{
				continue;
			}
			for (int member : vGroup)
			{
				if (!crateRestsOn(vCrates[other], vCrates[(size_t)member]))
				{
					continue;
				}
				vInGroup[other] = 1;
				vGroup.push_back((int)other);
				addedPile = true;
				break;
			}
		}
	}

	std::vector<const PhysicsShapeRecord*> vpStaticShapes;
	vpStaticShapes.reserve(mShapes.size());
	for (const std::unique_ptr<PhysicsShapeRecord>& shape : mShapes)
	{
		vpStaticShapes.push_back(shape.get());
	}

	std::vector<PhysicsShapeRecord> vBlockers;
	vBlockers.reserve(vCrates.size());
	for (size_t index = 0; index < vCrates.size(); ++index)
	{
		if (vInGroup[index])
		{
			continue;
		}
		PhysicsShapeRecord blocker;
		blocker.mpEntity = vCrates[index].mEntity;
		blocker.mHitbox = vCrates[index].mHitbox;
		blocker.mEdges = vCrates[index].mEdges;
		vBlockers.push_back(blocker);
	}

	const int maxSlide = budget - nearestGap;
	int groupDistance = maxSlide;
	for (int member : vGroup)
	{
		std::vector<const PhysicsShapeRecord*> vpShapes = vpStaticShapes;
		vpShapes.reserve(vpStaticShapes.size() + vBlockers.size());
		for (const PhysicsShapeRecord& blocker : vBlockers)
		{
			vpShapes.push_back(&blocker);
		}
		const int travel = clippedDelta(vCrates[(size_t)member].mHitbox, desiredDeltaX > 0 ? groupDistance : -groupDistance, vpShapes, filter, context, kCrateCornerPixels);
		const int distance = sameDirectionDistance(travel, desiredDeltaX);
		if (distance < groupDistance)
		{
			groupDistance = distance;
		}
	}

	const int playerDistance = sameDirectionDistance(clippedDelta(player, desiredDeltaX, vpStaticShapes, filter, context), desiredDeltaX);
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
	slide.mGroup.reserve(vGroup.size());
	for (int member : vGroup)
	{
		slide.mGroup.push_back(vCrates[(size_t)member].mEntity);
	}
	return slide;
}

int PhysicsWorld::crateCornerRise(const Hitbox& box, PhysicsShapeFilter filter, void* context) const
{
	if (!isActive() || box.getWidth() <= 0 || box.getHeight() <= 0)
	{
		return 0;
	}

	std::vector<const PhysicsShapeRecord*> vpShapes;
	vpShapes.reserve(mShapes.size());
	for (const std::unique_ptr<PhysicsShapeRecord>& shape : mShapes)
	{
		vpShapes.push_back(shape.get());
	}

	const int bottom = box.getBottomRight().getY();
	const int left = box.getTopLeft().getX();
	const int right = box.getBottomRight().getX();
	int surface = bottom;
	bool found = false;
	for (const PhysicsShapeRecord* pShape : vpShapes)
	{
		if (!shapeIsUsed(*pShape, filter, context) || pShape->mSensor || pShape->mEdges.mTop == EEntityEdgeType_NON_EXISTENT)
		{
			continue;
		}
		const Hitbox& ground = pShape->mHitbox;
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
	const int allowedTop = clipVertical(box, -rise, vpShapes, filter, context);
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
	Hitbox* pUpper = &current;
	Hitbox* pLower = &other;
	if (other.getCenter().getY() < current.getCenter().getY())
	{
		pUpper = &other;
		pLower = &current;
	}

	const int deltaY = pLower->getTopLeft().getY() - pUpper->getHeight() - pUpper->getTopLeft().getY();
	if (deltaY < 0)
	{
		pUpper->updateTopLeftY(deltaY);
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

void settleCrateStacks(const std::vector<Hitbox*>& vpCrates)
{
	const int passes = (int)vpCrates.size();
	for (int pass = 0; pass < passes; ++pass)
	{
		for (size_t i = 0; i < vpCrates.size(); ++i)
		{
			Hitbox* pFirst = vpCrates[i];
			if (pFirst == nullptr)
			{
				continue;
			}
			for (size_t j = i + 1; j < vpCrates.size(); ++j)
			{
				Hitbox* pSecond = vpCrates[j];
				if (pSecond == nullptr || !cratesStackedVertically(*pFirst, *pSecond))
				{
					continue;
				}
				seatCrateOnSupport(*pFirst, *pSecond);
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

OverlapBody::OverlapBody(Entity& entity, Hitbox& hitbox)
{
	mpEntity = &entity;
	mHitbox = hitbox;
}

OverlapBody::~OverlapBody() { mpEntity = nullptr; }

std::vector<Entity*> overlapHitboxes(const Hitbox& query, const std::vector<OverlapBody>& vBodies)
{
	std::vector<Entity*> vpHits;
	if (query.getWidth() <= 0 || query.getHeight() <= 0)
	{
		return vpHits;
	}
	for (const OverlapBody& body : vBodies)
	{
		if (body.mpEntity != nullptr && query.overlap(body.mHitbox))
		{
			vpHits.push_back(body.mpEntity);
		}
	}
	return vpHits;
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

std::string describeStaticContactDifference(std::vector<PhysicsContactId> vOldContacts, std::vector<PhysicsContactId> vPhysicsContacts)
{
	normalizeContacts(vOldContacts);
	normalizeContacts(vPhysicsContacts);

	std::vector<PhysicsContactId> vOnlyOld;
	std::vector<PhysicsContactId> vOnlyPhysics;
	size_t oldIndex = 0;
	size_t physicsIndex = 0;
	while (oldIndex < vOldContacts.size() || physicsIndex < vPhysicsContacts.size())
	{
		if (physicsIndex == vPhysicsContacts.size() || (oldIndex < vOldContacts.size() && contactLess(vOldContacts[oldIndex], vPhysicsContacts[physicsIndex])))
		{
			vOnlyOld.push_back(vOldContacts[oldIndex]);
			++oldIndex;
		}
		else if (oldIndex == vOldContacts.size() || contactLess(vPhysicsContacts[physicsIndex], vOldContacts[oldIndex]))
		{
			vOnlyPhysics.push_back(vPhysicsContacts[physicsIndex]);
			++physicsIndex;
		}
		else
		{
			++oldIndex;
			++physicsIndex;
		}
	}

	if (vOnlyOld.empty() && vOnlyPhysics.empty())
	{
		return {};
	}

	std::ostringstream out;
	out << "Only hitbox: ";
	appendContacts(out, vOnlyOld);
	out << ". Only Box2D: ";
	appendContacts(out, vOnlyPhysics);
	out << ".";
	return out.str();
}