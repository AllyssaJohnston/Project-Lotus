#include "worldData.h"


#define degToRad(angleDegrees) ((float)(angleDegrees) * M_PI / 180.0f)
#define radToDeg(angleRadians) ((float)(angleRadians) * 180.0f / M_PI)


WorldData::WorldData(ScreenObject& screenObject, SlashManager& slashManager, CollisionManager& collisionManager, LevelManager& levelManager)
		: mScreen(screenObject), mSlashManager(slashManager), mCollisionManager(collisionManager), mLevelManager(levelManager) {;}

WorldData::~WorldData()
{
	for (World* world : mvpWorlds)
	{
		delete world;
	}

	for (Projectile* projectile : mvpProjectiles)
	{
		delete projectile;
	}
}


void WorldData::getAllDynamicEntities(std::vector<Entity*>& pDynamicEntities, const Hitbox& hitbox)
{
	mvpWorlds[mCurWorldNumber]->mvpLevels[mCurLevelNumber]->mDynamicEntities.getEntitiesInHitbox(pDynamicEntities, hitbox);
	if (mPlayer.getMovementManager().getHitbox().overlap(hitbox)) 
	{
		pDynamicEntities.push_back(&mPlayer);
	}
	for (Projectile* projectile : mvpProjectiles)
	{
		if (projectile->getMovementManager().getHitbox().overlap(hitbox)) 
		{
			pDynamicEntities.push_back(projectile);
		}
	}
}

void WorldData::getAllStaticEntities(std::vector<Entity*>& pStaticEntities, const Hitbox& hitbox) 
{
	mvpWorlds[mCurWorldNumber]->mvpLevels[mCurLevelNumber]->mStaticEntities.getEntitiesInHitbox(pStaticEntities, hitbox);
}

void WorldData::entityPreTickCalcMovement()
{
	Level* pCurLevel = mvpWorlds[mCurWorldNumber]->mvpLevels[mCurLevelNumber];

	// PLAYER
	mPlayer.preTick();
	mPlayer.tick();

	pCurLevel->removeInactiveEntitiesFromActiveEntitiesVector();

	// REGULAR PLATFORMS
	for (Platform* pCurPlatform : pCurLevel->mvpPlatforms)
	{
		pCurPlatform->preTick();
	}

	// NON STATIC PLATFORMS
	for (Platform* pCurPlatform : pCurLevel->mvpActiveNonStaticPlatforms)
	{
		pCurPlatform->preTick();
		pCurPlatform->tick();
	}

	// ENEMIES
	for (Enemy* pCurEnemy : pCurLevel->mvpActiveEnemies)
	{
		pCurEnemy->preTick();
		if (pCurEnemy->shouldShootProjectile())
		{
			enemyShootProjectile(*pCurEnemy);
		}
		pCurEnemy->tick();
	}

	// PROJECTILES
	for (Projectile* pCurProjectile : mvpProjectiles)
	{
		pCurProjectile->preTick();
		pCurProjectile->tick();
	}

	// COLLECTIBLES
	for (Collectible* pCurCollectible : pCurLevel->mvpActiveCollectibles)
	{
		pCurCollectible->preTick();
		pCurCollectible->tick();
	}
	pCurLevel = nullptr;
	mSlashManager.tick(mPlayer.getMovementManager());
}


void WorldData::createLevelChunk()
{
	int levelChunkX1 = 0;
	int levelChunkY1 = (mScreen.mGameLevelChunkHeight / 2); // half way through screen

	mCurLevelChunk = (CoordsX1Y1WidthHeight(levelChunkX1, levelChunkY1, mScreen.mGameLevelChunkWidth, mScreen.mGameLevelChunkHeight));
}

void WorldData::updateCurLevelChunk()
{
	Level* pCurLevel = mvpWorlds[mCurWorldNumber]->mvpLevels[mCurLevelNumber];
	MovementManager& movementManager = mPlayer.getMovementManager();
	const int playerX = movementManager.getHitbox().getTopLeft().getX();
	const int playerY = movementManager.getHitbox().getTopLeft().getY();
	int levelChunkCenterX = mCurLevelChunk.getHitbox().getTopLeft().getX() + (mCurLevelChunk.getHitbox().getWidth()   / 2);
	int levelChunkCenterY = mCurLevelChunk.getHitbox().getTopLeft().getY() + (mCurLevelChunk.getHitbox().getHeight()  / 2);

	const int distanceFromPlayer = getDistanceBetweenPoints(movementManager.getHitbox().getTopLeft(), mCurLevelChunk.getHitbox().getTopLeft());

	// move towards player
	levelChunkCenterX -= int((levelChunkCenterX - playerX) / 4);
	levelChunkCenterY -= int((levelChunkCenterY - playerY) / 4);


	int levelChunkX1 = levelChunkCenterX - (mCurLevelChunk.getHitbox().getWidth()  / 2);
	int levelChunkY1 = levelChunkCenterY - (mCurLevelChunk.getHitbox().getHeight() / 2);


	if (levelChunkX1 < 0)
	{
		levelChunkX1 = 0;
	}
	if (levelChunkX1 + mScreen.mGameLevelChunkWidth > pCurLevel->mHitbox.getBottomRight().getX())
	{
		levelChunkX1 = pCurLevel->mHitbox.getBottomRight().getX() - mScreen.mGameLevelChunkWidth;
	}
	if (levelChunkY1 < 0)
	{
		levelChunkY1 = 0;
	}
	if (levelChunkY1 + mScreen.mGameLevelChunkHeight > pCurLevel->mHitbox.getBottomRight().getY())
	{
		levelChunkY1 = pCurLevel->mHitbox.getBottomRight().getY() - mScreen.mGameLevelChunkHeight;
	}

	mCurLevelChunk.updateCoords(Vect2(levelChunkX1, levelChunkY1));
	pCurLevel = nullptr;
}

void WorldData::updateBackgroundEffects()
{
	Level* pCurLevel = mvpWorlds[mCurWorldNumber]->mvpLevels[mCurLevelNumber];
	for (CircleEffect* pCurBackgroundEffect : pCurLevel->mvpBackgroundEffects)
	{	
		pCurBackgroundEffect->move();
	}
	pCurLevel = nullptr;
}

static void resolveMovingPlatformKinematic(PhysicsWorld& physics, Entity& entity, const Hitbox& levelHitbox);
static void resolveEnemyKinematic(WorldData& world, Entity& entity, const Hitbox& levelHitbox);
static void resolveProjectileKinematic(WorldData& world, Entity& entity, const Hitbox& levelHitbox);
static bool playerShapeBlocks(const PhysicsShapeRecord& shape, void* context);
static void pressWeightPlates(Level& level, const Hitbox& mover);
static void settleVisibleCrateStacks(Level& level);

void WorldData::updateNonstaticMovement(std::vector<Entity*>& vpNonstaticEntities)
{
	Level* pCurLevel = mvpWorlds[mCurWorldNumber]->mvpLevels[mCurLevelNumber];
	for (Entity* pCurEntity : vpNonstaticEntities)
	{
		// The kinematic sweep reads the hitbox as the start of this frame's move.
		if (pCurEntity->getCharacterType() == EEntityCharacterTypes_P_MOVING_PLATFORM)
		{
			resolveMovingPlatformKinematic(mPhysicsWorld, *pCurEntity, pCurLevel->mHitbox);
			continue;
		}
		if (pCurEntity->getClassType() == EEntityClassTypes_ENEMY)
		{
			resolveEnemyKinematic(*this, *pCurEntity, pCurLevel->mHitbox);
			continue;
		}
		if (pCurEntity->getClassType() == EEntityClassTypes_PROJECTILE)
		{
			resolveProjectileKinematic(*this, *pCurEntity, pCurLevel->mHitbox);
			continue;
		}
		if (pCurEntity == &mPlayer)
		{
			continue;
		}
		pCurEntity->getMovementManager().moveToWantToMoveTo();
	}
}

void WorldData::entityCollisions()
{
	Level* pCurLevel = mvpWorlds[mCurWorldNumber]->mvpLevels[mCurLevelNumber];

	// MOVE
	// get all nonstatic in level
	std::vector <Entity*> vpNonstaticEntities;
	getAllDynamicEntities(vpNonstaticEntities, pCurLevel->getHitbox());

	updateNonstaticMovement(vpNonstaticEntities);
	vpNonstaticEntities.clear();

	// COLLISION
	updatePlayerCollisions();
	
	updateCurLevelChunk();

	// NON STATIC PLATFORMS
	for (Platform* pCurPlatform : pCurLevel->mvpActiveNonStaticPlatforms)
	{
		// A swept platform is already against the static world. Separating it
		// again would move it after the rider was parented to that delta.
		const bool placedBySweep = pCurPlatform->getCharacterType() == EEntityCharacterTypes_P_MOVING_PLATFORM
			&& pCurPlatform->mIsVisible;
		// Check if pressure plates have a crate on them before separate() pops the crate up.
		if (pCurPlatform->mIsVisible
			&& pCurPlatform->getCharacterType() == EEntityCharacterTypes_P_ARMORED_CRATE)
		{
			pressWeightPlates(*pCurLevel, pCurPlatform->getMovementManager().getHitbox());
		}
		if (!placedBySweep)
		{
			collideWithWorld(*pCurPlatform);
			collideWithPlatforms(*pCurPlatform);
		}
		collideWithNonStaticPlatforms(*pCurPlatform);
		collideWithEnemies(*pCurPlatform);
	}

	// Seat crates again so a crate that was resting on a crate still in the floor ends on the corrected pile.
	settleVisibleCrateStacks(*pCurLevel);

	// ENEMIES
	for (Enemy* pCurEnemy : pCurLevel->mvpActiveEnemies)
	{
		if (pCurEnemy->mIsVisible && pCurEnemy->getAmAlive())
		{
			MovementManager& movement = pCurEnemy->getMovementManager();
			const EEntityMovementPath path = movement.getPath();
			const bool watchesLedges = path == EEntityMovementPath_HORIZONTAL_CAN_FALL || path == EEntityMovementPath_DIAGONAL;
			// A flyer keeps going past a ledge. Turning one here flips a diagonal
			// flyer whose probe misses on both sides.
			if (watchesLedges
				&& movement.getMovementCode() != EEntityMovements_JUMP
				&& movement.getMovementCode() != EEntityMovements_FLY)
			{
				const int reach = std::max( movement.getMovementVect2().getX(), 1);
				const EDirection facing = movement.getCurDirection();
				const int footDepth = 5;
				// Open air has no ground ahead either. Turning there flips the
				// enemy every frame, and two quick flips pause movement.
				const Hitbox& feet = movement.getHitbox();
				if ((facing == EDirection_LEFT || facing == EDirection_RIGHT)
					&& mPhysicsWorld.feetOnGround(feet, footDepth, playerShapeBlocks, nullptr)
					&& !mPhysicsWorld.footHasGround(feet, facing, reach, footDepth, playerShapeBlocks, nullptr))
				{
					// reached edge of ground in front of feet
					const EDirection away = returnOppositeDirection(facing);
					if (movement.getCurDirection() != away)
					{
						movement.collided(facing);
						if (movement.getDidSwitchedDir())
						{
							pCurEnemy->setTrapped();
						}
					}
				}
			}
		}
		collideWithNonStaticPlatforms(*pCurEnemy);
		collideWithEnemies(*pCurEnemy);
	}

	// PROJECTILES
	for (Projectile* pCurProjectile : mvpProjectiles)
	{
		if (!pCurProjectile->getAmAlive())
		{
			collideWithWorld(*pCurProjectile);
			collideWithPlatforms(*pCurProjectile);
			collideWithNonStaticPlatforms(*pCurProjectile);
		}
		collideWithEnemies(*pCurProjectile);
	}

	// SLASH COLLISIONS
	slashCollisions();

	pCurLevel = nullptr;
}

