#include <gtest/gtest.h>
#include "physicsWorld.h"
#include "Movement/movementManager.h"
#include <box2d/box2d.h>

namespace
{
HitboxEdges solidEdges()
{
	return HitboxEdges(
		EEntityEdgeType_NEUTRAL,
		EEntityEdgeType_NEUTRAL,
		EEntityEdgeType_NEUTRAL,
		EEntityEdgeType_NEUTRAL);
}

HitboxEdges missingEdges()
{
	return HitboxEdges(
		EEntityEdgeType_NON_EXISTENT,
		EEntityEdgeType_NON_EXISTENT,
		EEntityEdgeType_NON_EXISTENT,
		EEntityEdgeType_NON_EXISTENT);
}

Entity* ownerToken()
{
	static char token;
	return reinterpret_cast<Entity*>(&token);
}

Entity* crateToken(int index)
{
	static char tokens[8];
	return reinterpret_cast<Entity*>(&tokens[index]);
}

HitboxEdges crateEdges()
{
	return HitboxEdges(
		EEntityEdgeType_NEUTRAL,
		EEntityEdgeType_NON_EXISTENT,
		EEntityEdgeType_MOVEABLE,
		EEntityEdgeType_MOVEABLE);
}

HitboxEdges magneticCrateEdges()
{
	return HitboxEdges(
		EEntityEdgeType_MAGNETIC,
		EEntityEdgeType_NON_EXISTENT,
		EEntityEdgeType_MOVEABLE,
		EEntityEdgeType_MOVEABLE);
}

CrateMover crateAt(int index, int x, int y, const HitboxEdges& edges)
{
	CrateMover mover;
	mover.mpEntity = crateToken(index);
	mover.mHitbox = Hitbox(Vect2(x, y), 32, 32);
	mover.mEdges = edges;
	return mover;
}

bool groupHas(const CrateGroupSlide& slide, Entity* entity)
{
	for (Entity* member : slide.mvpGroup)
	{
		if (member == entity)
		{
			return true;
		}
	}
	return false;
}

void addFlatFloor(PhysicsWorld& world)
{
	const HitboxEdges floorEdges(
		EEntityEdgeType_NEUTRAL,
		EEntityEdgeType_NON_EXISTENT,
		EEntityEdgeType_NEUTRAL,
		EEntityEdgeType_NEUTRAL);
	world.addStaticBox(Hitbox(Vect2(0, 100), 512, 32), floorEdges, ownerToken());
}
}

TEST(PhysicsWorld, CreateAndDestroy)
{
	PhysicsWorld world;
	EXPECT_FALSE(world.isActive());
	world.create();
	EXPECT_TRUE(world.isActive());
	world.destroy();
	EXPECT_FALSE(world.isActive());
}

TEST(PhysicsWorld, CreateReplacesExistingWorld)
{
	PhysicsWorld world;
	world.create();
	world.create();
	EXPECT_TRUE(world.isActive());
	world.destroy();
	EXPECT_FALSE(world.isActive());
}

TEST(PhysicsWorld, OverlapBeforeCreateIsEmpty)
{
	PhysicsWorld world;
	EXPECT_TRUE(world.overlap(Hitbox(Vect2(0, 0), 32, 32)).empty());
	EXPECT_FALSE(world.addStaticBox(Hitbox(Vect2(0, 0), 32, 32), solidEdges(), ownerToken()));
}

TEST(PhysicsWorld, StaticBoxOverlap)
{
	PhysicsWorld world;
	world.create();
	const Hitbox platform(Vect2(64, 128), 32, 48);
	EXPECT_TRUE(world.addStaticBox(platform, solidEdges(), ownerToken()));
	EXPECT_EQ(world.shapeCount(), 1);

	const std::vector<const PhysicsShapeRecord*> hits = world.overlap(Hitbox(Vect2(70, 140), 16, 16));
	ASSERT_EQ(hits.size(), 1u);
	EXPECT_EQ(hits[0]->mpEntity, ownerToken());
	EXPECT_FALSE(hits[0]->mIsLevelBound);
	EXPECT_EQ(hits[0]->mHitbox.getTopLeft().getX(), platform.getTopLeft().getX());
	EXPECT_EQ(hits[0]->mHitbox.getTopLeft().getY(), platform.getTopLeft().getY());
	EXPECT_EQ(hits[0]->mHitbox.getWidth(), platform.getWidth());
	EXPECT_EQ(hits[0]->mHitbox.getHeight(), platform.getHeight());

	EXPECT_TRUE(world.overlap(Hitbox(Vect2(400, 400), 32, 32)).empty());
}

TEST(PhysicsWorld, SkipsMissingAndEmptyBoxes)
{
	PhysicsWorld world;
	world.create();
	EXPECT_FALSE(world.addStaticBox(Hitbox(Vect2(0, 0), 32, 32), missingEdges(), ownerToken()));
	EXPECT_FALSE(world.addStaticBox(Hitbox(Vect2(0, 0), 0, 32), solidEdges(), ownerToken()));
	EXPECT_EQ(world.shapeCount(), 0);

	const HitboxEdges passThroughBottom(
		EEntityEdgeType_NEUTRAL,
		EEntityEdgeType_NON_EXISTENT,
		EEntityEdgeType_NEUTRAL,
		EEntityEdgeType_NEUTRAL);
	EXPECT_TRUE(world.addStaticBox(Hitbox(Vect2(0, 100), 64, 32), passThroughBottom, ownerToken()));
	EXPECT_EQ(world.shapeCount(), 1);
}

TEST(PhysicsWorld, SolidContactUsesSeparationSide)
{
	PhysicsWorld world;
	world.create();
	const HitboxEdges passThroughBottom(
		EEntityEdgeType_NEUTRAL,
		EEntityEdgeType_NON_EXISTENT,
		EEntityEdgeType_NEUTRAL,
		EEntityEdgeType_NEUTRAL);
	const Hitbox platform(Vect2(0, 100), 64, 32);
	ASSERT_TRUE(world.addStaticBox(platform, passThroughBottom, ownerToken()));

	const Hitbox fromAbove(Vect2(16, 80), 32, 32);
	const std::vector<const PhysicsShapeRecord*> aboveHits = world.overlap(fromAbove);
	ASSERT_EQ(aboveHits.size(), 1u);
	PhysicsContactId above;
	EXPECT_TRUE(trySolidContact(fromAbove, *aboveHits[0], above));
	EXPECT_EQ(above.mpOwner, ownerToken());
	EXPECT_EQ(above.mSide, EBoxSide_TOP);

	const Hitbox fromBelow(Vect2(16, 120), 32, 32);
	const std::vector<const PhysicsShapeRecord*> belowHits = world.overlap(fromBelow);
	ASSERT_EQ(belowHits.size(), 1u);
	PhysicsContactId below;
	EXPECT_FALSE(trySolidContact(fromBelow, *belowHits[0], below));
}

TEST(PhysicsWorld, LevelBoundsLeaveThePitOpen)
{
	PhysicsWorld world;
	world.create();
	world.addLevelBounds(Hitbox(0, 640, 0, 480));
	EXPECT_EQ(world.shapeCount(), 3);

	const std::vector<const PhysicsShapeRecord*> leftHits = world.overlap(Hitbox(Vect2(-16, 200), 32, 32));
	ASSERT_EQ(leftHits.size(), 1u);
	EXPECT_TRUE(leftHits[0]->mIsLevelBound);
	PhysicsContactId ignored;
	EXPECT_FALSE(trySolidContact(Hitbox(Vect2(-16, 200), 32, 32), *leftHits[0], ignored));

	EXPECT_TRUE(world.overlap(Hitbox(Vect2(200, 200), 32, 32)).empty());
	EXPECT_TRUE(world.overlap(Hitbox(Vect2(100, 500), 32, 32)).empty());
}

