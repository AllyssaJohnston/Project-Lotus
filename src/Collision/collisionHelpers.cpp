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
    if (mpBase->getMovementManager().getPath() == EEntityMovementPath_HORIZONTAL or mpBase->getMovementManager().getPath() == EEntityMovementPath_HORIZONTAL_CAN_FALL)
    {
        const int ridingContactMove = mpBase->getMovementManager().getXChange();
        if (ridingContactMove != 0)
        {
            for (Entity* pCurContact : mvpRidingContacts)
            {
                if (pCurContact != mpBase)
                {
                    pCurContact->getMovementManager().getHitbox().updateTopLeft(Vect2(ridingContactMove, 0));
                }
            }
        }
    }
    else
    {
        if (mpBase->getMovementManager().getCurDirectionY() == EDirection_UP)
        {
            for (Entity* pCurContact : mvpRidingContacts)
            {
                if (pCurContact != mpBase)
                {
                    pCurContact->getMovementManager().getHitbox().updateTopLeftY(-mpBase->getMovementManager().getMovementVect2().getY());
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
        if (entity1->getMovementManager().getHitbox().getCenter().getY() < entity2->getMovementManager().getHitbox().getCenter().getY())
        {
            // above
            axis = entity1->getMovementManager().getHitbox().separate(entity2->getMovementManager().getHitbox(), doSeparate);
        }
        else
        {
            axis = entity2->getMovementManager().getHitbox().separate(entity1->getMovementManager().getHitbox(), doSeparate);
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

    if (entity.getMovementManager().getHitbox().getBottomRight().getY() > mpBase->getMovementManager().getHitbox().getBottomRight().getY())
    {
        mpBase = &entity;
    }
    if (entity.getMovementManager().getHitbox().getTopLeft().getY() < mpTop->getMovementManager().getHitbox().getTopLeft().getY())
    {
        mpTop = &entity;
    }
    for (int count = 0; count < mvpRidingContacts.size(); count++)
    {
        if (entity.getMovementManager().getHitbox().getCenter().getY() <= mvpRidingContacts[count]->getMovementManager().getHitbox().getCenter().getY())
        {
            mvpRidingContacts.insert(mvpRidingContacts.cbegin() + count, &entity);
            return;
        }
    }
    mvpRidingContacts.push_back(&entity);
}