void WorldData::slashCollisions()
{
	Level* pCurLevel = mvpWorlds[mCurWorldNumber]->mvpLevels[mCurLevelNumber];
	if (mSlashManager.mCurSlash)
	{
		std::vector<EntityDistance> vStruckEntities;
		int closestBlockingDistance = INT_MAX;
		std::vector<Entity*> vpEntities = pCurLevel->getAllActiveEntities();
		std::vector<OverlapBody> bodies;
		bodies.reserve(vpEntities.size());
		for (Entity* pEntity : vpEntities)
		{
			if (!pEntity->getAmAlive())
			{
				continue;
			}
			OverlapBody body{ *pEntity, pEntity->getMovementManager().getHitbox() };
			bodies.push_back(body);
		}

		const Hitbox& slashHitbox = mSlashManager.mHitbox;
		for (Entity* pEntity : overlapHitboxes(slashHitbox, bodies))
		{
			if (pEntity->mVulnerableToProjectiles)
			{
				vStruckEntities.push_back(EntityDistance(*pEntity, getEntityDistance(*pEntity, mPlayer, slashHitbox, mSlashManager.mCurRotation)));
			}
			else
			{
				const int curBlockingDistance = getEntityDistance(*pEntity, mPlayer, slashHitbox, mSlashManager.mCurRotation);
				if (closestBlockingDistance < curBlockingDistance)
				{
					closestBlockingDistance = curBlockingDistance;
				}
			}
		}

		for (const EntityDistance& curEntityDistance : vStruckEntities)
		{
			if (curEntityDistance.mDistance < closestBlockingDistance)
			{
				// entity closer, will be hit
				const bool instantDeath = true;
				killedCharacter(curEntityDistance.mEntity, instantDeath);
			}
		}
	}
	pCurLevel = nullptr;
}

static bool playerShapeBlocks(const PhysicsShapeRecord& shape, void* context)
{
	(void)context;
	if (shape.mIsLevelBound)
	{
		return true;
	}
	return shape.mpEntity != nullptr && shape.mpEntity->mIsVisible;
}

static void clampPlayerToLevelWindow(Hitbox& hitbox, const Hitbox& levelHitbox, bool& fellInPit)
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

static void resolveMovingPlatformKinematic(PhysicsWorld& physics, Entity& entity, const Hitbox& levelHitbox)
{
	MovementManager& movement = entity.getMovementManager();
	if (!entity.mIsVisible)
	{
		movement.moveToWantToMoveTo();
		return;
	}

	const Hitbox start = movement.getHitbox();
	const Vect2 desired = movement.getAttemptMove().mWantToMoveTo;
	const KinematicMove swept = physics.sweepKinematic(start, desired, playerShapeBlocks, nullptr);
	Hitbox& resolvedHitbox = movement.getHitbox();
	resolvedHitbox.setTopLeft(swept.mResolved.getTopLeft());

	const EEntityMovementPath path = movement.getPath();
	const bool usesX = path == EEntityMovementPath_HORIZONTAL || path == EEntityMovementPath_HORIZONTAL_CAN_FALL || path == EEntityMovementPath_DIAGONAL;
	const bool usesY = path == EEntityMovementPath_VERTICAL || path == EEntityMovementPath_DIAGONAL;
	const int resolvedX = resolvedHitbox.getTopLeft().getX();
	const int resolvedY = resolvedHitbox.getTopLeft().getY();
	if (usesX && resolvedX != desired.getX())
	{
		movement.collided(desired.getX() > resolvedX ? EDirection_RIGHT : EDirection_LEFT);
	}
	if (usesY && resolvedY != desired.getY())
	{
		movement.collided(desired.getY() > resolvedY ? EDirection_DOWN : EDirection_UP);
	}

	// The sweep has no floor. Turn a vertical platform around
	// at the pit and pull everyone back inside.
	if (levelHitbox.getBottomRight().getY() > 0 && resolvedHitbox.getBottomRight().getY() >= levelHitbox.getBottomRight().getY())
	{
		if (path == EEntityMovementPath_VERTICAL)
		{
			resolvedHitbox.setTopLeftY(levelHitbox.getBottomRight().getY() - resolvedHitbox.getHeight() - movement.getMovementVect2().getY());
			movement.collided(EDirection_DOWN);
		}
		else
		{
			resolvedHitbox.setTopLeftY(movement.getMovementVect2().getY());
		}
	}

	if (movement.getDidSwitchedDir())
	{
		entity.setTrapped();
	}

	const Vect2 applied(
		resolvedHitbox.getTopLeft().getX() - start.getTopLeft().getX(),
		resolvedHitbox.getTopLeft().getY() - start.getTopLeft().getY());
	physics.syncPlatformBody(&entity, resolvedHitbox, applied);
}

static void resolveEnemyKinematic(WorldData& world, Entity& entity, const Hitbox& levelHitbox)
{
	MovementManager& movement = entity.getMovementManager();
	if (!entity.mIsVisible || !entity.getAmAlive())
	{
		movement.moveToWantToMoveTo();
		return;
	}

	const Hitbox start = movement.getHitbox();
	const Vect2 desired = movement.getAttemptMove().mWantToMoveTo;
	const KinematicMove swept = world.mPhysicsWorld.sweepKinematic(start, desired, playerShapeBlocks, nullptr);
	Hitbox& resolvedHitbox = movement.getHitbox();
	resolvedHitbox.setTopLeft(swept.mResolved.getTopLeft());

	const EEntityMovementPath path = movement.getPath();
	const bool usesX = path == EEntityMovementPath_HORIZONTAL || path == EEntityMovementPath_HORIZONTAL_CAN_FALL || path == EEntityMovementPath_DIAGONAL;
	const bool usesY = path == EEntityMovementPath_VERTICAL || path == EEntityMovementPath_DIAGONAL;
	const int resolvedX = resolvedHitbox.getTopLeft().getX();
	const int resolvedY = resolvedHitbox.getTopLeft().getY();
	if (usesX && resolvedX != desired.getX())
	{
		movement.collided(desired.getX() > resolvedX ? EDirection_RIGHT : EDirection_LEFT);
	}
	if (usesY && resolvedY != desired.getY())
	{
		movement.collided(desired.getY() > resolvedY ? EDirection_DOWN : EDirection_UP);
	}

	// The sweep has no floor. Turn a vertical enemy around
	// at the pit and pull everyone back inside.
	if (levelHitbox.getBottomRight().getY() > 0 && resolvedHitbox.getBottomRight().getY() >= levelHitbox.getBottomRight().getY())
	{
		if (path == EEntityMovementPath_VERTICAL)
		{
			resolvedHitbox.setTopLeftY(levelHitbox.getBottomRight().getY() - resolvedHitbox.getHeight() - movement.getMovementVect2().getY());
			movement.collided(EDirection_DOWN);
		}
		else
		{
			resolvedHitbox.setTopLeftY(movement.getMovementVect2().getY());
		}
	}

	if (movement.getDidSwitchedDir())
	{
		entity.setTrapped();
	}

	// Check if on ground
	const bool walksOnGround = path == EEntityMovementPath_HORIZONTAL || path == EEntityMovementPath_HORIZONTAL_CAN_FALL;
	movement.setOnGroundFalse();
	const bool instantDeath = true;
	for (const KinematicContact& contact : swept.mvContacts)
	{
		if (contact.mpShape == nullptr || contact.mpShape->mpEntity == nullptr)
		{
			continue;
		}
		Platform* pPlatform = (Platform*)contact.mpShape->mpEntity;
		const EEntityEdgeType edge = pPlatform->getMovementManager().getEdgeType(contact.mSide);
		const StaticContactEffects effects = effectsForStaticContact(
			contact.mSide,
			edge,
			movement.getCurDirectionY(),
			pPlatform->getCharacterType());
		spreadEdges(*pPlatform, entity);
		if (walksOnGround && effects.mGround)
		{
			movement.setOnGroundTrue(pPlatform->getMovementEffect(), pPlatform->getCurCharacteristics(), pPlatform->getMovementManager().getHitboxEdges().mTop);
			((JumpingState*)movement.getMovementStates()[EMovementStateIndex_JUMPING])->endJump();
			movement.getMovementStates()[EMovementStateIndex_JUMPING]->landed();
		}
		if (effects.mBouncy)
		{
			movement.collideWithBouncy();
		}
		if (effects.mKillsMover && willKillCharacter(entity, edge))
		{
			world.killedCharacter(entity, !instantDeath);
		}
	}

	const Vect2 applied(
		resolvedHitbox.getTopLeft().getX() - start.getTopLeft().getX(),
		resolvedHitbox.getTopLeft().getY() - start.getTopLeft().getY());
	world.mPhysicsWorld.syncPlatformBody(&entity, resolvedHitbox, applied);
}

static void resolveProjectileKinematic(WorldData& world, Entity& entity, const Hitbox& levelHitbox)
{
	MovementManager& movement = entity.getMovementManager();
	if (!entity.getAmAlive())
	{
		movement.moveToWantToMoveTo();
		return;
	}

	const Hitbox start = movement.getHitbox();
	const Vect2 desired = movement.getAttemptMove().mWantToMoveTo;
	const KinematicMove swept = world.mPhysicsWorld.sweepKinematic(start, desired, playerShapeBlocks, nullptr);
	Hitbox& resolvedHitbox = movement.getHitbox();
	resolvedHitbox.setTopLeft(swept.mResolved.getTopLeft());

	bool hitPit = false;
	if (levelHitbox.getBottomRight().getY() > 0 && resolvedHitbox.getBottomRight().getY() >= levelHitbox.getBottomRight().getY())
	{
		hitPit = true;
		resolvedHitbox.setTopLeftY(movement.getMovementVect2().getY());
	}

	bool hitSolid = !swept.mvContacts.empty();
	for (const KinematicContact& contact : swept.mvContacts)
	{
		if (contact.mpShape == nullptr || contact.mpShape->mpEntity == nullptr)
		{
			continue;
		}
		if (entity.getCharacterType() == EEntityCharacterTypes_PJ_PLAYER_PROJECTILE
			&& contact.mpShape->mpEntity->getCharacterType() == EEntityCharacterTypes_P_TARGET)
		{
			((Platform*)contact.mpShape->mpEntity)->hide();
			world.mPlayer.updateTargets(1);
		}
	}

	const Vect2 applied(
		resolvedHitbox.getTopLeft().getX() - start.getTopLeft().getX(),
		resolvedHitbox.getTopLeft().getY() - start.getTopLeft().getY());
	world.mPhysicsWorld.syncPlatformBody(&entity, resolvedHitbox, applied);

	if (hitPit || hitSolid)
	{
		const bool instantDeath = true;
		world.killedCharacter(entity, instantDeath);
	}
}

static Vect2 carryPlayerWithMovingPlatforms(Level& level, const Hitbox& playerStart, Vect2 desiredTopLeft, EDirection vertical)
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

static std::vector<CrateMover> visibleCrates(Level& level)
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

static void syncVisibleCrates(PhysicsWorld& physics, Level& level, const CrateGroupSlide& slide, int groupDx)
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