TEST(PhysicsWorld, CreateDropsStaticShapes)
{
	PhysicsWorld world;
	world.create();
	EXPECT_TRUE(world.addStaticBox(Hitbox(Vect2(0, 0), 32, 32), solidEdges(), ownerToken()));
	world.addLevelBounds(Hitbox(0, 640, 0, 480));
	EXPECT_GT(world.shapeCount(), 0);
	world.create();
	EXPECT_EQ(world.shapeCount(), 0);
	EXPECT_TRUE(world.overlap(Hitbox(Vect2(0, 0), 32, 32)).empty());
}

TEST(PhysicsWorld, ContactDifferenceIgnoresOrder)
{
	const PhysicsContactId first{ (const void*)1, EBoxSide_TOP };
	const PhysicsContactId second{ (const void*)2, EBoxSide_LEFT };
	EXPECT_EQ(describeStaticContactDifference({ first, second }, { second, first }), "");
	EXPECT_EQ(describeStaticContactDifference({ first, first }, { first }), "");

	const std::string difference = describeStaticContactDifference({ first }, { second });
	EXPECT_NE(difference.find("Only hitbox:"), std::string::npos);
	EXPECT_NE(difference.find("TOP"), std::string::npos);
	EXPECT_NE(difference.find("Only Box2D:"), std::string::npos);
	EXPECT_NE(difference.find("LEFT"), std::string::npos);
}

TEST(PhysicsWorld, KinematicMoveKeepsTheFullDeltaInOpenAir)
{
	PhysicsWorld world;
	world.create();
	const Hitbox start(Vect2(0, 0), 32, 32);
	const KinematicMove move = world.moveKinematic(start, Vect2(32, 0), nullptr, nullptr);
	EXPECT_EQ(move.mResolved.getTopLeft().getX(), 32);
	EXPECT_EQ(move.mResolved.getTopLeft().getY(), 0);
	EXPECT_TRUE(move.mvContacts.empty());

	ASSERT_TRUE(b2Body_IsValid(world.kinematicBody()));
	const b2Vec2 position = b2Body_GetPosition(world.kinematicBody());
	EXPECT_NEAR(position.x, 1.5f, 0.001f);
	EXPECT_NEAR(position.y, -0.5f, 0.001f);
	const b2Vec2 velocity = b2Body_GetLinearVelocity(world.kinematicBody());
	EXPECT_NEAR(velocity.x, 60.0f, 0.001f);
	EXPECT_NEAR(velocity.y, 0.0f, 0.001f);
}

TEST(PhysicsWorld, KinematicMoveLandsAndKeepsHorizontalSpeed)
{
	PhysicsWorld world;
	world.create();
	const HitboxEdges floorEdges(
		EEntityEdgeType_NEUTRAL,
		EEntityEdgeType_NON_EXISTENT,
		EEntityEdgeType_NEUTRAL,
		EEntityEdgeType_NEUTRAL);
	ASSERT_TRUE(world.addStaticBox(Hitbox(Vect2(0, 100), 128, 32), floorEdges, ownerToken()));

	const Hitbox start(Vect2(0, 68), 32, 32);
	const KinematicMove move = world.moveKinematic(start, Vect2(8, 76), nullptr, nullptr);
	EXPECT_EQ(move.mResolved.getTopLeft().getX(), 8);
	EXPECT_EQ(move.mResolved.getTopLeft().getY(), 68);
	ASSERT_EQ(move.mvContacts.size(), 1u);
	EXPECT_EQ(move.mvContacts[0].mSide, EBoxSide_TOP);
}

TEST(PhysicsWorld, KinematicMoveStopsOnAWallThenFalls)
{
	PhysicsWorld world;
	world.create();
	ASSERT_TRUE(world.addStaticBox(Hitbox(Vect2(40, 0), 32, 128), solidEdges(), ownerToken()));
	ASSERT_TRUE(world.addStaticBox(Hitbox(Vect2(0, 40), 128, 32), solidEdges(), ownerToken()));

	const KinematicMove move = world.moveKinematic(Hitbox(Vect2(0, 0), 32, 32), Vect2(20, 20), nullptr, nullptr);
	EXPECT_EQ(move.mResolved.getTopLeft().getX(), 8);
	EXPECT_EQ(move.mResolved.getTopLeft().getY(), 8);

	bool hitWall = false;
	bool hitFloor = false;
	for (const KinematicContact& contact : move.mvContacts)
	{
		hitWall = hitWall || contact.mSide == EBoxSide_LEFT;
		hitFloor = hitFloor || contact.mSide == EBoxSide_TOP;
	}
	EXPECT_TRUE(hitWall);
	EXPECT_TRUE(hitFloor);
}

TEST(PhysicsWorld, KinematicMovePassesAMissingSide)
{
	PhysicsWorld world;
	world.create();
	const HitboxEdges passThroughLeft(
		EEntityEdgeType_NEUTRAL,
		EEntityEdgeType_NEUTRAL,
		EEntityEdgeType_NON_EXISTENT,
		EEntityEdgeType_NEUTRAL);
	ASSERT_TRUE(world.addStaticBox(Hitbox(Vect2(64, 0), 32, 32), passThroughLeft, ownerToken()));

	const KinematicMove across = world.moveKinematic(Hitbox(Vect2(0, 0), 32, 32), Vect2(100, 0), nullptr, nullptr);
	EXPECT_EQ(across.mResolved.getTopLeft().getX(), 100);
	EXPECT_TRUE(across.mvContacts.empty());

	const HitboxEdges passThroughBottom(
		EEntityEdgeType_NEUTRAL,
		EEntityEdgeType_NON_EXISTENT,
		EEntityEdgeType_NEUTRAL,
		EEntityEdgeType_NEUTRAL);
	PhysicsWorld vertical;
	vertical.create();
	ASSERT_TRUE(vertical.addStaticBox(Hitbox(Vect2(0, 100), 64, 32), passThroughBottom, ownerToken()));
	const KinematicMove upward = vertical.moveKinematic(Hitbox(Vect2(16, 140), 32, 32), Vect2(16, 120), nullptr, nullptr);
	EXPECT_EQ(upward.mResolved.getTopLeft().getY(), 120);
	EXPECT_TRUE(upward.mvContacts.empty());
}

TEST(PhysicsWorld, KinematicMoveStopsAtTheLeftLevelWall)
{
	PhysicsWorld world;
	world.create();
	world.addLevelBounds(Hitbox(0, 640, 0, 480));
	const KinematicMove move = world.moveKinematic(Hitbox(Vect2(10, 100), 32, 32), Vect2(-20, 100), nullptr, nullptr);
	EXPECT_EQ(move.mResolved.getTopLeft().getX(), 0);
	EXPECT_EQ(move.mResolved.getTopLeft().getY(), 100);
	ASSERT_EQ(move.mvContacts.size(), 1u);
	EXPECT_TRUE(move.mvContacts[0].mpShape->mIsLevelBound);
	EXPECT_EQ(move.mvContacts[0].mSide, EBoxSide_RIGHT);
}

TEST(PhysicsWorld, KinematicFilterCanIgnoreFixtures)
{
	PhysicsWorld world;
	world.create();
	ASSERT_TRUE(world.addStaticBox(Hitbox(Vect2(40, 0), 32, 32), solidEdges(), ownerToken()));
	const auto ignoreAll = [](const PhysicsShapeRecord&, void*) { return false; };
	const KinematicMove move = world.moveKinematic(Hitbox(Vect2(0, 0), 32, 32), Vect2(80, 0), ignoreAll, nullptr);
	EXPECT_EQ(move.mResolved.getTopLeft().getX(), 80);
	EXPECT_TRUE(move.mvContacts.empty());
}

