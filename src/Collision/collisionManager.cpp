#include "collisionManager.h"

void CollisionManager::postTick()
{
    moveRidingIslands();
    updateLastFrameRidingIslands();
    mvRidingIslands.clear();
    mvLastFrameCollisions.clear();
    for (Collision& collision : mvThisFrameCollisions) {
        mvLastFrameCollisions.push_back(collision);
    }
    mvThisFrameCollisions.clear();
}

bool CollisionManager::isInThisFrameCollisions(const Entity& curEntity) const
{
    for (const Collision& curCollision : mvThisFrameCollisions)
    {
        if (&curCollision.mEntity1 == &curEntity or &curCollision.mEntity2 == &curEntity)
        {
            return true;
        }
    }
    return false;
}

void CollisionManager::entitiesCollidedHorizontal(Entity& curEntity1, Entity& curEntity2)
{
    Entity* pMovingEntity = nullptr;
    if      (curEntity1.getClassType() == EEntityClassTypes_ENEMY or curEntity1.getCharacterType() == EEntityCharacterTypes_P_MOVING_PLATFORM)
    {
        pMovingEntity = &curEntity1;
    }
    else if (curEntity2.getClassType() == EEntityClassTypes_ENEMY or curEntity2.getCharacterType() == EEntityCharacterTypes_P_MOVING_PLATFORM)
    {
        pMovingEntity = &curEntity2;
    }
    else
    {
        return;
    }

    if (!isInThisFrameCollisions(*pMovingEntity))
    {
        mvThisFrameCollisions.push_back(Collision(curEntity1, curEntity2));
    }
    
    pMovingEntity = nullptr;


    EDirection entity1DirectionToSetTo;
    EDirection entity2DirectionToSetTo;
    EDirection entity1DirectionOfCollision;
    EDirection entity2DirectionOfCollision;
    if (curEntity1.mMovementManager.getHitbox().getTopLeft().getX() < curEntity2.mMovementManager.getHitbox().getTopLeft().getX())
    {
        // 1 is to the left of 2
        entity1DirectionOfCollision = EDirection_RIGHT;
        entity2DirectionOfCollision = EDirection_LEFT;
        entity1DirectionToSetTo = EDirection_LEFT;
        entity2DirectionToSetTo = EDirection_RIGHT;
    }
    else
    {
        // 2 is to the left of 1
        entity1DirectionOfCollision = EDirection_LEFT;
        entity2DirectionOfCollision = EDirection_RIGHT;
        entity1DirectionToSetTo = EDirection_RIGHT;
        entity2DirectionToSetTo = EDirection_LEFT;
    }

    if (curEntity1.getClassType() == EEntityClassTypes_ENEMY  or curEntity1.getCharacterType() == EEntityCharacterTypes_P_MOVING_PLATFORM)
    {
        if (curEntity1.mMovementManager.getCurDirection() != entity1DirectionToSetTo)
        {
            curEntity1.mMovementManager.collided(entity1DirectionOfCollision);
        }
    }
    if (curEntity2.getClassType() == EEntityClassTypes_ENEMY  or curEntity2.getCharacterType() == EEntityCharacterTypes_P_MOVING_PLATFORM)
    {
        if (curEntity2.mMovementManager.getCurDirection() != entity2DirectionToSetTo)
        {
            curEntity2.mMovementManager.collided(entity2DirectionOfCollision);
        }
    }
}