static KinematicMove resolvePlayerKinematic(WorldData& world, Level& level, MovementManager& movementManager)
{
	const Hitbox start = movementManager.getHitbox();
	const EDirection vertical = platformCarryVertical(movementManager.getCurDirectionY(), movementManager.inJump());
	Vect2 desired = carryPlayerWithMovingPlatforms(level, start, movementManager.getAttemptMove().mWantToMoveTo, vertical);
	const int wantDx = desired.getX() - start.getTopLeft().getX();
	const CrateGroupSlide slide = world.mPhysicsWorld.resolveCrateGroupSlide(visibleCrates(level), start, wantDx, playerShapeBlocks, nullptr);
	if (slide.mPushing)
	{
		desired.setX(start.getTopLeft().getX() + slide.mPlayerDeltaX);
	}
	Hitbox target(start.getTopLeft(), start.getWidth(), start.getHeight());
	target.setTopLeft(desired);

	bool fellInPit = false;
	clampPlayerToLevelWindow(target, level.mHitbox, fellInPit);
	if (fellInPit)
	{
		const bool instantDeath = true;
		world.killedCharacter(world.mPlayer, instantDeath);
	}

	const bool stopOnUpdrafts = !movementManager.airVentWaitingToFall();
	KinematicMove move = world.mPhysicsWorld.moveKinematic(start, target.getTopLeft(), playerShapeBlocks, nullptr, stopOnUpdrafts);
	movementManager.getHitbox().setTopLeft(move.mResolved.getTopLeft());

	int groupDx = 0;
	if (slide.mPushing && wantDx != 0)
	{
		const int sign = wantDx > 0 ? 1 : -1;
		int travel = sign * (move.mResolved.getTopLeft().getX() - start.getTopLeft().getX());
		if (travel < 0)
		{
			travel = 0;
		}
		int groupTravel = travel - slide.mGap;
		if (groupTravel < 0)
		{
			groupTravel = 0;
		}
		const int planned = slide.mGroupDeltaX < 0 ? -slide.mGroupDeltaX : slide.mGroupDeltaX;
		if (groupTravel > planned)
		{
			groupTravel = planned;
		}
		groupDx = sign * groupTravel;
	}
	syncVisibleCrates(world.mPhysicsWorld, level, slide, groupDx);
	return move;
}

static void settleVisibleCrateStacks(Level& level)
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

// Returns true when a teleporter should abort the rest of the player collision pass.
static bool applyStaticKinematicContacts(WorldData& world, MovementManager& movementManager, const KinematicMove& move, bool& collidedWithWallJumpable)
{
	const bool instantDeath = true;
	for (const KinematicContact& contact : move.mvContacts)
	{
		if (contact.mpShape == nullptr || contact.mpShape->mpEntity == nullptr)
		{
			continue;
		}
		Platform* pCurPlatform = (Platform*)contact.mpShape->mpEntity;
		if (!pCurPlatform->mIsVisible)
		{
			continue;
		}

		const EEntityEdgeType platformEdgeType = pCurPlatform->getMovementManager().getEdgeType(contact.mSide);
		const StaticContactEffects effects = effectsForStaticContact(
			contact.mSide,
			platformEdgeType,
			movementManager.getCurDirectionY(),
			pCurPlatform->getCharacterType());

		if (effects.mWallJump)
		{
			collidedWithWallJumpable = true;
		}
		if (effects.mSolid)
		{
			if (effects.mKillsMover && willKillCharacter(world.mPlayer, platformEdgeType))
			{
				world.killedCharacter(world.mPlayer, !instantDeath);
			}
			spreadEdges(*pCurPlatform, world.mPlayer);
			if (effects.mTeleporter)
			{
				return true;
			}
		}

		if (effects.mGate && world.mPlayer.mKeys > 0)
		{
			pCurPlatform->hide();
			world.mPlayer.updateKeys(-1);
		}
		else if (effects.mTargetGate && world.mPlayer.mTargets > 0)
		{
			pCurPlatform->hide();
			world.mPlayer.updateTargets(-1);
		}

		if (effects.mGround)
		{
			movementManager.setOnGroundTrue(pCurPlatform->getMovementEffect(), pCurPlatform->getCurCharacteristics(), pCurPlatform->getMovementManager().getHitboxEdges().mTop);
			movementManager.getMovementStates()[EMovementStateIndex_JUMPING]->landed();
			((JumpingState*)movementManager.getMovementStates()[EMovementStateIndex_JUMPING])->endJump();

			const EEntityEdgeType playerEdgeType = movementManager.getHitboxEdges().mBottom;
			if (willKillCharacter(*pCurPlatform, playerEdgeType))
			{
				world.killedCharacter(*pCurPlatform, !instantDeath);
			}
			if (effects.mBouncy)
			{
				movementManager.collideWithBouncy();
			}
			else if (effects.mCrumble)
			{
				pCurPlatform->startCrumble();
			}
		}
	}
	return false;
}

static bool isTimedUpdraft(const Entity* pSensor)
{
	if (pSensor == nullptr || !pSensor->mIsVisible || pSensor->getSubClassType() != EEntitySubClassTypes_AREA_EFFECT)
	{
		return false;
	}
	const AreaEffectPlatform* pArea = (const AreaEffectPlatform*)pSensor;
	return pArea->mEffectDirection == EDirection_UP && pArea->mLaunchDurationFrames > 0;
}

static void stepAirVentRise(WorldData& world, MovementManager& movementManager, int rise)
{
	if (rise <= 0)
	{
		return;
	}
	const Hitbox start = movementManager.getHitbox();
	Vect2 desired = start.getTopLeft();
	desired.changeY(-rise);
	const bool stopOnUpdrafts = true;
	const KinematicMove move = world.mPhysicsWorld.moveKinematic(start, desired, playerShapeBlocks, nullptr, stopOnUpdrafts);
	movementManager.getHitbox().setTopLeft(move.mResolved.getTopLeft());
}

static void applyAreaEffectPushes(WorldData& world, MovementManager& movementManager)
{
	PhysicsWorld& physics = world.mPhysicsWorld;
	bool touchingUpdraft = false;
	int launchHeight = 0;
	int launchFrames = 0;
	for (Entity* pSensor : physics.overlappingSensors(movementManager.getHitbox()))
	{
		if (pSensor == nullptr || !pSensor->mIsVisible || pSensor->getSubClassType() != EEntitySubClassTypes_AREA_EFFECT)
		{
			continue;
		}
		AreaEffectPlatform* pArea = (AreaEffectPlatform*)pSensor;
		if (pArea->mEffectDirection == EDirection_UP && pArea->mLaunchDurationFrames > 0)
		{
			touchingUpdraft = true;
			launchHeight = pArea->launchHeight();
			launchFrames = pArea->mLaunchDurationFrames;
			continue;
		}
		movementManager.push(pArea->mAreaEffectMovement, pArea->mEffectDirection);
	}

	movementManager.finishAirVentRise();
	movementManager.clearAirVentWait(touchingUpdraft, movementManager.isOnGround());
	if (!touchingUpdraft || !movementManager.wantsAirVentLaunch())
	{
		return;
	}

	movementManager.beginAirVentLaunch(launchHeight, launchFrames);
	stepAirVentRise(world, movementManager, movementManager.consumeAirVentRise());
	if (!movementManager.finishAirVentRise())
	{
		return;
	}
	bool stillTouching = false;
	for (Entity* pSensor : physics.overlappingSensors(movementManager.getHitbox()))
	{
		if (isTimedUpdraft(pSensor))
		{
			stillTouching = true;
			break;
		}
	}
	movementManager.clearAirVentWait(stillTouching, movementManager.isOnGround());
}

static void pressWeightPlates(Level& level, const Hitbox& mover)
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