TEST(PhysicsWorld, StaticContactEffects)
{
	const StaticContactEffects ground = effectsForStaticContact(EBoxSide_TOP, EEntityEdgeType_NEUTRAL, EDirection_DOWN, EEntityCharacterTypes_P_SOLID);
	EXPECT_TRUE(ground.mGround);
	EXPECT_TRUE(ground.mSolid);
	EXPECT_FALSE(ground.mWallJump);
	EXPECT_FALSE(ground.mCrumble);

	const StaticContactEffects standing = effectsForStaticContact(EBoxSide_TOP, EEntityEdgeType_CRUMBLING, EDirection_NONE, EEntityCharacterTypes_P_CRUMBLING);
	EXPECT_TRUE(standing.mGround);
	EXPECT_TRUE(standing.mCrumble);

	const StaticContactEffects bounce = effectsForStaticContact(EBoxSide_TOP, EEntityEdgeType_BOUNCY, EDirection_DOWN, EEntityCharacterTypes_P_BOUNCY);
	EXPECT_TRUE(bounce.mGround);
	EXPECT_TRUE(bounce.mBouncy);
	EXPECT_FALSE(bounce.mCrumble);

	const StaticContactEffects wall = effectsForStaticContact(EBoxSide_LEFT, EEntityEdgeType_WALL_JUMPABLE, EDirection_DOWN, EEntityCharacterTypes_P_WALL_JUMPABLE);
	EXPECT_FALSE(wall.mGround);
	EXPECT_TRUE(wall.mWallJump);

	const StaticContactEffects hazard = effectsForStaticContact(EBoxSide_LEFT, EEntityEdgeType_SPIKEY, EDirection_NONE, EEntityCharacterTypes_P_SPIKE);
	EXPECT_TRUE(hazard.mKillsMover);
	EXPECT_FALSE(hazard.mGround);

	const StaticContactEffects gate = effectsForStaticContact(EBoxSide_LEFT, EEntityEdgeType_NEUTRAL, EDirection_NONE, EEntityCharacterTypes_P_GATE);
	EXPECT_TRUE(gate.mGate);
	EXPECT_FALSE(gate.mTargetGate);

	const StaticContactEffects rising = effectsForStaticContact(EBoxSide_TOP, EEntityEdgeType_NEUTRAL, EDirection_UP, EEntityCharacterTypes_P_SOLID);
	EXPECT_FALSE(rising.mGround);

	const StaticContactEffects plate = effectsForStaticContact(EBoxSide_TOP, EEntityEdgeType_WEIGHT_SENSITIVE, EDirection_DOWN, EEntityCharacterTypes_P_PRESSURE_PLATE);
	EXPECT_TRUE(plate.mSolid);
	EXPECT_TRUE(plate.mGround);
	EXPECT_TRUE(plate.mWeightPlate);

	const StaticContactEffects plateSide = effectsForStaticContact(EBoxSide_LEFT, EEntityEdgeType_NEUTRAL, EDirection_DOWN, EEntityCharacterTypes_P_PRESSURE_PLATE);
	EXPECT_TRUE(plateSide.mSolid);
	EXPECT_FALSE(plateSide.mWeightPlate);
}

TEST(PhysicsWorld, RiderStaysOnAHorizontalTrip)
{
	const Hitbox playerStart(Vect2(0, 68), 32, 32);
	const Hitbox platformStart(Vect2(0, 100), 64, 16);
	const Hitbox platformResolved(Vect2(12, 100), 64, 16);
	const Vect2 desired(5, 80);

	const Vect2 carried = carriedRiderTopLeft(playerStart, desired, EDirection_DOWN, platformStart, platformResolved, EEntityEdgeType_NEUTRAL);
	EXPECT_EQ(carried.getX(), 17);
	EXPECT_EQ(carried.getY(), 68);
	EXPECT_TRUE(riderStandsOnPlatform(playerStart, EDirection_NONE, platformStart, EEntityEdgeType_NEUTRAL));
}

TEST(PhysicsWorld, RiderStaysOnAVerticalTrip)
{
	const Hitbox playerStart(Vect2(0, 68), 32, 32);
	const Hitbox platformStart(Vect2(0, 100), 64, 16);
	const Vect2 desired(6, 80);

	const Vect2 down = carriedRiderTopLeft(
		playerStart, desired, EDirection_DOWN, platformStart, Hitbox(Vect2(0, 105), 64, 16), EEntityEdgeType_NEUTRAL);
	EXPECT_EQ(down.getX(), 6);
	EXPECT_EQ(down.getY(), 73);

	const Vect2 up = carriedRiderTopLeft(
		playerStart, desired, EDirection_DOWN, platformStart, Hitbox(Vect2(0, 95), 64, 16), EEntityEdgeType_NEUTRAL);
	EXPECT_EQ(up.getX(), 6);
	EXPECT_EQ(up.getY(), 63);
}

TEST(PhysicsWorld, RiderDoesNotGlueUnlessStanding)
{
	const Hitbox platformStart(Vect2(0, 100), 64, 16);
	const Hitbox platformResolved(Vect2(12, 100), 64, 16);
	const Vect2 desired(5, 80);

	const Hitbox gap(Vect2(0, 66), 32, 32);
	EXPECT_EQ(carriedRiderTopLeft(gap, desired, EDirection_DOWN, platformStart, platformResolved, EEntityEdgeType_NEUTRAL).getX(), desired.getX());
	EXPECT_EQ(carriedRiderTopLeft(gap, desired, EDirection_DOWN, platformStart, platformResolved, EEntityEdgeType_NEUTRAL).getY(), desired.getY());

	const Hitbox beside(Vect2(80, 68), 32, 32);
	const Vect2 besideWant(90, 90);
	EXPECT_EQ(carriedRiderTopLeft(beside, besideWant, EDirection_DOWN, platformStart, platformResolved, EEntityEdgeType_NEUTRAL).getX(), besideWant.getX());
	EXPECT_EQ(carriedRiderTopLeft(beside, besideWant, EDirection_DOWN, platformStart, platformResolved, EEntityEdgeType_NEUTRAL).getY(), besideWant.getY());

	const Hitbox standing(Vect2(0, 68), 32, 32);
	const Vect2 jump(0, 50);
	EXPECT_EQ(carriedRiderTopLeft(standing, jump, EDirection_UP, platformStart, platformResolved, EEntityEdgeType_NEUTRAL).getY(), jump.getY());

	EXPECT_EQ(carriedRiderTopLeft(standing, desired, EDirection_DOWN, platformStart, platformResolved, EEntityEdgeType_NON_EXISTENT).getY(), desired.getY());
	EXPECT_FALSE(riderStandsOnPlatform(standing, EDirection_DOWN, platformStart, EEntityEdgeType_NON_EXISTENT));
}

TEST(PhysicsWorld, JumpLeavesAMovingPlatform)
{
	const Hitbox playerStart(Vect2(0, 68), 32, 32);
	const Hitbox platformStart(Vect2(0, 100), 64, 16);
	const Hitbox platformResolved(Vect2(12, 110), 64, 16);
	const Vect2 jump(4, 40);

	EXPECT_EQ(platformCarryVertical(EDirection_DOWN, false), EDirection_DOWN);
	EXPECT_EQ(platformCarryVertical(EDirection_NONE, false), EDirection_NONE);
	EXPECT_EQ(platformCarryVertical(EDirection_DOWN, true), EDirection_UP);
	EXPECT_EQ(platformCarryVertical(EDirection_NONE, true), EDirection_UP);

	const EDirection jumping = platformCarryVertical(EDirection_DOWN, true);
	const Vect2 carried = carriedRiderTopLeft(playerStart, jump, jumping, platformStart, platformResolved, EEntityEdgeType_NEUTRAL);
	EXPECT_EQ(carried.getX(), jump.getX());
	EXPECT_EQ(carried.getY(), jump.getY());
}