void CollisionManager::entitiesCollidedVertical(Entity& curEntity1, Entity& curEntity2)
{
    EDirection entity1DirectionToSetTo;
    EDirection entity2DirectionToSetTo;
    EDirection entity1DirectionOfCollision;
    EDirection entity2DirectionOfCollision;
    if (curEntity1.mMovementManager.getHitbox().getTopLeft().getY() < curEntity2.mMovementManager.getHitbox().getTopLeft().getY())
    {
        RidingIsland* pEntity1Island = returnLastFrameRidingIsland(curEntity1);
        RidingIsland* pEntity2Island = returnLastFrameRidingIsland(curEntity2);
        if (pEntity2Island != nullptr and (pEntity1Island == pEntity2Island))
        {
            // in riding island don't collide
            return;
        }
        // 1 is above 2
        entity1DirectionOfCollision = EDirection_DOWN;
        entity2DirectionOfCollision = EDirection_UP;
        entity1DirectionToSetTo = EDirection_UP;
        entity2DirectionToSetTo = EDirection_DOWN;
    }
    else
    {
        RidingIsland* pEntity1Island = returnLastFrameRidingIsland(curEntity1);
        RidingIsland* pEntity2Island = returnLastFrameRidingIsland(curEntity2);
        if (pEntity1Island != nullptr and (pEntity1Island == pEntity2Island))
        {
            // in riding island don't collide
            return;
        }
        // 2 is above 1
        entity1DirectionOfCollision = EDirection_UP;
        entity2DirectionOfCollision = EDirection_DOWN;
        entity1DirectionToSetTo = EDirection_DOWN;
        entity2DirectionToSetTo = EDirection_UP;
    }

    if (curEntity1.getClassType() == EEntityClassTypes_ENEMY or curEntity1.getCharacterType() == EEntityCharacterTypes_P_MOVING_PLATFORM)
    {
        if (curEntity1.mMovementManager.getCurDirectionY() != entity1DirectionToSetTo)
        {
            curEntity1.mMovementManager.collided(entity1DirectionOfCollision);
        }
    }
    if (curEntity2.getClassType() == EEntityClassTypes_ENEMY or curEntity2.getCharacterType() == EEntityCharacterTypes_P_MOVING_PLATFORM)
    {
        if (curEntity2.mMovementManager.getCurDirectionY() != entity2DirectionToSetTo)
        {
           curEntity2.mMovementManager.collided(entity2DirectionOfCollision);
        }
    }
}

void CollisionManager::addCollision(Entity& curEntity1, Entity& curEntity2) 
{
    Collision collisionToAdd = Collision(curEntity1, curEntity2);
    if (std::find(mvThisFrameCollisions.begin(), mvThisFrameCollisions.end(), collisionToAdd) == mvThisFrameCollisions.end())
    {
        // unique collision
        mvThisFrameCollisions.push_back(collisionToAdd);
    }
}

void CollisionManager::moveRidingIslands()
{
    for (RidingIsland& curRidingIsland : mvRidingIslands)
    {
        curRidingIsland.moveRidingContacts();
    }
}

void CollisionManager::moveLastFrameRidingIslands()
{
    for (RidingIsland& curRidingIsland : mvLastFrameRidingIslands)
    {
        curRidingIsland.moveRidingContacts();
    }
}

void CollisionManager::addRidingContact(Entity& ridingObject, Entity& objectToRide)
{
    if (objectToRide.getType() != EEntityType_NON_STATIC or !objectToRide.mRideable) 
    {
        // can't ride this object
        return;
    }
    const Hitbox ridingObjectHitbox = ridingObject.mMovementManager.getHitbox();
    const Hitbox objectToRideHitbox = objectToRide.mMovementManager.getHitbox();
    const int xOverlap = rangeOverlapDistance(ridingObjectHitbox.getTopLeft().getX(), ridingObjectHitbox.getBottomRight().getX(), objectToRideHitbox.getTopLeft().getX(), objectToRideHitbox.getBottomRight().getX());
    const int ridingObjectMovement = ridingObject.mMovementManager.getMovementVect2().getX();
    const int objectToRideMovement = objectToRide.mMovementManager.getMovementVect2().getX();
    const int greatestMovementIncrement = std::max(ridingObjectMovement, objectToRideMovement);
    if (xOverlap >= greatestMovementIncrement)
    {
        RidingIsland* ridingIsland = returnRidingIslandEntityIn(ridingObject);
        if (ridingIsland != nullptr)
        {
            ridingIsland->addRidingContact(objectToRide);
            return;
        }
        ridingIsland = returnRidingIslandEntityIn(objectToRide);
        if (ridingIsland != nullptr)
        {
            ridingIsland->addRidingContact(ridingObject);
            return;
        }
        mvRidingIslands.push_back(RidingIsland(ridingObject, objectToRide));
    }
}

RidingIsland* CollisionManager::returnRidingIslandEntityIn(const Entity& entity)
{
    for (RidingIsland& curIsland : mvRidingIslands)
    {      
        for (Entity* pCurContact : curIsland.mvpRidingContacts)
        {
            if (&entity == pCurContact)
            {
                return &curIsland;
            }
        }
    }
    return nullptr;
}

RidingIsland* CollisionManager::returnLastFrameRidingIsland(const Entity& entity)
{
    for (RidingIsland& curIsland : mvLastFrameRidingIslands)
    {
        for (Entity* pCurContact : curIsland.mvpRidingContacts)
        {
            if (&entity == pCurContact)
            {
                return &curIsland;
            }
        }
    }
    return nullptr;
}

void CollisionManager::updateLastFrameRidingIslands() { mvLastFrameRidingIslands = mvRidingIslands; }