void WorldData::updatePlayerCollisions()
{
	Level* pCurLevel = mvpWorlds[mCurWorldNumber]->mvpLevels[mCurLevelNumber];
	MovementManager& movementManager = mPlayer.getMovementManager();

	const bool instantDeath = true;
	const KinematicMove kinematicMove = resolvePlayerKinematic(*this, *pCurLevel, movementManager);

	movementManager.setOnGroundFalse();
	bool check = true;

	// Static platforms are contacts on the kinematic move. This list is the dynamic ones.
	std::vector <Entity*> vpPlatformEntities;
	pCurLevel->mDynamicEntities.getEntitiesInHitbox(vpPlatformEntities, movementManager.getHitbox(), EEntityClassTypes_PLATFORM);

	mPlayer.mCanWallJump = false;
	bool collidedWithWallJumpable = false;
	if (applyStaticKinematicContacts(*this, movementManager, kinematicMove, collidedWithWallJumpable))
	{
		return;
	}
	for (Entity* pEntity : vpPlatformEntities)
	{
		Platform* pCurPlatform = (Platform*)pEntity;

		Hitbox& curPlatformHitbox = pCurPlatform->getMovementManager().getHitbox();
		if (pCurPlatform->mIsVisible)
		{
			bool fallenOnIt = false;
			bool doSeparate = false;
			EBoxSide playerSeparationPath = curPlatformHitbox.separate(movementManager.getHitbox(), doSeparate);
			EBoxSide platformSeparationPath = movementManager.getHitbox().separate(curPlatformHitbox, doSeparate);

			if (platformSeparationPath == EBoxSide_TOP and (movementManager.getCurDirectionY() == EDirection_NONE or movementManager.getCurDirectionY() == EDirection_DOWN))
			{
				fallenOnIt = true;
			}

			EEntityEdgeType playerEdgeType = movementManager.getEdgeType(playerSeparationPath);
			EEntityEdgeType platformEdgeType = pCurPlatform->getMovementManager().getEdgeType(platformSeparationPath);
			
			if (platformEdgeType == EEntityEdgeType_WALL_JUMPABLE)
			{
				collidedWithWallJumpable = true;
			}
			if (platformEdgeType == EEntityEdgeType_NON_EXISTENT)
			{
				// PASS
			}
			else if (platformEdgeType == EEntityEdgeType_MOVEABLE)
			{
				// The crate group already moved this push.
				doSeparate = true;
				platformSeparationPath = movementManager.getHitbox().separate(curPlatformHitbox, doSeparate);
			}
			else
			{
				doSeparate = true;
				platformSeparationPath = movementManager.getHitbox().separate(curPlatformHitbox, doSeparate);

				if (willKillCharacter(mPlayer, platformEdgeType))
				{
					killedCharacter(mPlayer, !instantDeath);
				}

				spreadEdges(*pCurPlatform, mPlayer);

				// check for special cases
				if (platformEdgeType == EEntityEdgeType_TELEPORTER)
				{
					// TODO TELEPORT
					return;
				}

			}

			if (pCurPlatform->getCharacterType() == EEntityCharacterTypes_P_GATE and pCurPlatform->mIsVisible)
			{
				if (mPlayer.mKeys > 0)
				{
					pCurPlatform->hide();
					mPlayer.updateKeys(-1);
				}
			}
			else if (pCurPlatform->getCharacterType() == EEntityCharacterTypes_P_TARGET_GATE and pCurPlatform->mIsVisible)
			{
				if (mPlayer.mTargets > 0)
				{
					pCurPlatform->hide();
					mPlayer.updateTargets(-1);
				}
			}

			if (fallenOnIt)
			{
				movementManager.setOnGroundTrue(pCurPlatform->getMovementEffect(), pCurPlatform->getCurCharacteristics(), pCurPlatform->getMovementManager().getHitboxEdges().mTop);
				movementManager.getMovementStates()[EMovementStateIndex_JUMPING]->landed();
				((JumpingState*)movementManager.getMovementStates()[EMovementStateIndex_JUMPING])->endJump();

				playerEdgeType = movementManager.getHitboxEdges().mBottom;
				platformEdgeType = pCurPlatform->getMovementManager().getHitboxEdges().mTop;

				if (willKillCharacter(*pCurPlatform, playerEdgeType))
				{
					killedCharacter(*pCurPlatform, !instantDeath);
				}
				if (platformEdgeType == EEntityEdgeType_BOUNCY)
				{
					movementManager.collideWithBouncy();
				}
				else if (platformEdgeType == EEntityEdgeType_CRUMBLING)
				{
					pCurPlatform->startCrumble();
				}
				else if (pCurPlatform->getType() == EEntityType_NON_STATIC)
				{
					// The kinematic carry already parented the player to a moving platform.
					if (pCurPlatform->getCharacterType() != EEntityCharacterTypes_P_MOVING_PLATFORM)
					{
						mCollisionManager.addRidingContact(mPlayer, *pCurPlatform);
					}
				}
			}
		}
	}

	vpPlatformEntities.clear();

	if (collidedWithWallJumpable && !movementManager.isOnGround())
	{
		mPlayer.mCanWallJump = true;
	}

	applyAreaEffectPushes(*this, movementManager);

	// ENEMIES
	std::vector <Entity*> vpEnemyEntities;
	pCurLevel->mDynamicEntities.getEntitiesInHitbox(vpEnemyEntities, movementManager.getHitbox(), EEntityClassTypes_ENEMY);
	for (Entity* pEntity : vpEnemyEntities)
	{
		if (check)
		{
			Enemy* pCurEnemy = (Enemy*)pEntity;
			if (movementManager.getHitbox().overlap(pCurEnemy->getMovementManager().getHitbox()))
			{
				bool fallenOnIt = false;
				bool doSeparate = false;
				EBoxSide playerSeparationPath = pCurEnemy->getMovementManager().getHitbox().separate(movementManager.getHitbox(), doSeparate);
				doSeparate = true;
				EBoxSide enemySeparationPath = movementManager.getHitbox().separate(pCurEnemy->getMovementManager().getHitbox(), doSeparate);

				if (enemySeparationPath == EBoxSide_TOP)
				{
					fallenOnIt = true;
				}

				EEntityEdgeType enemyEdgeType = pCurEnemy->getMovementManager().getEdgeType(enemySeparationPath);
				if (willKillCharacter(mPlayer, enemyEdgeType))
				{
					killedCharacter(mPlayer, (enemyEdgeType == EEntityEdgeType_BURNING));
				}
				if (enemyEdgeType == EEntityEdgeType_GRABBING)
				{
					EDirection curDirection = EDirection_RIGHT;
					if (movementManager.getHitbox().getCenter().getX() < pCurEnemy->getMovementManager().getHitbox().getCenter().getX())
					{
						curDirection = EDirection_LEFT;
					}

					if (pCurEnemy->mHasAttachmentPoint and pCurEnemy->mRideable and pCurEnemy->getAmAlive() and curDirection == pCurEnemy->getMovementManager().getCurFacingDirection())
					{
						pCurEnemy->setNextAnimationToPlay(EAnimationType_GRABBING);
						movementManager.setCurFacingDirection(pCurEnemy->getMovementManager().getCurDirection());
						const int x = pCurEnemy->getMovementManager().getHitbox().getTopLeft().getX() + pCurEnemy->mAttachmentPoint.getX();
						const int y = pCurEnemy->getMovementManager().getHitbox().getTopLeft().getY() + pCurEnemy->mAttachmentPoint.getY() - movementManager.getHitbox().getHeight();
						movementManager.getHitbox().setTopLeft(Vect2(x, y));
						mCollisionManager.addRidingContact(mPlayer, *pCurEnemy);
						check = false;
					}
				}

				if (fallenOnIt and check)
				{
					movementManager.setOnGroundTrue(pCurEnemy->getMovementEffect(), pCurEnemy->getCurCharacteristics(), pCurEnemy->getMovementManager().getHitboxEdges().mTop);
					movementManager.getMovementStates()[EMovementStateIndex_JUMPING]->landed();
					((JumpingState*)movementManager.getMovementStates()[EMovementStateIndex_JUMPING])->endJump();

					EEntityEdgeType playerEdgeType = movementManager.getHitboxEdges().mBottom;

					if (willKillCharacter(*pCurEnemy, playerEdgeType) and mPlayer.getAmAlive() and !mPlayer.takingDamage())
					{
						killedCharacter(*pCurEnemy, !instantDeath);
					}

					// SPECIAL CASES
					if (enemyEdgeType == EEntityEdgeType_BOUNCY)
					{
						if (!movementManager.inJump())
						{
							movementManager.collideWithBouncy();
						}
					}
					else if (pCurEnemy->mRideable and pCurEnemy->getAmAlive())
					{
						mCollisionManager.addRidingContact(mPlayer, *pCurEnemy);
					}
				}
				else if (check)
				{
					mCollisionManager.entitiesCollidedHorizontal(*pCurEnemy, mPlayer);
				}
			}
		}
	}
	vpEnemyEntities.clear();


	// COLLECTIBLES
	for (Entity* sensor : mPhysicsWorld.overlappingSensors(movementManager.getHitbox()))
	{
		if (sensor == nullptr || sensor->getClassType() != EEntityClassTypes_COLLECTIBLE)
		{
			continue;
		}
		Collectible* pCurCollectible = (Collectible*)sensor;
		if (!pCurCollectible->isAmPickedUp())
		{
			collectedCollectible(*pCurCollectible);
		}
	}

	// PROJECTILES
	for (Projectile* pCurProjectile : mvpProjectiles)
	{
		if (pCurProjectile->getCharacterType() == EEntityCharacterTypes_PJ_ENEMY_PROJECTILE)
		{
			if (mPlayer.getAmAlive() and movementManager.getHitbox().overlap(pCurProjectile->getMovementManager().getHitbox()))
			{
				const bool instantDeath = true;
				killedCharacter(mPlayer, pCurProjectile);
				killedCharacter(*pCurProjectile, &mPlayer);
			}
		}
	}
}

void WorldData::collideWithWorld(Entity& curEntity)
{
	Level* pCurLevel = mvpWorlds[mCurWorldNumber]->mvpLevels[mCurLevelNumber];
	MovementManager& movementManager = curEntity.getMovementManager();
	Hitbox& curHitbox = curEntity.getMovementManager().getHitbox();
	const bool instantDeath = true;
	const bool isHorizontalPath = movementManager.getPath() == EEntityMovementPath_HORIZONTAL or movementManager.getPath() == EEntityMovementPath_HORIZONTAL_CAN_FALL;
	if (curHitbox.getTopLeft().getX() <= 0)
	{
		int updatedX = movementManager.getMovementVect2().getX();
		curHitbox.setTopLeftX(updatedX);
		if (isHorizontalPath)
		{
			movementManager.collided(EDirection_LEFT);
			if (movementManager.getDidSwitchedDir())
			{
				curEntity.setTrapped();
			}
		}
		if (curEntity.getClassType() == EEntityClassTypes_PROJECTILE)
		{
			killedCharacter(curEntity, instantDeath);
		}
	}
	else if (curHitbox.getBottomRight().getX() >= pCurLevel->mHitbox.getBottomRight().getX())
	{
		curHitbox.setTopLeftX(pCurLevel->mHitbox.getBottomRight().getX() - curHitbox.getWidth() - movementManager.getMovementVect2().getX());
		if (isHorizontalPath)
		{
			movementManager.collided(EDirection_RIGHT);
			if (movementManager.getDidSwitchedDir())
			{
				curEntity.setTrapped();
			}
		}
		if (curEntity.getClassType() == EEntityClassTypes_PROJECTILE)
		{
			killedCharacter(curEntity, instantDeath);
		}
	}

	const bool isVerticalPath = movementManager.getPath() == EEntityMovementPath_VERTICAL;
	if (curHitbox.getTopLeft().getY() <= 0)
	{
		curHitbox.setTopLeftY(movementManager.getMovementVect2().getY());
		if (isVerticalPath)
		{
			movementManager.collided(EDirection_UP);

		}
		if (curEntity.getClassType() == EEntityClassTypes_PROJECTILE)
		{
			killedCharacter(curEntity, instantDeath);
		}
	}
	else if (curHitbox.getBottomRight().getY() >= pCurLevel->mHitbox.getBottomRight().getY())
	{
		curHitbox.setTopLeftY(pCurLevel->mHitbox.getBottomRight().getY() - curHitbox.getHeight() - movementManager.getMovementVect2().getY());
		if (isVerticalPath)
		{
			movementManager.collided(EDirection_DOWN);
		}
		else
		{
			// kill character
			curHitbox.setTopLeftY(movementManager.getMovementVect2().getY());
			if (curEntity.getClassType() == EEntityClassTypes_PROJECTILE)
			{
				killedCharacter(curEntity, instantDeath);
			}
		}
	}
	pCurLevel = nullptr;
}

void WorldData::collideWithPlatforms(Entity& curEntity)
{
	Level* pCurLevel = mvpWorlds[mCurWorldNumber]->mvpLevels[mCurLevelNumber];
	MovementManager& movementManager = curEntity.getMovementManager();
	const bool instantDeath = true;

	movementManager.setOnGroundFalse();

	std::vector <Entity*> vpPlatformEntities;
	pCurLevel->mStaticEntities.getEntitiesInHitbox(vpPlatformEntities, movementManager.getHitbox());

	for (Entity* pEntity : vpPlatformEntities)
	{
		bool check = true;
		Platform& curPlatform = *(Platform*)pEntity;
		Hitbox& curPlatformHitbox = curPlatform.getMovementManager().getHitbox();

		if (!curPlatform.mIsVisible or &curEntity == pEntity)
		{
			check = false;
		}

		if (check)
		{
			if (curEntity.getClassType() == EEntityClassTypes_PROJECTILE)
			{
				killedCharacter(curEntity, instantDeath);
				if (curPlatform.getCharacterType() == EEntityCharacterTypes_P_TARGET)
				{
					if (curEntity.getCharacterType() == EEntityCharacterTypes_PJ_PLAYER_PROJECTILE)
					{
						curPlatform.hide();
						mPlayer.updateTargets(1);
					}
				}
				return;
			}
			int doSeparate = false;
			EBoxSide platformSeparationPath = movementManager.getHitbox().separate(curPlatformHitbox, doSeparate);
			EBoxSide entitySeparationPath = curPlatformHitbox.separate(movementManager.getHitbox(), doSeparate);
			EEntityEdgeType platformEdgeType = curPlatform.getMovementManager().getEdgeType(platformSeparationPath);
			EEntityEdgeType entityEdgeType = movementManager.getEdgeType(entitySeparationPath);

			if (platformEdgeType == EEntityEdgeType_NON_EXISTENT and check)
			{
				if (! (movementManager.getPath() == EEntityMovementPath_VERTICAL or movementManager.getPath() == EEntityMovementPath_DIAGONAL))
				{
					check = false;
				}
			}
			if (check)
			{
				doSeparate = true;
				platformSeparationPath = movementManager.getHitbox().separate(curPlatformHitbox, doSeparate);
				doSeparate = false;
				entitySeparationPath = curPlatformHitbox.separate(movementManager.getHitbox(), doSeparate);
				platformEdgeType = curPlatform.getMovementManager().getEdgeType(platformSeparationPath);
				entityEdgeType = movementManager.getEdgeType(entitySeparationPath);

				spreadEdges(curPlatform, curEntity);

				if (willKillCharacter(curEntity, platformEdgeType))
				{
					killedCharacter(curEntity, !instantDeath);
					check = false;
				}

				if (platformSeparationPath == EBoxSide_TOP and check)
				{
					if (movementManager.getPath() == EEntityMovementPath_HORIZONTAL or movementManager.getPath() == EEntityMovementPath_HORIZONTAL_CAN_FALL)
					{
						movementManager.setOnGroundTrue(curPlatform.getMovementEffect(), curPlatform.getCurCharacteristics(), curPlatform.getMovementManager().getHitboxEdges().mTop);
						// cur platform fallen on
						((JumpingState*)movementManager.getMovementStates()[EMovementStateIndex_JUMPING])->endJump();
						movementManager.getMovementStates()[EMovementStateIndex_JUMPING]->landed();

						if (platformEdgeType == EEntityEdgeType_BOUNCY)
						{
							movementManager.collideWithBouncy();
						}
					}
					else
					{
						mCollisionManager.entitiesCollidedVertical(curEntity, curPlatform);
						check = false;
					}
				}
				else if (platformSeparationPath == EBoxSide_BOTTOM and check)
				{
					if (movementManager.getPath() == EEntityMovementPath_VERTICAL or movementManager.getPath() == EEntityMovementPath_DIAGONAL)
					{
						mCollisionManager.entitiesCollidedVertical(curEntity, curPlatform);
					}
				}
				else if (check)
				{
					if (movementManager.getPath() == EEntityMovementPath_HORIZONTAL or movementManager.getPath() == EEntityMovementPath_HORIZONTAL_CAN_FALL or movementManager.getPath() == EEntityMovementPath_DIAGONAL)
					{
						mCollisionManager.entitiesCollidedHorizontal(curEntity, curPlatform);
						check = false;
					}
				}
			}
		}
	}
	vpPlatformEntities.clear();
	pCurLevel = nullptr;
}