TEST(PhysicsWorld, PlatformSweepStopsAndRiderUsesTheClippedDelta)
{
	PhysicsWorld world;
	world.create();
	ASSERT_TRUE(world.addStaticBox(Hitbox(Vect2(128, 0), 32, 160), solidEdges(), ownerToken()));

	const Hitbox platformStart(Vect2(80, 100), 32, 16);
	const KinematicMove platformMove = world.sweepKinematic(platformStart, Vect2(140, 100), nullptr, nullptr);
	EXPECT_EQ(platformMove.mResolved.getTopLeft().getX(), 96);
	EXPECT_EQ(platformMove.mResolved.getTopLeft().getY(), 100);
	EXPECT_FALSE(b2Body_IsValid(world.kinematicBody()));

	const b2BodyId platformBody = world.syncPlatformBody(ownerToken(), platformMove.mResolved, Vect2(16, 0));
	ASSERT_TRUE(b2Body_IsValid(platformBody));
	EXPECT_TRUE(world.overlap(Hitbox(Vect2(96, 100), 16, 16)).empty());
	const b2Vec2 platformVelocity = b2Body_GetLinearVelocity(platformBody);
	EXPECT_NEAR(platformVelocity.x, 30.0f, 0.001f);
	EXPECT_NEAR(platformVelocity.y, 0.0f, 0.001f);

	const Hitbox playerStart(Vect2(80, 68), 32, 32);
	const Vect2 playerWant(84, 76);
	const Vect2 carried = carriedRiderTopLeft(
		playerStart, playerWant, EDirection_DOWN, platformStart, platformMove.mResolved, EEntityEdgeType_NEUTRAL);
	EXPECT_EQ(carried.getX(), 100);
	EXPECT_EQ(carried.getY(), 68);

	const KinematicMove playerMove = world.moveKinematic(playerStart, carried, nullptr, nullptr);
	EXPECT_EQ(playerMove.mResolved.getTopLeft().getX(), 96);
	EXPECT_EQ(playerMove.mResolved.getTopLeft().getY(), 68);
	ASSERT_TRUE(b2Body_IsValid(world.kinematicBody()));
	EXPECT_NEAR(b2Body_GetPosition(world.kinematicBody()).y, -2.625f, 0.001f);
	EXPECT_NEAR(b2Body_GetPosition(platformBody).y, -3.375f, 0.001f);
	EXPECT_TRUE(b2Body_IsValid(world.platformBody(ownerToken())));
}

TEST(PhysicsWorld, OneCrateSlidesOnFlatGround)
{
	PhysicsWorld world;
	world.create();
	addFlatFloor(world);

	const Hitbox player(Vect2(0, 68), 32, 32);
	std::vector<CrateMover> crates;
	crates.push_back(crateAt(0, 32, 68, crateEdges()));
	crates.push_back(crateAt(1, 400, 68, crateEdges()));

	const CrateGroupSlide right = world.resolveCrateGroupSlide(crates, player, 8, nullptr, nullptr);
	EXPECT_TRUE(right.mPushing);
	EXPECT_EQ(right.mGap, 0);
	EXPECT_EQ(right.mPlayerDeltaX, 8);
	EXPECT_EQ(right.mGroupDeltaX, 8);
	ASSERT_EQ(right.mvpGroup.size(), 1u);
	EXPECT_TRUE(groupHas(right, crateToken(0)));

	const Hitbox pushed(Vect2(40, 68), 32, 32);
	const b2BodyId body = world.syncCrateBody(crateToken(0), pushed, Vect2(8, 0));
	ASSERT_TRUE(b2Body_IsValid(body));
	EXPECT_EQ(b2Body_GetType(body), b2_dynamicBody);
	EXPECT_TRUE(b2Body_GetMotionLocks(body).angularZ);
	EXPECT_NEAR(b2Body_GetLinearVelocity(body).x, 15.0f, 0.001f);
	EXPECT_TRUE(world.overlap(Hitbox(Vect2(40, 68), 16, 16)).empty());

	const Hitbox fromTheRight(Vect2(64, 68), 32, 32);
	std::vector<CrateMover> leftCrates;
	leftCrates.push_back(crateAt(0, 32, 68, crateEdges()));
	const CrateGroupSlide left = world.resolveCrateGroupSlide(leftCrates, fromTheRight, -6, nullptr, nullptr);
	EXPECT_EQ(left.mPlayerDeltaX, -6);
	EXPECT_EQ(left.mGroupDeltaX, -6);
	ASSERT_EQ(left.mvpGroup.size(), 1u);
}

TEST(PhysicsWorld, CrateLineSlidesTogetherOnFlatGround)
{
	PhysicsWorld world;
	world.create();
	addFlatFloor(world);

	std::vector<CrateMover> crates;
	crates.push_back(crateAt(0, 32, 68, crateEdges()));
	crates.push_back(crateAt(1, 64, 68, crateEdges()));
	crates.push_back(crateAt(2, 96, 68, crateEdges()));

	const CrateGroupSlide slide = world.resolveCrateGroupSlide(crates, Hitbox(Vect2(0, 68), 32, 32), 5, nullptr, nullptr);
	EXPECT_EQ(slide.mPlayerDeltaX, 5);
	EXPECT_EQ(slide.mGroupDeltaX, 5);
	ASSERT_EQ(slide.mvpGroup.size(), 3u);
	EXPECT_TRUE(groupHas(slide, crateToken(0)));
	EXPECT_TRUE(groupHas(slide, crateToken(1)));
	EXPECT_TRUE(groupHas(slide, crateToken(2)));
}

TEST(PhysicsWorld, CratePileSlidesFromTheBottom)
{
	PhysicsWorld world;
	world.create();
	addFlatFloor(world);

	std::vector<CrateMover> crates;
	crates.push_back(crateAt(0, 32, 68, magneticCrateEdges()));
	crates.push_back(crateAt(1, 64, 68, crateEdges()));
	crates.push_back(crateAt(2, 32, 36, crateEdges()));

	const CrateGroupSlide slide = world.resolveCrateGroupSlide(crates, Hitbox(Vect2(0, 68), 32, 32), 5, nullptr, nullptr);
	EXPECT_EQ(slide.mPlayerDeltaX, 5);
	EXPECT_EQ(slide.mGroupDeltaX, 5);
	ASSERT_EQ(slide.mvpGroup.size(), 3u);
	EXPECT_TRUE(groupHas(slide, crateToken(0)));
	EXPECT_TRUE(groupHas(slide, crateToken(1)));
	EXPECT_TRUE(groupHas(slide, crateToken(2)));
}

TEST(PhysicsWorld, JumpAgainstTheTopCrateLeavesTheStack)
{
	PhysicsWorld world;
	world.create();
	addFlatFloor(world);

	std::vector<CrateMover> crates;
	crates.push_back(crateAt(0, 32, 100, crateEdges()));
	crates.push_back(crateAt(1, 32, 68, crateEdges()));
	crates.push_back(crateAt(2, 32, 36, crateEdges()));

	// Overlaps the top crate by 32px and the middle crate by 12px.
	const CrateGroupSlide slide = world.resolveCrateGroupSlide(crates, Hitbox(Vect2(0, 20), 32, 60), 8, nullptr, nullptr);
	EXPECT_TRUE(slide.mPushing);
	EXPECT_EQ(slide.mGroupDeltaX, 8);
	ASSERT_EQ(slide.mvpGroup.size(), 1u);
	EXPECT_TRUE(groupHas(slide, crateToken(2)));
}

