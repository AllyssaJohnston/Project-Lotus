#include "collisionHelpers.h"

Collision::Collision(Entity& entity1, Entity& entity2) : mEntity1(entity1), mEntity2(entity2) { ; }

bool Collision::operator== (const Collision& other) const { return (&mEntity1 == &other.mEntity1 && &mEntity2 == &other.mEntity2) or (&mEntity1 == &other.mEntity2 && &mEntity2 == &other.mEntity1); }

bool Collision::operator!= (const Collision& other) const { return !(*this == other); }



RidingIsland::RidingIsland(Entity& ridingObject, Entity& objectToRide)
{
    mpTop = &ridingObject;
    mpBase = &objectToRide;
    mvpRidingContacts.push_back(&ridingObject);
    mvpRidingContacts.push_back(&objectToRide);
}

RidingIsland::~RidingIsland()
{
    mpTop = nullptr;
    mpBase = nullptr;
    for (Entity* ridingContact : mvpRidingContacts)
    {
        ridingContact = nullptr;
    }
}

void RidingIsland::moveRidingContacts()
{
    if (mpBase->mMovementManager.getPath() == EEntityMovementPath_HORIZONTAL or mpBase->mMovementManager.getPath() == EEntityMovementPath_HORIZONTAL_CAN_FALL)
    {
        const int ridingContactMove = mpBase->mMovementManager.getXChange();
        if (ridingContactMove != 0)
        {
            for (Entity* pCurContact : mvpRidingContacts)
            {
                if (pCurContact != mpBase)
                {
                    pCurContact->mMovementManager.getHitbox().updateTopLeft(Vect2(ridingContactMove, 0));
                }
            }
        }
    }
    else
    {
        if (mpBase->mMovementManager.getCurDirectionY() == EDirection_UP)
        {
            for (Entity* pCurContact : mvpRidingContacts)
            {
                if (pCurContact != mpBase)
                {
                    pCurContact->mMovementManager.getHitbox().updateTopLeftY(-mpBase->mMovementManager.getMovementVect2().getY());
                }
            }
        }
    }
    separateRidingContacts();
}

void RidingIsland::separateRidingContacts()
{
    EBoxSide axis;
    for (int count = (int)mvpRidingContacts.size() - 1; count > 0; count--)
    {
        Entity* entity1 = mvpRidingContacts[count];
        Entity* entity2 = mvpRidingContacts[count - 1];
        const bool doSeparate = true;
        if (entity1->mMovementManager.getHitbox().getCenter().getY() < entity2->mMovementManager.getHitbox().getCenter().getY())
        {
            // above
            axis = entity1->mMovementManager.getHitbox().separate(entity2->mMovementManager.getHitbox(), doSeparate);
        }
        else
        {
            axis = entity2->mMovementManager.getHitbox().separate(entity1->mMovementManager.getHitbox(), doSeparate);
        }
    }
}

void RidingIsland::addRidingContact(Entity& entity)
{
    if (std::find(mvpRidingContacts.begin(), mvpRidingContacts.end(), &entity) != mvpRidingContacts.end())
    {
        // already in list
        return;
    }

    if (entity.mMovementManager.getHitbox().getBottomRight().getY() > mpBase->mMovementManager.getHitbox().getBottomRight().getY())
    {
        mpBase = &entity;
    }
    if (entity.mMovementManager.getHitbox().getTopLeft().getY() < mpTop->mMovementManager.getHitbox().getTopLeft().getY())
    {
        mpTop = &entity;
    }
    for (int count = 0; count < mvpRidingContacts.size(); count++)
    {
        if (entity.mMovementManager.getHitbox().getCenter().getY() <= mvpRidingContacts[count]->mMovementManager.getHitbox().getCenter().getY())
        {
            mvpRidingContacts.insert(mvpRidingContacts.cbegin() + count, &entity);
            return;
        }
    }
    mvpRidingContacts.push_back(&entity);
}