void WorldData::collideWithNonStaticPlatforms(Entity& curEntity)
{
	Level* pCurLevel = mvpWorlds[mCurWorldNumber]->mvpLevels[mCurLevelNumber];
	const bool instantDeath = true;
	bool createdRidingContact = false;

	MovementManager& movementManager = curEntity.getMovementManager();
	std::vector <Entity*> vpPlatformEntities;
	pCurLevel->mDynamicEntities.getEntitiesInHitbox(vpPlatformEntities, movementManager.getHitbox(), EEntityClassTypes_PLATFORM);

	for (Entity* pEntity : vpPlatformEntities)
	{
		Platform* pCurNonStaticPlatform = (Platform*)pEntity;
		bool check = true;
		if (&curEntity != pCurNonStaticPlatform)
		{
			if (curEntity.getClassType() == EEntityClassTypes_PROJECTILE)
			{
				if (pCurNonStaticPlatform->mVulnerableToProjectiles)
				{
					killedCharacter(*pCurNonStaticPlatform, instantDeath);
				}
				killedCharacter(curEntity, instantDeath);
				return;
			}
			else
			{
				bool doSeparate = false;
				EBoxSide separationPath = pCurNonStaticPlatform->getMovementManager().getHitbox().separate(movementManager.getHitbox(), doSeparate);
				EEntityEdgeType edgeType = pCurNonStaticPlatform->getMovementManager().getEdgeType(separationPath);

				spreadEdges(*pCurNonStaticPlatform, curEntity);
				if (willKillCharacter(curEntity, edgeType))
				{
					killedCharacter(curEntity, !instantDeath);
					check = false;
				}

				if (check)
				{
					if (separationPath == EBoxSide_BOTTOM)
					{
						movementManager.setOnGroundTrue(pCurNonStaticPlatform->getMovementEffect(), pCurNonStaticPlatform->getCurCharacteristics(), pCurNonStaticPlatform->getMovementManager().getHitboxEdges().mTop);
						movementManager.getMovementStates()[EMovementStateIndex_JUMPING]->landed();
					}
					else if (separationPath == EBoxSide_LEFT or separationPath == EBoxSide_RIGHT)
					{
						if (movementManager.getPath() == EEntityMovementPath_HORIZONTAL or movementManager.getPath() == EEntityMovementPath_HORIZONTAL_CAN_FALL)
						{
							mCollisionManager.entitiesCollidedHorizontal(curEntity, *pCurNonStaticPlatform);
							check = false;
						}
					}

					if (curEntity.getSubClassType() == EEntitySubClassTypes_CRATE)
					{
						const bool supportIsCrate = pCurNonStaticPlatform->getSubClassType() == EEntitySubClassTypes_CRATE;
						const bool verticalStack = separationPath == EBoxSide_TOP or separationPath == EBoxSide_BOTTOM;
						if (supportIsCrate and verticalStack)
						{
							// separate() would push the lower crate down through the floor.
							// A riding contact would apply the sideways group slide again in postTick.
							seatCrateOnSupport(movementManager.getHitbox(), pCurNonStaticPlatform->getMovementManager().getHitbox());
							createdRidingContact = true;
						}
						else if (separationPath == EBoxSide_BOTTOM and !supportIsCrate)
						{
							// Crate on a moving platform.
							createdRidingContact = true;
							mCollisionManager.addRidingContact(curEntity, *pCurNonStaticPlatform);
						}
						else
						{
							doSeparate = true;
							movementManager.getHitbox().separate(pCurNonStaticPlatform->getMovementManager().getHitbox(), doSeparate);
						}
					}
					else if (curEntity.getCharacterType() == EEntityCharacterTypes_P_MOVING_PLATFORM)
					{
						if (pCurNonStaticPlatform->getSubClassType() == EEntitySubClassTypes_CRATE)
						{
							if (separationPath == EBoxSide_TOP)
							{
								// crate on crate or crate on Moving platform
								createdRidingContact = true;
								mCollisionManager.addRidingContact(*pCurNonStaticPlatform, curEntity);
							}
						}
					}
					else if (curEntity.getClassType() == EEntityClassTypes_ENEMY)
					{
						if (separationPath == EBoxSide_TOP or separationPath == EBoxSide_BOTTOM)
						{
							// pass
						}
						else
						{
							mCollisionManager.entitiesCollidedHorizontal(curEntity, *pCurNonStaticPlatform);
							return;
						}
					}
					if (!createdRidingContact)
					{
						bool doSeparate = true;
						EBoxSide separationPath = pCurNonStaticPlatform->getMovementManager().getHitbox().separate(movementManager.getHitbox(), doSeparate);
					}
					if ((separationPath == EBoxSide_TOP or separationPath == EBoxSide_BOTTOM) and !createdRidingContact)
					{
						mCollisionManager.entitiesCollidedVertical(curEntity, *pCurNonStaticPlatform);
						return;
					}
				}
			}
		}
	}
	pCurLevel = nullptr;
}

void WorldData::collideWithEnemies(Entity& curEntity)
{
	Level* pCurLevel = mvpWorlds[mCurWorldNumber]->mvpLevels[mCurLevelNumber];
	const bool instantDeath = true;

	MovementManager& movementManager = curEntity.getMovementManager();

	std::vector <Entity*> pEnemiesEntities;
	pCurLevel->mDynamicEntities.getEntitiesInHitbox(pEnemiesEntities, movementManager.getHitbox(), EEntityClassTypes_ENEMY);

	for (Entity* pEntity : pEnemiesEntities)
	{
		Enemy* pCurEnemy = (Enemy*)pEntity;
		bool check = true;
		if (&curEntity != pCurEnemy)
		{
			if (curEntity.getClassType() == EEntityClassTypes_PROJECTILE)
			{
				Projectile& curProjectile = (Projectile&)curEntity;
				std::string hostName = curProjectile.getHostName();
				if (pCurEnemy->shouldTakeDamageFromProjectile(hostName))
				{
					killedCharacter(*pCurEnemy, instantDeath);
					killedCharacter(curEntity, instantDeath);
					return;
				}
			}
			else
			{
				bool doSeparate = false;

				EBoxSide separationPath = movementManager.getHitbox().separate(pCurEnemy->getMovementManager().getHitbox(), doSeparate);
				if (separationPath == EBoxSide_TOP)
				{
					movementManager.setOnGroundTrue(pCurEnemy->getMovementEffect(), pCurEnemy->getCurCharacteristics(), pCurEnemy->getMovementManager().getHitboxEdges().mTop);
					movementManager.getMovementStates()[EMovementStateIndex_JUMPING]->landed();
				}

				if (curEntity.getSubClassType() == EEntitySubClassTypes_CRATE)
				{
					if (separationPath == EBoxSide_TOP)
					{
						// CRATE ON ENEMY
						EEntityEdgeType crateEdgeType = movementManager.getHitboxEdges().mBottom;
						EEntityEdgeType enemyEdgeType = pCurEnemy->getMovementManager().getHitboxEdges().mTop;

						if (willKillCharacter(*pCurEnemy, crateEdgeType))
						{
							killedCharacter(*pCurEnemy, !instantDeath);
							check = false;
						}
						if (willKillCharacter(curEntity, enemyEdgeType))
						{
							killedCharacter(curEntity, !instantDeath);
							check = false;
						}

						if (pCurEnemy->mRideable)
						{
							mCollisionManager.addRidingContact(curEntity, *pCurEnemy);
							check = false;
						}
						else if (enemyEdgeType == EEntityEdgeType_BOUNCY)
						{
							movementManager.collideWithBouncy();
							killedCharacter(*pCurEnemy, instantDeath);
						}
					}
					else if (separationPath == EBoxSide_BOTTOM)
					{
						// ENEMY ON CRATE
						mCollisionManager.addRidingContact(*pCurEnemy, curEntity);
					}
					else
					{
						// ENEMY ON SIDE OF CRATE
						EEntityEdgeType enemyEdgeType = pCurEnemy->getMovementManager().getEdgeType(separationPath);
						if (enemyEdgeType == EEntityEdgeType_GRABBING)
						{
							if (pCurEnemy->mHasAttachmentPoint and pCurEnemy->mRideable and pCurEnemy->getAmAlive())
							{
								EDirection crateDirection = EDirection_RIGHT;
								if (movementManager.getHitbox().getCenter().getX() < pCurEnemy->getMovementManager().getHitbox().getCenter().getX())
								{
									crateDirection = EDirection_LEFT;
								}

								if (crateDirection == pCurEnemy->getMovementManager().getCurFacingDirection())
								{
									int x = pCurEnemy->getMovementManager().getHitbox().getTopLeft().getX();
									if (pCurEnemy->getMovementManager().getCurDirection() == EDirection_LEFT)
									{
										x += pCurEnemy->mAttachmentPoint.getX();
									}
									else
									{
										x -= pCurEnemy->mAttachmentPoint.getX();
									}
									int y = pCurEnemy->getMovementManager().getHitbox().getTopLeft().getY() + pCurEnemy->mAttachmentPoint.getY() - movementManager.getHitbox().getHeight();

									pCurEnemy->setNextAnimationToPlay(EAnimationType_GRABBING);
									movementManager.getHitbox().setTopLeft(Vect2(x, y));
									mCollisionManager.addRidingContact(curEntity, *pCurEnemy);
								}
							}
						}
						else
						{
							mCollisionManager.entitiesCollidedHorizontal(curEntity, *pCurEnemy);
						}
						check = false;
					}
				}
				else if (curEntity.getClassType() == EEntityClassTypes_ENEMY)
				{
					doSeparate = false;
					separationPath = movementManager.getHitbox().separate(pCurEnemy->getMovementManager().getHitbox(), doSeparate);


					if (separationPath == EBoxSide_TOP)
					{
						if (movementManager.getPath() == EEntityMovementPath_HORIZONTAL)
						{
							// pass
						}
						else
						{
							mCollisionManager.entitiesCollidedVertical(*pCurEnemy, curEntity);
							check = false;
						}
					}
					else
					{
						doSeparate = true;
						separationPath = movementManager.getHitbox().separate(pCurEnemy->getMovementManager().getHitbox(), doSeparate);
						mCollisionManager.entitiesCollidedHorizontal(curEntity, *pCurEnemy);
						check = false;
					}
				}
				else
				{
					mCollisionManager.entitiesCollidedHorizontal(curEntity, *pCurEnemy);
					check = false;
				}
			}
		}
	}
	pCurLevel = nullptr;
}