TEST(PhysicsWorld, EqualOverlapPushesTheUpperCrateOffTheStack)
{
	PhysicsWorld world;
	world.create();
	addFlatFloor(world);

	std::vector<CrateMover> crates;
	crates.push_back(crateAt(0, 32, 100, crateEdges()));
	crates.push_back(crateAt(1, 32, 68, crateEdges()));
	crates.push_back(crateAt(2, 32, 36, crateEdges()));

	// The same overlap on the top and middle crates. The middle stays and supports nothing that moves.
	const CrateGroupSlide slide = world.resolveCrateGroupSlide(crates, Hitbox(Vect2(0, 36), 32, 64), 8, nullptr, nullptr);
	EXPECT_TRUE(slide.mPushing);
	ASSERT_EQ(slide.mvpGroup.size(), 1u);
	EXPECT_TRUE(groupHas(slide, crateToken(2)));
	EXPECT_FALSE(groupHas(slide, crateToken(1)));
	EXPECT_FALSE(groupHas(slide, crateToken(0)));
}

TEST(PhysicsWorld, CrateBehindThePushStaysPut)
{
	PhysicsWorld world;
	world.create();
	addFlatFloor(world);

	std::vector<CrateMover> crates;
	crates.push_back(crateAt(0, 0, 100, crateEdges()));
	CrateMover tall = crateAt(1, 32, 36, crateEdges());
	tall.mHitbox = Hitbox(Vect2(32, 36), 32, 96);
	crates.push_back(tall);

	// Player stands on the short crate and walks into the tall one.
	const CrateGroupSlide slide = world.resolveCrateGroupSlide(crates, Hitbox(Vect2(0, 68), 32, 32), 8, nullptr, nullptr);
	EXPECT_TRUE(slide.mPushing);
	EXPECT_EQ(slide.mGroupDeltaX, 8);
	ASSERT_EQ(slide.mvpGroup.size(), 1u);
	EXPECT_TRUE(groupHas(slide, crateToken(1)));
	EXPECT_FALSE(groupHas(slide, crateToken(0)));
}

TEST(PhysicsWorld, CrateSlideCrossesAFloorSeam)
{
	PhysicsWorld world;
	world.create();
	const HitboxEdges floorEdges(
		EEntityEdgeType_NEUTRAL,
		EEntityEdgeType_NON_EXISTENT,
		EEntityEdgeType_NEUTRAL,
		EEntityEdgeType_NEUTRAL);
	ASSERT_TRUE(world.addStaticBox(Hitbox(Vect2(0, 100), 64, 32), floorEdges, ownerToken()));
	ASSERT_TRUE(world.addStaticBox(Hitbox(Vect2(64, 100), 64, 32), floorEdges, ownerToken()));

	// Sunk 5px into the floor, the way a crate rests before the push is solved.
	std::vector<CrateMover> crates;
	crates.push_back(crateAt(0, 32, 73, crateEdges()));
	const CrateGroupSlide slide = world.resolveCrateGroupSlide(crates, Hitbox(Vect2(0, 68), 32, 32), 8, nullptr, nullptr);
	EXPECT_EQ(slide.mPlayerDeltaX, 8);
	EXPECT_EQ(slide.mGroupDeltaX, 8);

	const Hitbox crossed(Vect2(40, 73), 32, 32);
	EXPECT_EQ(world.crateCornerRise(crossed, nullptr, nullptr), 5);

	PhysicsWorld stepped;
	stepped.create();
	ASSERT_TRUE(stepped.addStaticBox(Hitbox(Vect2(0, 100), 64, 32), floorEdges, ownerToken()));
	ASSERT_TRUE(stepped.addStaticBox(Hitbox(Vect2(64, 97), 64, 36), floorEdges, ownerToken()));
	const Hitbox ontoStep(Vect2(40, 73), 32, 32);
	EXPECT_EQ(stepped.crateCornerRise(ontoStep, nullptr, nullptr), 8);
}

TEST(PhysicsWorld, CrateSlideStillStopsOnAWallWhenSunk)
{
	PhysicsWorld world;
	world.create();
	addFlatFloor(world);
	ASSERT_TRUE(world.addStaticBox(Hitbox(Vect2(64, 0), 32, 160), solidEdges(), ownerToken()));

	std::vector<CrateMover> crates;
	crates.push_back(crateAt(0, 32, 73, crateEdges()));
	const CrateGroupSlide slide = world.resolveCrateGroupSlide(crates, Hitbox(Vect2(0, 68), 32, 32), 8, nullptr, nullptr);
	EXPECT_EQ(slide.mPlayerDeltaX, 0);
	EXPECT_EQ(slide.mGroupDeltaX, 0);
}

TEST(PhysicsWorld, CrateLineIntoAWallStaysPut)
{
	PhysicsWorld world;
	world.create();
	addFlatFloor(world);
	ASSERT_TRUE(world.addStaticBox(Hitbox(Vect2(128, 68), 32, 32), solidEdges(), ownerToken()));

	std::vector<CrateMover> crates;
	crates.push_back(crateAt(0, 32, 68, crateEdges()));
	crates.push_back(crateAt(1, 64, 68, crateEdges()));
	crates.push_back(crateAt(2, 96, 68, crateEdges()));

	const CrateGroupSlide slide = world.resolveCrateGroupSlide(crates, Hitbox(Vect2(0, 68), 32, 32), 8, nullptr, nullptr);
	EXPECT_TRUE(slide.mPushing);
	EXPECT_EQ(slide.mPlayerDeltaX, 0);
	EXPECT_EQ(slide.mGroupDeltaX, 0);
	ASSERT_EQ(slide.mvpGroup.size(), 3u);
}

TEST(PhysicsWorld, CratePileIntoAWallStaysPut)
{
	PhysicsWorld world;
	world.create();
	addFlatFloor(world);
	// Blocks the top crate only. The bottom row is clear, and the pile still stops.
	ASSERT_TRUE(world.addStaticBox(Hitbox(Vect2(64, 36), 32, 32), solidEdges(), ownerToken()));

	std::vector<CrateMover> crates;
	crates.push_back(crateAt(0, 32, 68, crateEdges()));
	crates.push_back(crateAt(1, 64, 68, crateEdges()));
	crates.push_back(crateAt(2, 32, 36, crateEdges()));

	const CrateGroupSlide slide = world.resolveCrateGroupSlide(crates, Hitbox(Vect2(0, 68), 32, 32), 8, nullptr, nullptr);
	EXPECT_TRUE(slide.mPushing);
	EXPECT_EQ(slide.mPlayerDeltaX, 0);
	EXPECT_EQ(slide.mGroupDeltaX, 0);
	ASSERT_EQ(slide.mvpGroup.size(), 3u);
	EXPECT_TRUE(groupHas(slide, crateToken(2)));
}

bool moveHasSide(const KinematicMove& move, EBoxSide side)
{
	for (const KinematicContact& contact : move.mvContacts)
	{
		if (contact.mSide == side)
		{
			return true;
		}
	}
	return false;
}

