#include "worldDataHelpers.h"


bool playerShapeBlocks(const PhysicsShapeRecord& shape, void* context)
{
	(void)context;
	if (shape.mIsLevelBound)
	{
		return true;
	}
	return shape.mpEntity != nullptr && shape.mpEntity->mIsVisible;
}

void clampPlayerToLevelWindow(Hitbox& hitbox, const Hitbox& levelHitbox, bool& fellInPit)
{
	fellInPit = false;
	if (hitbox.getTopLeft().getX() <= 0)
	{
		hitbox.setTopLeftX(1);
	}
	else if (hitbox.getBottomRight().getX() >= levelHitbox.getBottomRight().getX())
	{
		hitbox.setTopLeftX(levelHitbox.getBottomRight().getX() - hitbox.getWidth() - 1);
	}
	if (hitbox.getTopLeft().getY() <= 0)
	{
		hitbox.setTopLeftY(1);
	}
	else if (hitbox.getBottomRight().getY() >= levelHitbox.getBottomRight().getY())
	{
		fellInPit = true;
	}
}

Vect2 carryPlayerWithMovingPlatforms(Level& level, const Hitbox& playerStart, Vect2 desiredTopLeft, EDirection vertical)
{
	Platform* pBestPlatform = nullptr;
	int bestEmbed = 0;
	int bestOverlap = -1;
	Hitbox bestStart;
	Hitbox bestResolved;

	for (Platform* pPlatform : level.mvpActiveNonStaticPlatforms)
	{
		if (pPlatform == nullptr || !pPlatform->mIsVisible || pPlatform->getCharacterType() != EEntityCharacterTypes_P_MOVING_PLATFORM)
		{
			continue;
		}

		MovementManager& movement = pPlatform->getMovementManager();
		const EEntityEdgeType topEdge = movement.getEdgeType(EBoxSide_TOP);
		const Hitbox& resolved = movement.getHitbox();
		const Hitbox platformStart(
			Vect2(resolved.getTopLeft().getX() - movement.getXChange(), resolved.getTopLeft().getY() - movement.getYChange()),
			resolved.getWidth(),
			resolved.getHeight());
		if (!riderStandsOnPlatform(playerStart, vertical, platformStart, topEdge))
		{
			continue;
		}

		const int embed = playerStart.getBottomRight().getY() - platformStart.getTopLeft().getY();
		const int overlap = rangeOverlapDistance(
			playerStart.getTopLeft().getX(), playerStart.getBottomRight().getX(),
			platformStart.getTopLeft().getX(), platformStart.getBottomRight().getX());
		if (pBestPlatform == nullptr || embed < bestEmbed || (embed == bestEmbed && overlap > bestOverlap))
		{
			pBestPlatform = pPlatform;
			bestEmbed = embed;
			bestOverlap = overlap;
			bestStart = platformStart;
			bestResolved = resolved;
		}
	}

	if (pBestPlatform == nullptr)
	{
		return desiredTopLeft;
	}
	return carriedRiderTopLeft(playerStart, desiredTopLeft, vertical, bestStart, bestResolved, pBestPlatform->getMovementManager().getEdgeType(EBoxSide_TOP));
}

std::vector<CrateMover> visibleCrates(Level& level)
{
	std::vector<CrateMover> vpCrates;
	for (Platform* pPlatform : level.mvpActiveNonStaticPlatforms)
	{
		if (pPlatform == nullptr || !pPlatform->mIsVisible || pPlatform->getSubClassType() != EEntitySubClassTypes_CRATE)
		{
			continue;
		}
		CrateMover mover;
		mover.mpEntity = pPlatform;
		mover.mHitbox = pPlatform->getMovementManager().getHitbox();
		mover.mEdges = pPlatform->getMovementManager().getHitboxEdges();
		vpCrates.push_back(mover);
	}
	return vpCrates;
}

void syncVisibleCrates(PhysicsWorld& physics, Level& level, const CrateGroupSlide& slide, int groupDx)
{
	for (Platform* pPlatform : level.mvpActiveNonStaticPlatforms)
	{
		if (pPlatform == nullptr || !pPlatform->mIsVisible || pPlatform->getSubClassType() != EEntitySubClassTypes_CRATE)
		{
			continue;
		}
		int dx = 0;
		for (Entity* pMember : slide.mvpGroup)
		{
			if (pMember == pPlatform)
			{
				dx = groupDx;
				break;
			}
		}
		Hitbox& hitbox = pPlatform->getMovementManager().getHitbox();
		int rise = 0;
		if (dx != 0)
		{
			hitbox.updateTopLeftX(dx);
			rise = physics.crateCornerRise(hitbox, playerShapeBlocks, nullptr);
			if (rise > 0)
			{
				hitbox.updateTopLeftY(-rise);
			}
		}
		physics.syncCrateBody(pPlatform, hitbox, Vect2(dx, -rise));
	}
}

void settleVisibleCrateStacks(Level& level)
{
	std::vector<Hitbox*> vpCrates;
	for (Platform* pPlatform : level.mvpActiveNonStaticPlatforms)
	{
		if (pPlatform == nullptr || !pPlatform->mIsVisible || pPlatform->getSubClassType() != EEntitySubClassTypes_CRATE)
		{
			continue;
		}
		vpCrates.push_back(&pPlatform->getMovementManager().getHitbox());
	}
	settleCrateStacks(vpCrates);
}

bool isTimedUpdraft(const Entity* pSensor)
{
	if (pSensor == nullptr || !pSensor->mIsVisible || pSensor->getSubClassType() != EEntitySubClassTypes_AREA_EFFECT)
	{
		return false;
	}
	const AreaEffectPlatform* pArea = (const AreaEffectPlatform*)pSensor;
	return pArea->mEffectDirection == EDirection_UP && pArea->mLaunchDurationFrames > 0;
}

void pressWeightPlates(Level& level, const Hitbox& mover)
{
	for (Platform* pPlate : level.mvpPlatforms)
	{
		if (pPlate == nullptr || !pPlate->mIsVisible)
		{
			continue;
		}
		const HitboxEdges& edges = pPlate->getMovementManager().getHitboxEdges();
		if (!restsOnWeightSensitive(mover, pPlate->getMovementManager().getHitbox(), edges.mTop))
		{
			continue;
		}
		pPlate->activate();
		const int codeNumber = pPlate->mCodeNumber;
		for (Platform* pGate : level.mvpPlatforms)
		{
			if (pGate != nullptr
				&& pGate->getCharacterType() == EEntityCharacterTypes_P_PRESSURE_OPERATED_GATE
				&& pGate->mCodeNumber == codeNumber)
			{
				pGate->hide();
			}
		}
	}
}