void WorldData::collectedCollectible(Collectible& collectible)
{
	collectible.setAmPickedUp(true);
	const CanGoToNextLevelResults results = canGoToNextLevel();;
	switch (collectible.getCharacterType())
	{
	case EEntityCharacterTypes_C_KEY:
		mPlayer.updateKeys(1);
		break;
	case EEntityCharacterTypes_C_SAVE_POINT:
		saveInGameStats();
		break;
	case EEntityCharacterTypes_C_LOTUS_COLLECTIBLE:
		mPlayer.addHeldCollectible(&collectible);
		break;
	case EEntityCharacterTypes_C_END_OF_LEVEL:
		if (results.mCanGoToNextLevel)
		{
			mLevelManager.mpNextLevelData = results.mpNextLevelData;
		}
		else
		{
			collectible.setAmPickedUp(false);
		}
		break;
	case EEntityCharacterTypes_C_MINI_GAME_LEVEL:
		mLevelManager.mpNextLevelData = &((MiniGameLevelCollectible&)collectible).mNextLevelData;
		break;
	default:
		SDL_assert(false);
		break;
	}

}


void WorldData::playerShootProjectile(const EEntityMovementPath path)
{
	if ((int)mvpProjectiles.size() + 1 <= mProjectileLimit)
	{
		Level* pCurLevel = mvpWorlds[mCurWorldNumber]->mvpLevels[mCurLevelNumber];
		if (		   (pCurLevel->mThrowProjectileAllowed and path == EEntityMovementPath_HORIZONTAL)
			or (pCurLevel->mThrowDownwardProjectileAllowed and path == EEntityMovementPath_VERTICAL))
		{
			const PlayerProjectilePreset preset = PlayerProjectilePreset(path);
			const EDirection curDirection = mPlayer.getMovementManager().getCurFacingDirection();
			int projectileX1 = 0;
			int projectileY1 = mPlayer.getMovementManager().getHitbox().getTopLeft().getY();
			const int spaceFromPlayer = 10;

			if (curDirection == EDirection_LEFT)
			{
				projectileX1 = mPlayer.getMovementManager().getHitbox().getTopLeft().getX() - preset.mWidth - spaceFromPlayer;
			}
			else
			{
				projectileX1 = mPlayer.getMovementManager().getHitbox().getBottomRight().getX() + spaceFromPlayer;
			}

			EDirection projectileDirection = EDirection_NONE;
			if 		(path == EEntityMovementPath_HORIZONTAL)
			{
				projectileDirection = curDirection;
			}
			else if (path == EEntityMovementPath_VERTICAL)
			{
				projectileDirection = EDirection_DOWN;
			}

			Projectile* pProjectile = new Projectile(Vect2(projectileX1, projectileY1), preset, projectileDirection, mPlayer.mName);
			pProjectile->setUpAllTextures(mScreen.mpRenderer);
			mvpProjectiles.push_back(pProjectile);
			pProjectile = nullptr;
		}
		pCurLevel = nullptr;
	}

}

void WorldData::playerSwordSlash()
{
	if (mvpWorlds[mCurWorldNumber]->mvpLevels[mCurLevelNumber]->mSlashAllowed)
	{
		mSlashManager.startSlash(mPlayer.getMovementManager());
	}
}

void WorldData::enemyShootProjectile(Enemy& curEnemy)
{
	const EnemyProjectilePreset preset = EnemyProjectilePreset();

	const int projectileX1 = curEnemy.getMovementManager().getHitbox().getCenter().getX() - (preset.mWidth / 2);
	const int projectileY1 = curEnemy.getMovementManager().getHitbox().getCenter().getY() - (preset.mHeight / 2);

	const int difX = mPlayer.getMovementManager().getHitbox().getCenter().getX() - curEnemy.getMovementManager().getHitbox().getCenter().getX();
	const int difY = mPlayer.getMovementManager().getHitbox().getCenter().getY() - curEnemy.getMovementManager().getHitbox().getCenter().getY();
	const int difH = (int)sqrt(pow(difX, 2) + pow(difY, 2));
	const int defaultProjectileMovement = preset.mMovementVect2.getX();
	const float distanceToMovementRatio = (float)difH / (float)defaultProjectileMovement;
	const int moveX = int((float)difX / distanceToMovementRatio);
	const int moveY = int((float)difY / distanceToMovementRatio);

	EDirection projectileDirectionX = EDirection_LEFT;
	if (moveX > 0)
	{
		projectileDirectionX = EDirection_RIGHT;
	}

	EDirection projectileDirectionY = EDirection_UP;
	if (moveY > 0)
	{
		projectileDirectionY = EDirection_DOWN;
	}

	Projectile* pProjectile = new Projectile(Vect2(projectileX1 + moveX, projectileY1 + moveY), Vect2(std::abs(moveX), std::abs(moveY)), preset, projectileDirectionX, projectileDirectionY, curEnemy.mName);
	pProjectile->setUpAllTextures(mScreen.mpRenderer);
	mvpProjectiles.push_back(pProjectile);
	const bool doSeparate = true;
	pProjectile->getMovementManager().getHitbox().separate(curEnemy.getMovementManager().getHitbox(), doSeparate);
	pProjectile->getMovementManager().getHitbox().updateTopLeft(Vect2(moveX, moveY));

	curEnemy.shootProjectile();
}


void WorldData::entityPostTick()
{
	Level* pCurLevel = mvpWorlds[mCurWorldNumber]->mvpLevels[mCurLevelNumber];
	mPlayer.postTick();

	// ALL Platforms
	std::vector <Platform*> vpAllPlatforms = pCurLevel->getAllActivePlatforms();
	for (Platform* pCurPlatform : vpAllPlatforms)
	{
		pCurPlatform->postTick();
	}

	// ENEMIES
	for (Enemy* pCurEnemy : pCurLevel->mvpActiveEnemies)
	{
		pCurEnemy->postTick();
	}

	// PROJECTILES
	for (Projectile* pCurProjectile : mvpProjectiles)
	{
		pCurProjectile->postTick();
	}

	if (!mPlayer.getAmAlive())
	{
		resetToCheckpoint();
	}

	pCurLevel = nullptr;
}

void WorldData::clearDeadProjectiles()
{
	for (int count = (int)mvpProjectiles.size() -1; count >= 0; count--)
	{
		if (!mvpProjectiles[count]->getAmAlive())
		{
			delete mvpProjectiles[count];
			mvpProjectiles.erase(mvpProjectiles.begin() + count);
		}
	}
}

int  WorldData::getNumPlayerProjectiles()
{
	int numPlayerProjectiles = 0;
	for (Projectile* pProjectile : mvpProjectiles)
	{
		if (pProjectile->getCharacterType() == EEntityCharacterTypes_PJ_PLAYER_PROJECTILE)
		{
			numPlayerProjectiles++;
		}
	}
	return numPlayerProjectiles;
}

void WorldData::updatePermanentCollectibles()
{
	for (int count = (int)mPlayer.mpCurHeldCollectibles.size() - 1; count >= 0; count--)
	{
		Collectible* pCurCollectible = mPlayer.mpCurHeldCollectibles[count];
		if (pCurCollectible->isPermanentlyPickedUp())
		{
			mNumLotusCollectibles += 1;
			mPlayer.mpCurHeldCollectibles.erase(mPlayer.mpCurHeldCollectibles.begin() + count);
		}
		pCurCollectible = nullptr;
	}
}

void WorldData::killedCharacter(Entity& characterKilled, const bool instantDeath)
{
	if (instantDeath)
	{
		if (&characterKilled == &mPlayer)
		{
			// player killed
			resetToCheckpoint();
		}
		characterKilled.died();
	}
	else
	{
		if (&characterKilled == &mPlayer)
		{
			// player damaged
			mPlayer.takeDamage();
		}
		characterKilled.takeDamage();
	}
}


void WorldData::saveInGameStats()
{
	mPlayer.setCheckpointStats();

	Level* pCurLevel = mvpWorlds[mCurWorldNumber]->mvpLevels[mCurLevelNumber];

	for (Platform* pPlatform : pCurLevel->mvpPlatforms)
	{
		pPlatform->setCheckpointStats();
	}
	for (Platform* pPlatform : pCurLevel->mvpAllNonStaticPlatforms)
	{
		pPlatform->setCheckpointStats();
	}
	for (Enemy* pEnemy : pCurLevel->mvpAllEnemies)
	{
		pEnemy->setCheckpointStats();
	}
	for (Collectible* pCollectible : pCurLevel->mvpAllCollectibles)
	{
		pCollectible->setCheckpointStats();
	}
	pCurLevel = nullptr;
}

void WorldData::resetStats()
{
	mPlayer.getMovementManager().setStartPosition(mvpWorlds[mCurWorldNumber]->mvpLevels[mCurLevelNumber]->mPlayerStartingPosition);
	mPlayer.resetStats();
	mvpWorlds[mCurWorldNumber]->mvpLevels[mCurLevelNumber]->resetStats();
	resetBaseStats();
	saveInGameStats();
}

void WorldData::resetToCheckpoint()
{
	mPlayer.resetToCheckpoint();
	mvpWorlds[mCurWorldNumber]->mvpLevels[mCurLevelNumber]->resetToCheckpoint();
	resetBaseStats();
}

void WorldData::resetBaseStats()
{
	if (mvpWorlds[mCurWorldNumber]->mvpLevels[mCurLevelNumber]->mDoubleJumpAllowed)
	{
		mPlayer.getMovementManager().setMaxJumps(2);
	}
	for (Projectile* pProjectile : mvpProjectiles)
	{
		pProjectile->died();
	}
}


CanGoToNextLevelResults WorldData::canGoToNextLevel()
{
	bool canGoToNextLevel = true;
	Level* pCurLevel = mvpWorlds[mCurWorldNumber]->mvpLevels[mCurLevelNumber];
	LevelData& nextLevelData = pCurLevel->mNextLevelData;
	int nextWorldNumber = nextLevelData.mWorldNumber;
	int nextLevelNumber = nextLevelData.mLevelNumber;
	if (pCurLevel->mMustKillAllEnemies and pCurLevel->mvpActiveEnemies.size() != 0)
	{
		canGoToNextLevel = false;
	}
	if (nextLevelData.mType == ELevelType_PLATFORMING)
	{
		if (nextWorldNumber >= (int) mvpWorlds.size())
		{
			canGoToNextLevel = false;
		}
		else if (nextLevelNumber >= mvpWorlds[nextWorldNumber]->mvpLevels.size())
		{
			canGoToNextLevel = false;
		}

	}
	pCurLevel = nullptr;
	
	return canGoToNextLevel ? CanGoToNextLevelResults(&nextLevelData) : CanGoToNextLevelResults();
}

