#pragma once
#include <vector>
#include "helpers.h"
#include "entity.h"
#include "collisionHelpers.h"


class CollisionManager
{
private:
    int mCrateContactMovementIncrement{ 0 };
    int mCrateInactiveFrames{           0 };

public:
    std::vector <Entity* >       mvpCrateContacts{};
    std::vector <RidingIsland >  mvLastFrameRidingIslands{};
    std::vector <RidingIsland >  mvRidingIslands{};
    std::vector <Collision>      mvCollisionsToSeparate{};
    std::vector <Collision>      mvThisFrameCollisions{};
    std::vector <Collision>      mvLastFrameCollisions{};

    CollisionManager() { ; }

    ~CollisionManager();

    void postTick();

    void addCollision(Entity& curEntity1, Entity& curEntity2);

    void entitiesCollidedHorizontal(Entity& pCurEntity1, Entity& pCurEntity2);

    void entitiesCollidedVertical(Entity& curEntity1, Entity& curEntity2);

    bool isInThisFrameCollisions(const Entity& curEntity) const;

    void moveRidingIslands();

    void moveLastFrameRidingIslands();

    void addCrateContact(Entity& crate);

    bool isInCrateContacts(const Entity& crate) const;

    void setCrateContactMovementIncrement(int movementIncrementInput);

    void addRidingContact(Entity& ridingObject, Entity& objectToRide);

    RidingIsland* returnRidingIslandEntityIn(const Entity& entity);

    RidingIsland* returnLastFrameRidingIsland(const Entity& entity);

    void updateLastFrameRidingIslands();
};