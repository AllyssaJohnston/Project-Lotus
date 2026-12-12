#include "physicsWorld.h"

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
	mvPlatformBodies.clear();
	mvCrateBodies.clear();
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
	addStaticShape(Hitbox(Vect2(-mLevelBoundThicknessPixels, 0), mLevelBoundThicknessPixels, bottom), solid, nullptr, true);
	// Right wall. Inner face is the level hitbox's right edge.
	addStaticShape(Hitbox(Vect2(right, 0), mLevelBoundThicknessPixels, bottom), solid, nullptr, true);
	// Ceiling. Inner face is y = 0. There is no floor, because the bottom is a pit.
	addStaticShape(Hitbox(Vect2(0, -mLevelBoundThicknessPixels), right, mLevelBoundThicknessPixels), solid, nullptr, true);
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
	for (const PlatformBody& slot : mvPlatformBodies)
	{
		if (slot.mpEntity == pEntity)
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
	for (PlatformBody& candidate : mvPlatformBodies)
	{
		if (candidate.mpEntity == pEntity)
		{
			pSlot = &candidate;
			break;
		}
	}
	if (pSlot == nullptr)
	{
		mvPlatformBodies.push_back(PlatformBody{});
		pSlot = &mvPlatformBodies.back();
		pSlot->mpEntity = pEntity;
	}

	parkKinematicBody(pSlot->mBody, pSlot->mWidth, pSlot->mHeight, resolved, appliedDelta);
	return pSlot->mBody;
}

b2BodyId PhysicsWorld::crateBody(const Entity* pEntity) const
{
	for (const PlatformBody& slot : mvCrateBodies)
	{
		if (slot.mpEntity == pEntity)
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
	for (PlatformBody& candidate : mvCrateBodies)
	{
		if (candidate.mpEntity == pEntity)
		{
			pSlot = &candidate;
			break;
		}
	}
	if (pSlot == nullptr)
	{
		mvCrateBodies.push_back(PlatformBody{});
		pSlot = &mvCrateBodies.back();
		pSlot->mpEntity = pEntity;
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
	keepContactedSeeds(vCrates, player, vSeeds);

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
	const bool pushRight = desiredDeltaX > 0;
	for (size_t cursor = 0; cursor < vGroup.size(); ++cursor)
	{
		for (size_t other = 0; other < vCrates.size(); ++other)
		{
			if (vInGroup[other] || !crateAhead(vCrates[(size_t)vGroup[cursor]], vCrates[other], pushRight))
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
		blocker.mpEntity = vCrates[index].mpEntity;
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
		const int travel = clippedDelta(vCrates[(size_t)member].mHitbox, desiredDeltaX > 0 ? groupDistance : -groupDistance, vpShapes, filter, context, mCrateCornerPixels);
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
	slide.mvpGroup.reserve(vGroup.size());
	for (int member : vGroup)
	{
		slide.mvpGroup.push_back(vCrates[(size_t)member].mpEntity);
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
		if (dip <= 0 || dip > mCrateCornerPixels)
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