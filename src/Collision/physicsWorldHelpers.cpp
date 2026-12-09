#include "physicsWorldHelpers.h"

PhysicsShapeRecord::~PhysicsShapeRecord() { mpEntity = nullptr; }

PhysicsContactId::~PhysicsContactId() { mpOwner = nullptr; }

KinematicContact::~KinematicContact() { mpShape = nullptr; }

CrateMover::~CrateMover() { mpEntity = nullptr; }

CrateGroupSlide::~CrateGroupSlide() { mvpGroup.clear(); }

OverlapBody::OverlapBody(Entity* pEntity, const Hitbox& hitbox)
{
	mpEntity = pEntity;
	mHitbox = hitbox;
}

OverlapBody::~OverlapBody() { mpEntity = nullptr; }

OverlapQuery::~OverlapQuery() { mvpHits = nullptr; }

PlatformBody::~PlatformBody() { mpEntity = nullptr; }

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

EDirection platformCarryVertical(EDirection vertical, bool jumping) { return jumping ? EDirection_UP : vertical; }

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

int clipHorizontal(const Hitbox& mover, int deltaX, const std::vector<const PhysicsShapeRecord*>& vpShapes, PhysicsShapeFilter filter, void* context, int bottomChamfer, bool stopOnUpdrafts)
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

int clipVertical(const Hitbox& mover, int deltaY, const std::vector<const PhysicsShapeRecord*>& shapes, PhysicsShapeFilter filter, void* context, bool stopOnUpdrafts)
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

// A neighbor counts only when it is in front of the push. The crate under the
// player, behind the contact, stays where it is.
bool crateAhead(const CrateMover& from, const CrateMover& other, bool pushRight)
{
	if (!cratesSideBySide(from, other))
	{
		return false;
	}
	if (pushRight)
	{
		return other.mHitbox.getCenter().getX() > from.mHitbox.getCenter().getX();
	}
	return other.mHitbox.getCenter().getX() < from.mHitbox.getCenter().getX();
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

int clippedDelta(const Hitbox& box, int deltaX, const std::vector<const PhysicsShapeRecord*>& shapes, PhysicsShapeFilter filter, void* context, int bottomChamfer)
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

// Several crates in one column can overlap the player. Keep the ones overlapped
// the most. When that tie is a stack, keep the upper crate so the support stays put.
void keepContactedSeeds(const std::vector<CrateMover>& crates, const Hitbox& player, std::vector<int>& seeds)
{
	if (seeds.size() <= 1)
	{
		return;
	}

	int bestOverlap = 0;
	for (int seed : seeds)
	{
		const int overlap = verticalOverlap(player, crates[(size_t)seed].mHitbox);
		if (overlap > bestOverlap)
		{
			bestOverlap = overlap;
		}
	}

	std::vector<int> contacted;
	for (int seed : seeds)
	{
		if (verticalOverlap(player, crates[(size_t)seed].mHitbox) == bestOverlap)
		{
			contacted.push_back(seed);
		}
	}

	std::vector<int> kept;
	for (int seed : contacted)
	{
		bool supportsAnother = false;
		for (int other : contacted)
		{
			if (other != seed && crateRestsOn(crates[(size_t)other], crates[(size_t)seed]))
			{
				supportsAnother = true;
				break;
			}
		}
		if (!supportsAnother)
		{
			kept.push_back(seed);
		}
	}
	if (!kept.empty())
	{
		seeds = kept;
	}
}