void WorldData::setNextLevel()
{
	mCurWorldNumber = mLevelManager.mpNextLevelData->mWorldNumber;
	mCurLevelNumber = mLevelManager.mpNextLevelData->mLevelNumber;
	if (mLevelManager.mpNextLevelData->mRestart)
	{
		resetStats();
	}
	mLevelManager.mpNextLevelData = nullptr;
	syncPhysicsWorld();
}

void WorldData::syncPhysicsWorld()
{
	mPhysicsWorld.destroy();
	if (mCurWorldNumber < 0 || mCurWorldNumber >= (int)mvpWorlds.size())
	{
		return;
	}
	World* pWorld = mvpWorlds[mCurWorldNumber];
	if (mCurLevelNumber < 0 || mCurLevelNumber >= (int)pWorld->mvpLevels.size())
	{
		return;
	}
	mPhysicsWorld.create();
	Level* pLevel = pWorld->mvpLevels[mCurLevelNumber];
	for (Platform* pPlatform : pLevel->mvpPlatforms)
	{
		if (!pPlatform->mIsVisible)
		{
			continue;
		}
		MovementManager& movement = pPlatform->getMovementManager();
		mPhysicsWorld.addStaticBox(movement.getHitbox(), movement.getHitboxEdges(), pPlatform);
	}
	for (AreaEffectPlatform* pArea : pLevel->mvpAreaEffectPlatforms)
	{
		if (pArea == nullptr)
		{
			continue;
		}
		const bool updraft = pArea->mEffectDirection == EDirection_UP && pArea->mLaunchDurationFrames > 0;
		mPhysicsWorld.addSensorBox(pArea->mAreaEffectHitbox, pArea, updraft);
	}
	for (Collectible* pCollectible : pLevel->mvpAllCollectibles)
	{
		if (pCollectible == nullptr)
		{
			continue;
		}
		mPhysicsWorld.addSensorBox(pCollectible->getMovementManager().getHitbox(), pCollectible);
	}
	mPhysicsWorld.addLevelBounds(pLevel->mHitbox);
}


void WorldData::renderTexture(SDL_Texture* pTexture, const Hitbox& hitbox, const Vect2& imageOffset)
{
	const bool rotating = false;
	const float rotation = 0.0f;
	renderTexture(pTexture, hitbox, EImageOffset_PRINT_TOP_LEFT, imageOffset, EDirection_LEFT, rotating, rotation);
}

void WorldData::renderTexture(SDL_Texture* pTexture, const Hitbox& hitbox, const EImageOffset offsetType, const Vect2& imageOffset, const EDirection entityFacingDirection, 
	const bool rotating, float rotation)
{
	float printX = float(hitbox.getTopLeft().getX() + imageOffset.getX() - mCurLevelChunk.mHitbox.getTopLeft().getX()) * mScreen.mGameScreenToGameLevelChunkRatio;
	float printY = float(hitbox.getTopLeft().getY() + imageOffset.getY() - mCurLevelChunk.mHitbox.getTopLeft().getY()) * mScreen.mGameScreenToGameLevelChunkRatio;
	float printWidth  = float(hitbox.getWidth()  * mScreen.mGameScreenToGameLevelChunkRatio);
	float printHeight = float(hitbox.getHeight() * mScreen.mGameScreenToGameLevelChunkRatio);

	SDL_FPoint rotationPoint = {printWidth / 2, printHeight / 2};
	if (rotating)
	{
		switch (offsetType)
		{
		case EImageOffset_PRINT_TOP_LEFT:
			rotationPoint = {0.0f, 0.0f};
			if (entityFacingDirection == EDirection_LEFT)
			{
				rotationPoint = {printWidth, 0.0f};
			}
			break;
		case EImageOffset_FULL_UPWARDS:
		case EImageOffset_MIDDLE:
			break;
		case EImageOffset_LEFT_X_MIDDLE_Y:
			rotationPoint = {0.0f, printHeight / 2};
			if (entityFacingDirection == EDirection_LEFT)
			{
				printX -= printWidth;
				rotationPoint = {printWidth, printHeight / 2};
			}
			break;
		case EImageOffset_MIDDLE_X_TOP_Y:
			rotationPoint = {printWidth / 2, 0.0f};
			break;
		default:
			SDL_assert(false);
			break;
		}

		if (entityFacingDirection == EDirection_RIGHT)
		{
			rotation += 180.0f;
		}
	}
	else
	{
		rotation = 0.0f;
	}

	SDL_FRect curEntityPositionToPrintTo = { printX, printY, printWidth, printHeight };

	SDL_RendererFlip direction = SDL_FLIP_NONE;
	if (entityFacingDirection == EDirection_RIGHT)
	{
		direction = SDL_FLIP_HORIZONTAL;
	}

	SDL_RenderTextureRotated(mScreen.mpRenderer, pTexture, NULL, &curEntityPositionToPrintTo, rotation, &rotationPoint, direction);
}

void WorldData::renderEntityWithHitbox(Entity& curEntity)
{
	const Vect2 hitboxOffset = Vect2(0, 0);
	renderTexture(curEntity.mHitboxImage.getTexture(), curEntity.getMovementManager().getHitbox(), hitboxOffset);
	renderEntity(curEntity);
}

void WorldData::renderEntityWithHitbox(const ImageObject& curImageObject, SDL_Texture* pHitboxTexture, const EImageOffset offsetType, const EDirection entityFacingDirection, const Hitbox& entityHitbox, bool rotating, float rotation)
{
	const Vect2 hitboxOffset = Vect2(0, 0);
	renderTexture(pHitboxTexture, entityHitbox, offsetType, hitboxOffset, entityFacingDirection, rotating, rotation);
	renderEntity(curImageObject, offsetType, entityFacingDirection, entityHitbox, rotating, rotation);
}

void WorldData::renderEntityViaChunk(Entity& curEntity) 
{
	if (curEntity.mIsVisible)
	{
		const ImageObject& curImageObject = *curEntity.mAnimationManager.getCurImage();
		const Hitbox& hitbox = curEntity.getMovementManager().getHitbox();
		renderEntityViaChunk(curImageObject, hitbox);
	}
}

void WorldData::renderEntityViaChunk(const ImageObject& curImageObject, const Hitbox& entityHitbox) 
{
	// CAN EITHER CHUNK DOWN OR CHUNK RIGHT
	float rightChunkShift = 0.0;
	float upChunkShift    = 0.0;
	if (entityHitbox.getWidth() == entityHitbox.getHeight())
	{
		float printX = float(entityHitbox.getTopLeft().getX() - mCurLevelChunk.mHitbox.getTopLeft().getX() + curImageObject.mImageOffsetX) * mScreen.mGameScreenToGameLevelChunkRatio;
		float printY = float(entityHitbox.getTopLeft().getY() - mCurLevelChunk.mHitbox.getTopLeft().getY() + curImageObject.mImageOffsetY) * mScreen.mGameScreenToGameLevelChunkRatio;

		float printWidth   = entityHitbox.getWidth()  * mScreen.mGameScreenToGameLevelChunkRatio;
		float printHeight  = entityHitbox.getHeight() * mScreen.mGameScreenToGameLevelChunkRatio;

		float actualWidth  = (float)curImageObject.getSurface()->w;
		float actualHeight = (float)curImageObject.getSurface()->h;
		float actualToPrintRatio = actualWidth / printWidth;

		float cropWidth   = printWidth  * actualToPrintRatio;
		float cropHeight  = printHeight * actualToPrintRatio;

		SDL_FRect curCropBox = {0.0f, 0.0f, cropWidth, cropHeight};
		SDL_FRect curEntityPositionToPrintTo = { printX, printY, printWidth, printHeight };

		SDL_RenderTextureRotated(mScreen.mpRenderer, curImageObject.getTexture(), &curCropBox, &curEntityPositionToPrintTo, 0, NULL, SDL_FLIP_NONE);
	}
	else
	{
		for (int count = 0; count <= curImageObject.mNumChunks - 1; count++)
		{
			switch (curImageObject.mChunkDirection)
			{
			case EDirection_RIGHT:
				rightChunkShift = float(count * curImageObject.mIdealImageWidth);
				break;
			case EDirection_DOWN:
				upChunkShift = float(count * curImageObject.mIdealImageHeight);
				break;
			default:
				SDL_assert(false);
				break;
			}

			float printX = float(entityHitbox.getTopLeft().getX() - mCurLevelChunk.mHitbox.getTopLeft().getX() + curImageObject.mImageOffsetX + rightChunkShift ) * mScreen.mGameScreenToGameLevelChunkRatio;
			float printY = float(entityHitbox.getTopLeft().getY() - mCurLevelChunk.mHitbox.getTopLeft().getY() + curImageObject.mImageOffsetY + upChunkShift    ) * mScreen.mGameScreenToGameLevelChunkRatio;

			float printWidth  = float(curImageObject.mIdealImageWidth)  * mScreen.mGameScreenToGameLevelChunkRatio;
			float printHeight = float(curImageObject.mIdealImageHeight) * mScreen.mGameScreenToGameLevelChunkRatio;

			float actualWidth  = (float)curImageObject.getSurface()->w;
			float actualHeight = (float)curImageObject.getSurface()->h;
			float actualToPrintRatio = actualWidth / printWidth;

			float cropWidth   = actualWidth;
			float cropHeight  = actualHeight;

			if (count == curImageObject.mNumChunks - 1)
			{
				// last chunk is shortened based on where platform ends
				switch (curImageObject.mChunkDirection)
				{
				case EDirection_RIGHT:
					printWidth = (entityHitbox.getWidth() - (rightChunkShift)) * mScreen.mGameScreenToGameLevelChunkRatio;
					cropWidth = printWidth * actualToPrintRatio;
					break;
				case EDirection_DOWN:
					printHeight = (entityHitbox.getHeight() - (upChunkShift)) * mScreen.mGameScreenToGameLevelChunkRatio;
					cropHeight = printHeight * actualToPrintRatio;
					break;
				default:
					break;
				}
			}


			SDL_FRect curCropBox = {0.0, 0.0, cropWidth, cropHeight};
			SDL_FRect curEntityPositionToPrintTo = { printX, printY, printWidth, printHeight };

			SDL_RenderTextureRotated(mScreen.mpRenderer, curImageObject.getTexture(), &curCropBox, &curEntityPositionToPrintTo, 0.0, NULL, SDL_FLIP_NONE);
		}
	}
}

void WorldData::renderEntityViaSplice(Entity& curEntity) 
{
	if (curEntity.mIsVisible)
	{
		const AnimationManager& animationManager	= curEntity.mAnimationManager;
		const Hitbox&           hitbox				= curEntity.getMovementManager().getHitbox();
		renderEntityViaSplice(animationManager, hitbox);
	}
}