TEST(PhysicsWorld, EnemyPatrolStopsOnAWall)
{
	PhysicsWorld world;
	world.create();
	const HitboxEdges floorEdges(
		EEntityEdgeType_NEUTRAL,
		EEntityEdgeType_NON_EXISTENT,
		EEntityEdgeType_NEUTRAL,
		EEntityEdgeType_NEUTRAL);
	ASSERT_TRUE(world.addStaticBox(Hitbox(Vect2(0, 100), 256, 32), floorEdges, ownerToken()));
	ASSERT_TRUE(world.addStaticBox(Hitbox(Vect2(48, 0), 32, 160), solidEdges(), ownerToken()));

	const KinematicMove move = world.sweepKinematic(Hitbox(Vect2(0, 68), 32, 32), Vect2(80, 76), nullptr, nullptr);
	EXPECT_EQ(move.mResolved.getTopLeft().getX(), 16);
	EXPECT_EQ(move.mResolved.getTopLeft().getY(), 68);
	EXPECT_TRUE(moveHasSide(move, EBoxSide_LEFT));
	EXPECT_TRUE(moveHasSide(move, EBoxSide_TOP));
}

TEST(PhysicsWorld, FootCastFindsGroundInFrontOfTheFeet)
{
	PhysicsWorld world;
	world.create();
	ASSERT_TRUE(world.addStaticBox(Hitbox(Vect2(0, 100), 128, 32), solidEdges(), ownerToken()));

	const Hitbox body(Vect2(16, 68), 32, 32);
	EXPECT_TRUE(world.footHasGround(body, EDirection_RIGHT, 4, 5, nullptr, nullptr));
}

TEST(PhysicsWorld, FootCastMissesTheLedge)
{
	PhysicsWorld world;
	world.create();
	ASSERT_TRUE(world.addStaticBox(Hitbox(Vect2(0, 100), 128, 32), solidEdges(), ownerToken()));

	const Hitbox body(Vect2(96, 68), 32, 32);
	EXPECT_FALSE(world.footHasGround(body, EDirection_RIGHT, 4, 5, nullptr, nullptr));
}

TEST(PhysicsWorld, FootCastIgnoresAMissingTop)
{
	PhysicsWorld world;
	world.create();
	const HitboxEdges openTop(
		EEntityEdgeType_NON_EXISTENT,
		EEntityEdgeType_NEUTRAL,
		EEntityEdgeType_NEUTRAL,
		EEntityEdgeType_NEUTRAL);
	ASSERT_TRUE(world.addStaticBox(Hitbox(Vect2(0, 100), 128, 32), openTop, ownerToken()));

	const Hitbox body(Vect2(16, 68), 32, 32);
	EXPECT_FALSE(world.footHasGround(body, EDirection_RIGHT, 4, 5, nullptr, nullptr));
}

TEST(PhysicsWorld, FootCastIgnoresAWallBesideTheFeet)
{
	PhysicsWorld world;
	world.create();
	const HitboxEdges floorEdges(
		EEntityEdgeType_NEUTRAL,
		EEntityEdgeType_NON_EXISTENT,
		EEntityEdgeType_NEUTRAL,
		EEntityEdgeType_NEUTRAL);
	ASSERT_TRUE(world.addStaticBox(Hitbox(Vect2(0, 100), 48, 32), floorEdges, ownerToken()));
	ASSERT_TRUE(world.addStaticBox(Hitbox(Vect2(48, 0), 32, 160), solidEdges(), ownerToken()));

	const Hitbox body(Vect2(16, 68), 32, 32);
	EXPECT_FALSE(world.footHasGround(body, EDirection_RIGHT, 4, 5, nullptr, nullptr));
}

TEST(PhysicsWorld, FeetOnGroundWhileStanding)
{
	PhysicsWorld world;
	world.create();
	const HitboxEdges floorEdges(
		EEntityEdgeType_NEUTRAL,
		EEntityEdgeType_NON_EXISTENT,
		EEntityEdgeType_NEUTRAL,
		EEntityEdgeType_NEUTRAL);
	ASSERT_TRUE(world.addStaticBox(Hitbox(Vect2(300, 1625), 1000, 25), floorEdges, ownerToken()));

	const Hitbox standing(Vect2(500, 1591), 60, 35);
	EXPECT_TRUE(world.feetOnGround(standing, 5, nullptr, nullptr));
	EXPECT_TRUE(world.footHasGround(standing, EDirection_LEFT, 5, 5, nullptr, nullptr));

	const KinematicMove step = world.sweepKinematic(standing, Vect2(495, 1596), nullptr, nullptr);
	EXPECT_EQ(step.mResolved.getTopLeft().getX(), 495);
	EXPECT_EQ(step.mResolved.getTopLeft().getY(), 1591);
	EXPECT_TRUE(world.feetOnGround(step.mResolved, 5, nullptr, nullptr));
	EXPECT_TRUE(world.footHasGround(step.mResolved, EDirection_LEFT, 5, 5, nullptr, nullptr));
}

TEST(PhysicsWorld, FeetOnGroundMissesOpenAir)
{
	PhysicsWorld world;
	world.create();
	ASSERT_TRUE(world.addStaticBox(Hitbox(Vect2(300, 1625), 1000, 25), solidEdges(), ownerToken()));

	const Hitbox airborne(Vect2(500, 1575), 60, 35);
	EXPECT_FALSE(world.feetOnGround(airborne, 5, nullptr, nullptr));
}

TEST(PhysicsWorld, FeetOnGroundIgnoresAWallBesideTheFeet)
{
	PhysicsWorld world;
	world.create();
	ASSERT_TRUE(world.addStaticBox(Hitbox(Vect2(48, 0), 32, 160), solidEdges(), ownerToken()));

	const Hitbox body(Vect2(16, 68), 32, 32);
	EXPECT_FALSE(world.feetOnGround(body, 5, nullptr, nullptr));
}

TEST(PhysicsWorld, ProjectileSweepStopsOnASolid)
{
	PhysicsWorld world;
	world.create();
	ASSERT_TRUE(world.addStaticBox(Hitbox(Vect2(64, 0), 32, 160), solidEdges(), ownerToken()));

	const KinematicMove move = world.sweepKinematic(Hitbox(Vect2(0, 40), 16, 16), Vect2(100, 40), nullptr, nullptr);
	EXPECT_EQ(move.mResolved.getTopLeft().getX(), 48);
	EXPECT_EQ(move.mResolved.getTopLeft().getY(), 40);
	EXPECT_FALSE(move.mvContacts.empty());
}

TEST(PhysicsWorld, OverlapHitsTheSlashAndNotTheMiss)
{
	const Hitbox slash(Vect2(0, 0), 32, 32);
	std::vector<OverlapBody> bodies;
	OverlapBody near{ crateToken(0), Hitbox(Vect2(16, 0), 16, 16) };
	bodies.push_back(near);
	OverlapBody far{ crateToken(1), Hitbox(Vect2(100, 100), 16, 16) };
	bodies.push_back(far);
	OverlapBody empty{ nullptr, Hitbox(Vect2(0, 0), 16, 16) };
	bodies.push_back(empty);

	const std::vector<Entity*> hits = overlapHitboxes(slash, bodies);
	ASSERT_EQ(hits.size(), 1u);
	EXPECT_EQ(hits[0], crateToken(0));
}

