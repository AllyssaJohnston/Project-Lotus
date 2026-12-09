#pragma once
#include "physicsWorld.h"
#include "Entities/entity.h"
#include "Hitbox.h"
#include "world.h"

bool playerShapeBlocks(const PhysicsShapeRecord& shape, void* context);

void clampPlayerToLevelWindow(Hitbox& hitbox, const Hitbox& levelHitbox, bool& fellInPit);

Vect2 carryPlayerWithMovingPlatforms(Level& level, const Hitbox& playerStart, Vect2 desiredTopLeft, EDirection vertical);

std::vector<CrateMover> visibleCrates(Level& level);

void syncVisibleCrates(PhysicsWorld& physics, Level& level, const CrateGroupSlide& slide, int groupDx);

void settleVisibleCrateStacks(Level& level);

bool isTimedUpdraft(const Entity* pSensor);

void pressWeightPlates(Level& level, const Hitbox& mover);