void WorldData::renderEntityViaSplice(const AnimationManager& animationManager, const Hitbox& entityHitbox) 
{
	// CAN EITHER SPLICE RIGHT OR DOWN
	ImageObject* pCurImageObject = animationManager.getCurImage();
	float rightChunkShift = 0.0;
	float upChunkShift    = 0.0;
	if (entityHitbox.getWidth() == entityHitbox.getHeight())
	{
		// square
		float printX = float(entityHitbox.getTopLeft().getX() - mCurLevelChunk.mHitbox.getTopLeft().getX() + pCurImageObject->mImageOffsetX) * mScreen.mGameScreenToGameLevelChunkRatio;
		float printY = float(entityHitbox.getTopLeft().getY() - mCurLevelChunk.mHitbox.getTopLeft().getY() + pCurImageObject->mImageOffsetY) * mScreen.mGameScreenToGameLevelChunkRatio;

		float printWidth   = entityHitbox.getWidth()  * mScreen.mGameScreenToGameLevelChunkRatio;
		float printHeight  = entityHitbox.getHeight() * mScreen.mGameScreenToGameLevelChunkRatio;

		float actualWidth  = (float)pCurImageObject->getSurface()->w;
		float actualHeight = (float)pCurImageObject->getSurface()->h;
		float actualToPrintRatio = actualWidth / printWidth;

		float cropWidth   = printWidth  * actualToPrintRatio;
		float cropHeight  = printHeight * actualToPrintRatio;

		SDL_FRect curCropBox = {0, 0, cropWidth, cropHeight};
		SDL_FRect curEntityPositionToPrintTo = { printX, printY, printWidth, printHeight };

		SDL_RenderTextureRotated(mScreen.mpRenderer, pCurImageObject->getTexture(), &curCropBox, &curEntityPositionToPrintTo, 0, NULL, SDL_FLIP_NONE);
	}
	else
	{
		// splice images by pasting each animation frame one after another until total shape is filled
		int curImage = 0;

		for (int count = 0; count < pCurImageObject->mNumChunks; count++)
		{
			pCurImageObject = animationManager.getCurFrames()[curImage];
			if (pCurImageObject->mChunkDirection == EDirection_RIGHT)
			{
				rightChunkShift = float(count * pCurImageObject->mIdealImageWidth);
			}
			else if (pCurImageObject->mChunkDirection == EDirection_DOWN)
			{
				upChunkShift    = float(count * pCurImageObject->mIdealImageHeight);
			}
			else
			{
				SDL_assert(false);
			}

			float printX = float(entityHitbox.getTopLeft().getX() - mCurLevelChunk.mHitbox.getTopLeft().getX() + pCurImageObject->mImageOffsetX + rightChunkShift ) * mScreen.mGameScreenToGameLevelChunkRatio;
			float printY = float(entityHitbox.getTopLeft().getY() - mCurLevelChunk.mHitbox.getTopLeft().getY() + pCurImageObject->mImageOffsetY + upChunkShift    ) * mScreen.mGameScreenToGameLevelChunkRatio;

			float printWidth  = float(pCurImageObject->mIdealImageWidth)  * mScreen.mGameScreenToGameLevelChunkRatio;
			float printHeight = float(pCurImageObject->mIdealImageHeight) * mScreen.mGameScreenToGameLevelChunkRatio;

			float actualWidth  = (float)pCurImageObject->getSurface()->w;
			float actualHeight = (float)pCurImageObject->getSurface()->h;
			float actualToPrintRatio = actualWidth / printWidth;

			SDL_FRect printBox = {0.0, 0.0, actualWidth, actualHeight};
			SDL_FRect curEntityPositionToPrintTo = { printX, printY, printWidth, printHeight };

			SDL_RenderTextureRotated(mScreen.mpRenderer, pCurImageObject->getTexture(), &printBox, &curEntityPositionToPrintTo, 0, NULL, SDL_FLIP_NONE);

			curImage += 1;
			if (curImage >= animationManager.getCurFrames().size())
			{
				curImage = 0;
			}
		}
	}
}

void WorldData::renderEntity(Entity& curEntity)
{
	if (curEntity.mIsVisible)
	{
		const ImageObject*	pCurImageObject = curEntity.mAnimationManager.getCurImage();
		const EDirection	imageDirection	= curEntity.getMovementManager().getCurFacingDirection();
		EImageOffset		imageOffsetType = EImageOffset_MIDDLE;
		if (curEntity.getMovementManager().getPath() == EEntityMovementPath_HORIZONTAL_CAN_FALL)
		{
			imageOffsetType = EImageOffset_FULL_UPWARDS;
		}
		const Hitbox& hitbox = curEntity.getMovementManager().getHitbox();
		renderEntity(*pCurImageObject, imageOffsetType, imageDirection, hitbox);
	}
}

void WorldData::renderEntity(const ImageObject& curImageObject, const EImageOffset offsetType, const EDirection entityFacingDirection, const Hitbox& entityHitbox)
{
	int imageOffsetX = -((curImageObject.mIdealImageWidth - entityHitbox.getWidth()) / 2) + curImageObject.mImageOffsetX;
	int imageOffsetY = curImageObject.mImageOffsetY;
	switch (offsetType)
	{
	case EImageOffset_MIDDLE:
		imageOffsetY -= (curImageObject.mIdealImageHeight - entityHitbox.getHeight()) / 2;
		break;
	case EImageOffset_FULL_UPWARDS:
		imageOffsetY -= (curImageObject.mIdealImageHeight - entityHitbox.getHeight());
		break;
	default:
		SDL_assert(false);
		break;
	}
	
	const bool rotating = false;
	const float rotation = 0.0;

	const Hitbox imageHitbox = Hitbox(entityHitbox.getTopLeft(), curImageObject.mIdealImageWidth, curImageObject.mIdealImageHeight);
	renderTexture(curImageObject.getTexture(), imageHitbox, offsetType, Vect2(imageOffsetX, imageOffsetY), entityFacingDirection, rotating, rotation);
}

void WorldData::renderEntity(const ImageObject& curImageObject, EImageOffset offsetType, EDirection entityFacingDirection, const Hitbox& entityHitbox, bool rotating, float rotation)
{
	const Vect2 imageOffset = Vect2(0,0);
	renderTexture(curImageObject.getTexture(), entityHitbox, offsetType, imageOffset, entityFacingDirection, rotating, rotation);
}

void WorldData::renderBackgrounds()
{
	Level* pCurLevel = mvpWorlds[mCurWorldNumber]->mvpLevels[mCurLevelNumber];
	if (pCurLevel->mArtFileName != "")
	{

		int printW = mCurLevelChunk.getHitbox().getWidth();
		int printH = mCurLevelChunk.getHitbox().getHeight();

		int xShift = pCurLevel->mArtFileHitbox.getTopLeft().getX();
		int yShift = pCurLevel->mArtFileHitbox.getTopLeft().getY();

		int levelW = pCurLevel->mArtFileHitbox.getWidth();
		int levelH = pCurLevel->mArtFileHitbox.getHeight();

		float actualWidth  = (float)pCurLevel->mArtFileImage.getSurface()->w;
		float actualHeight = (float)pCurLevel->mArtFileImage.getSurface()->h;
		float actualToPrintRatio = actualWidth / levelW;

		int curLevelChunkX1 = mCurLevelChunk.getHitbox().getTopLeft().getX();
		int curLevelChunkX2 = mCurLevelChunk.getHitbox().getBottomRight().getX();
		int curLevelChunkY1 = mCurLevelChunk.getHitbox().getTopLeft().getY();
		int curLevelChunkY2 = mCurLevelChunk.getHitbox().getBottomRight().getY();

		float cropX = (curLevelChunkX1 - xShift) * actualToPrintRatio;
		float cropY = (curLevelChunkY1 - yShift) * actualToPrintRatio;
		float cropW = printW * actualToPrintRatio;
		float cropH = printH * actualToPrintRatio;

		float dX = 0.0f;
		float dY = 0.0f;
		float dW = (float)mScreen.mGameScreenWidth;
		float dH = (float)mScreen.mGameScreenHeight;

		if (curLevelChunkX1 < xShift && curLevelChunkX2 >(levelW + xShift))
		{
			dX = (xShift - curLevelChunkX1) * mScreen.mGameScreenToGameLevelChunkRatio;
			// cur level chunk x1 is neg
			cropW -= -((xShift - curLevelChunkX1) + (curLevelChunkX2 - (levelW + xShift)))  * actualToPrintRatio;
			dW -= ((xShift - curLevelChunkX1) + (curLevelChunkX2 - (levelW + xShift))) * mScreen.mGameScreenToGameLevelChunkRatio;
		}
		else if (curLevelChunkX1 < xShift)
		{
			// cur level chunk x1 is neg
			dX     = (xShift - curLevelChunkX1) * mScreen.mGameScreenToGameLevelChunkRatio;
			cropW += (xShift - curLevelChunkX1) * actualToPrintRatio;
		}
		else if (curLevelChunkX2 > (levelW + xShift))
		{
			dW -= (curLevelChunkX2 - (levelW + xShift)) * mScreen.mGameScreenToGameLevelChunkRatio;
			cropW -= (curLevelChunkX2 - (levelW + xShift)) * actualToPrintRatio;
		}

		if (curLevelChunkY1 < yShift && curLevelChunkY2 >(levelH + yShift))
		{
			// cur level chunk y1 is neg
			dY = (yShift - curLevelChunkY1) * mScreen.mGameScreenToGameLevelChunkRatio;
			cropH -= -((yShift - curLevelChunkY1) + (curLevelChunkY2 - (levelH + yShift))) * actualToPrintRatio;
			dH -= ((yShift - curLevelChunkY1) + (curLevelChunkY2 - (levelH + yShift))) * mScreen.mGameScreenToGameLevelChunkRatio;
		}
		else if (curLevelChunkY1 < yShift)
		{
			// cur level chunk y1 is neg
			dY     = (yShift - curLevelChunkY1) * mScreen.mGameScreenToGameLevelChunkRatio;
			cropH += (yShift - curLevelChunkY1) * actualToPrintRatio;
		}
		else if (curLevelChunkY2 > (levelH + yShift))
		{
			dH    -= (curLevelChunkY2 - (levelH + yShift)) * mScreen.mGameScreenToGameLevelChunkRatio;
			cropH -= (curLevelChunkY2 - (levelH + yShift)) * actualToPrintRatio;
		}

		// where on the screen it's being printed (in screen space)
		const SDL_FRect destination = {dX, dY, dW, dH};
		// what section of the texture is being printed (in texture space)
		const SDL_FRect curCropBox = {cropX, cropY, cropW, cropH};
		SDL_RenderTextureRotated(mScreen.mpRenderer, pCurLevel->mArtFileImage.getTexture(), &curCropBox, &destination, 0, NULL, SDL_FLIP_NONE);
	}
	pCurLevel = nullptr;
}

void WorldData::renderBackgroundEffects()
{
	for (const CircleEffect* pCircleEffect : mvpWorlds[mCurWorldNumber]->mvpLevels[mCurLevelNumber]->mvpBackgroundEffects)
	{
		renderCircleGradient(pCircleEffect->mColor, pCircleEffect->mCurCenter, pCircleEffect->mRadius);
	}
}

void WorldData::renderCircleGradient(const SDL_Color& color, const Vect2& center, int radius)
{
	SDL_Renderer* pRenderer = mScreen.mpRenderer;
	float gameScreenToGameLevelChunkRatio = mScreen.mGameScreenToGameLevelChunkRatio;

	float actualCenterX = (center.getX() - mCurLevelChunk.mHitbox.getTopLeft().getX()) * gameScreenToGameLevelChunkRatio;
	float actualCenterY = (center.getY() - mCurLevelChunk.mHitbox.getTopLeft().getY()) * gameScreenToGameLevelChunkRatio;
	float actualRadius  = radius * gameScreenToGameLevelChunkRatio;


	for (int degrees = 0; degrees < 360; degrees++)
	{
		for (int curRadius = 0; curRadius < actualRadius; curRadius++)
		{
			float radians = (float)degToRad(degrees);
			float curX = actualCenterX + (cos(radians) * curRadius);
			float curY = actualCenterY + (sin(radians) * curRadius);
			float alpha = (actualRadius - curRadius) / actualRadius;
			SDL_SetRenderDrawColor(pRenderer, color.r, color.g, color.b, Uint8(alpha));
			SDL_RenderPoint(pRenderer, curX, curY);
		}
	}
}