TEST(PhysicsWorld, SensorOverlapDoesNotBlock)
{
	PhysicsWorld world;
	world.create();
	ASSERT_TRUE(world.addSensorBox(Hitbox(Vect2(40, 40), 32, 32), ownerToken()));
	ASSERT_FALSE(world.addSensorBox(Hitbox(Vect2(0, 0), 0, 16), ownerToken()));

	const KinematicMove move = world.sweepKinematic(Hitbox(Vect2(0, 40), 16, 16), Vect2(100, 40), nullptr, nullptr);
	EXPECT_EQ(move.mResolved.getTopLeft().getX(), 100);
	EXPECT_EQ(move.mResolved.getTopLeft().getY(), 40);
	EXPECT_TRUE(move.mvContacts.empty());

	const std::vector<Entity*> sensors = world.overlappingSensors(Hitbox(Vect2(48, 40), 16, 16));
	ASSERT_EQ(sensors.size(), 1u);
	EXPECT_EQ(sensors[0], ownerToken());
	EXPECT_TRUE(world.overlappingSensors(Hitbox(Vect2(0, 0), 16, 16)).empty());

	PhysicsContactId contact;
	const std::vector<const PhysicsShapeRecord*> shapes = world.overlap(Hitbox(Vect2(48, 40), 16, 16));
	ASSERT_EQ(shapes.size(), 1u);
	EXPECT_FALSE(trySolidContact(Hitbox(Vect2(48, 40), 16, 16), *shapes[0], contact));
}

TEST(PhysicsWorld, WeightSensitiveRest)
{
	const Hitbox plate(Vect2(0, 100), 64, 32);
	// Sunk 5px into the plate. The vertical overlap is the smaller one, so the side is the top.
	const Hitbox sunk(Vect2(16, 73), 32, 32);
	EXPECT_TRUE(restsOnWeightSensitive(sunk, plate, EEntityEdgeType_WEIGHT_SENSITIVE));
	EXPECT_FALSE(restsOnWeightSensitive(sunk, plate, EEntityEdgeType_NEUTRAL));

	// Beside the plate. The horizontal overlap is the smaller one.
	const Hitbox beside(Vect2(60, 80), 32, 32);
	EXPECT_FALSE(restsOnWeightSensitive(beside, plate, EEntityEdgeType_WEIGHT_SENSITIVE));

	const Hitbox below(Vect2(16, 120), 32, 32);
	EXPECT_FALSE(restsOnWeightSensitive(below, plate, EEntityEdgeType_WEIGHT_SENSITIVE));

	// Flush feet still count. The old trigger fires on a touch.
	const Hitbox flush(Vect2(16, 68), 32, 32);
	EXPECT_TRUE(restsOnWeightSensitive(flush, plate, EEntityEdgeType_WEIGHT_SENSITIVE));
}

TEST(PhysicsWorld, PressurePlateStaysSolid)
{
	PhysicsWorld world;
	world.create();
	const HitboxEdges plateEdges(
		EEntityEdgeType_WEIGHT_SENSITIVE,
		EEntityEdgeType_NEUTRAL,
		EEntityEdgeType_NEUTRAL,
		EEntityEdgeType_NEUTRAL);
	const Hitbox plate(Vect2(64, 40), 32, 32);
	ASSERT_TRUE(world.addStaticBox(plate, plateEdges, ownerToken()));

	const KinematicMove move = world.sweepKinematic(Hitbox(Vect2(0, 40), 16, 16), Vect2(100, 40), nullptr, nullptr);
	EXPECT_EQ(move.mResolved.getTopLeft().getX(), 48);
	EXPECT_EQ(move.mResolved.getTopLeft().getY(), 40);
	EXPECT_FALSE(move.mvContacts.empty());

	const Hitbox sunkCrate(Vect2(64, 13), 32, 32);
	EXPECT_TRUE(restsOnWeightSensitive(sunkCrate, plate, EEntityEdgeType_WEIGHT_SENSITIVE));
}

MovementManager patrol(EEntityMovementPath path, EEntityMovements code, EDirection directionX, EDirection directionY)
{
	EntityPreset preset;
	preset.mvMovementCodes = { code };
	preset.mMovementPath = path;
	preset.mCharacterMode = ECharacterModes_MOVING;
	preset.mMovementVect2 = Vect2(4, 4);
	preset.mWidth = 30;
	preset.mHeight = 30;
	MovementManager movement;
	movement.setupMovementManager(Vect2(0, 0), Vect2(4, 4), preset, directionX, directionY);
	movement.preTick();
	return movement;
}

TEST(PhysicsWorld, VerticalFlyerFloorTurnsOnce)
{
	MovementManager flyer = patrol(EEntityMovementPath_VERTICAL, EEntityMovements_FLY, EDirection_LEFT, EDirection_DOWN);
	flyer.collided(EDirection_DOWN);
	EXPECT_EQ(flyer.getCurDirectionY(), EDirection_UP); // switched dir

	flyer.preTick();
	flyer.collided(EDirection_DOWN);
	EXPECT_EQ(flyer.getCurDirectionY(), EDirection_UP); // didn't switch dir
}

TEST(PhysicsWorld, VerticalFlyerSideBumpTurnsOnce)
{
	MovementManager flyer = patrol(EEntityMovementPath_VERTICAL, EEntityMovements_FLY, EDirection_LEFT, EDirection_DOWN);
	flyer.collided(EDirection_LEFT);
	EXPECT_EQ(flyer.getCurDirection(), EDirection_RIGHT); // switch dir
	EXPECT_EQ(flyer.getCurDirectionY(), EDirection_UP); // switch dir

	flyer.preTick();
	flyer.collided(EDirection_LEFT);
	EXPECT_EQ(flyer.getCurDirection(), EDirection_RIGHT); // didn't switch dir
	EXPECT_EQ(flyer.getCurDirectionY(), EDirection_UP); // didn't switch dir
}

TEST(PhysicsWorld, HorizontalFlyerWallTurnsOnce)
{
	MovementManager flyer = patrol(EEntityMovementPath_HORIZONTAL, EEntityMovements_FLY, EDirection_LEFT, EDirection_DOWN);
	flyer.collided(EDirection_LEFT);
	EXPECT_EQ(flyer.getCurDirection(), EDirection_RIGHT); // switch dir

	// The wanted step can still point at the wall after the turn. That must not flip them back.
	flyer.preTick();
	flyer.collided(EDirection_LEFT);
	EXPECT_EQ(flyer.getCurDirection(), EDirection_RIGHT); // didn't switch dir
}

TEST(PhysicsWorld, WalkerWallTurnsOnce)
{
	MovementManager walker = patrol(EEntityMovementPath_HORIZONTAL_CAN_FALL, EEntityMovements_WALK, EDirection_LEFT, EDirection_DOWN);
	walker.collided(EDirection_LEFT);
	EXPECT_EQ(walker.getCurDirection(), EDirection_RIGHT); // switch dir

	walker.preTick();
	walker.collided(EDirection_LEFT);
	EXPECT_EQ(walker.getCurDirection(), EDirection_RIGHT); // didn't switch dir
}

TEST(PhysicsWorld, DiagonalFlyerFloorFacesUp)
{
	MovementManager flyer = patrol(EEntityMovementPath_DIAGONAL, EEntityMovements_FLY, EDirection_LEFT, EDirection_DOWN);
	flyer.collided(EDirection_DOWN);
	EXPECT_EQ(flyer.getCurDirectionY(), EDirection_UP); // didn't switch dir

	flyer.preTick();
	flyer.collided(EDirection_DOWN);
	EXPECT_EQ(flyer.getCurDirectionY(), EDirection_UP);
	EXPECT_EQ(flyer.getCurDirection(), EDirection_LEFT);
}

TEST(PhysicsWorld, FallingCrateDoesNotPushTheSupportThroughTheFloor)
{
	Hitbox support(Vect2(0, 100), 32, 32);
	Hitbox falling(Vect2(0, 74), 32, 32);
	const int supportY = support.getTopLeft().getY();

	// The support is resolved while the falling crate still overlaps it from above.
	seatCrateOnSupport(support, falling);

	EXPECT_EQ(support.getTopLeft().getY(), supportY);
	EXPECT_EQ(falling.getBottomRight().getY(), support.getTopLeft().getY());
	EXPECT_EQ(falling.getTopLeft().getY(), 68);

	Hitbox supportFirst(Vect2(0, 100), 32, 32);
	Hitbox fallingFirst(Vect2(0, 74), 32, 32);
	seatCrateOnSupport(fallingFirst, supportFirst);
	EXPECT_EQ(supportFirst.getTopLeft().getY(), 100);
	EXPECT_EQ(fallingFirst.getBottomRight().getY(), supportFirst.getTopLeft().getY());
}

TEST(PhysicsWorld, CratePileSettlesFromTheBottom)
{
	Hitbox bottom(Vect2(0, 200), 32, 32);
	Hitbox middle(Vect2(0, 173), 32, 32);
	Hitbox top(Vect2(0, 146), 32, 32);
	Hitbox beside(Vect2(30, 200), 32, 32);
	std::vector<Hitbox*> crates = { &top, &middle, &bottom, &beside };

	settleCrateStacks(crates);

	EXPECT_EQ(bottom.getTopLeft().getY(), 200);
	EXPECT_EQ(middle.getTopLeft().getY(), 168);
	EXPECT_EQ(middle.getBottomRight().getY(), bottom.getTopLeft().getY());
	EXPECT_EQ(top.getTopLeft().getY(), 136);
	EXPECT_EQ(top.getBottomRight().getY(), middle.getTopLeft().getY());
	EXPECT_EQ(beside.getTopLeft().getX(), 30);
	EXPECT_EQ(beside.getTopLeft().getY(), 200);
}

TEST(PhysicsWorld, AirVentRiseSumsToTheHeight)
{
	AirVentData ventData = AirVentData();
	ventData.startAirVentLaunch(100, 30);
	int total = 0;
	for (int frame = 0; frame < 30; ++frame)
	{
		const int step = ventData.airVentRiseStep();
		EXPECT_GE(step, 0);
		total += step;
		ventData.tickAirVentLaunch();
	}
	EXPECT_EQ(total, 100);
	const int extraStep = ventData.airVentRiseStep();
	EXPECT_EQ(extraStep, 0);

	ventData.startAirVentLaunch(100, 30);
	const int step = ventData.airVentRiseStep();
	EXPECT_EQ(step, 3);

	ventData.startAirVentLaunch(5, 2);
	const int step1 = ventData.airVentRiseStep();
	ventData.tickAirVentLaunch();
	const int step2 = ventData.airVentRiseStep();
	EXPECT_EQ(step1 + step2, 5);

	ventData.startAirVentLaunch(0, 4);
	const int noStep = ventData.airVentRiseStep();
	EXPECT_EQ(noStep, 0);
}

TEST(PhysicsWorld, UpdraftStopsThePlayerAndASideGustDoesNot)
{
	PhysicsWorld world;
	world.create();
	ASSERT_TRUE(world.addSensorBox(Hitbox(Vect2(40, 40), 32, 32), ownerToken(), true));
	ASSERT_TRUE(world.addSensorBox(Hitbox(Vect2(200, 40), 32, 32), ownerToken(), false));

	const KinematicMove open = world.sweepKinematic(Hitbox(Vect2(0, 48), 16, 16), Vect2(100, 48), nullptr, nullptr, false);
	EXPECT_EQ(open.mResolved.getTopLeft().getX(), 100);
	EXPECT_TRUE(open.mvContacts.empty());

	const KinematicMove blocked = world.sweepKinematic(Hitbox(Vect2(0, 48), 16, 16), Vect2(100, 48), nullptr, nullptr, true);
	EXPECT_EQ(blocked.mResolved.getTopLeft().getX(), 24);
	EXPECT_EQ(blocked.mResolved.getTopLeft().getY(), 48);
	EXPECT_TRUE(blocked.mvContacts.empty());
	const std::vector<Entity*> sideTouch = world.overlappingSensors(blocked.mResolved);
	ASSERT_EQ(sideTouch.size(), 1u);
	EXPECT_EQ(sideTouch[0], ownerToken());

	const KinematicMove landed = world.sweepKinematic(Hitbox(Vect2(48, 0), 16, 16), Vect2(48, 100), nullptr, nullptr, true);
	EXPECT_EQ(landed.mResolved.getTopLeft().getY(), 24);
	EXPECT_EQ(landed.mResolved.getTopLeft().getX(), 48);
	EXPECT_TRUE(landed.mvContacts.empty());

	const KinematicMove gust = world.sweepKinematic(Hitbox(Vect2(160, 48), 16, 16), Vect2(260, 48), nullptr, nullptr, true);
	EXPECT_EQ(gust.mResolved.getTopLeft().getX(), 260);
	EXPECT_EQ(gust.mResolved.getTopLeft().getY(), 48);
}

TEST(PhysicsWorld, AirVentWaitsUntilThePlayerFalls)
{
	MovementManager movement;
	EXPECT_TRUE(movement.wantsFloat());
	movement.queueFloat(100, 30);
	movement.postTick(false);
	EXPECT_FALSE(movement.wantsFloat());

	int risen = 0;
	for (int frame = 0; frame < 30; ++frame)
	{
		risen += movement.getRise();
		movement.tick();
	}
	EXPECT_EQ(risen, 100);
	EXPECT_EQ(movement.getRise(), 0);
	EXPECT_FALSE(movement.wantsFloat());
	EXPECT_TRUE(movement.finishFloat());
	EXPECT_FALSE(movement.finishFloat());
	EXPECT_TRUE(movement.floatWaitingToFall());
	EXPECT_FALSE(movement.wantsFloat());

	const bool stillTouching = true;
	movement.clearFloatWait(stillTouching);
	EXPECT_TRUE(movement.floatWaitingToFall());
	EXPECT_FALSE(movement.wantsFloat());

	movement.setOnGroundTrue(0, {}, EEntityEdgeType_NEUTRAL);
	movement.clearFloatWait(!stillTouching);
	EXPECT_TRUE(movement.floatWaitingToFall());
	EXPECT_FALSE(movement.wantsFloat());

	movement.clearFloatWait(stillTouching);
	EXPECT_FALSE(movement.floatWaitingToFall());
	EXPECT_TRUE(movement.wantsFloat());

	movement.queueFloat(0, 30);
	movement.postTick(false);
	EXPECT_TRUE(movement.wantsFloat());
	movement.queueFloat(40, 10);
	movement.postTick(false);
	EXPECT_FALSE(movement.wantsFloat());
}

TEST(PhysicsWorld, JumpStartsFromStandingAndWalking)
{
	MovementManager standing = patrol(EEntityMovementPath_HORIZONTAL_CAN_FALL, EEntityMovements_WALK, EDirection_LEFT, EDirection_DOWN);
	standing.queueJump(1.0f);
	standing.postTick(false);
	EXPECT_TRUE(standing.inJump());
	EXPECT_EQ(standing.getCurMovementState(), EMovementStateIndex_JUMPING);

	MovementManager walking = patrol(EEntityMovementPath_HORIZONTAL_CAN_FALL, EEntityMovements_WALK, EDirection_RIGHT, EDirection_NONE);
	walking.left();
	walking.left();
	walking.postTick(false);
	EXPECT_EQ(walking.getCurMovementState(), EMovementStateIndex_WALKING);
	walking.queueJump(1.0f);
	walking.postTick(false);
	EXPECT_TRUE(walking.inJump());
	EXPECT_EQ(walking.getCurMovementState(), EMovementStateIndex_JUMPING);
}