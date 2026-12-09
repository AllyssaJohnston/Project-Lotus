#pragma once
#include <vector>
#include "helpers.h"
#include "Entities/entity.h"

struct Collision
{
    Entity& mEntity1;
    Entity& mEntity2;

    Collision(Entity& entity1, Entity& entity2);

    bool operator== (const Collision& other) const;

    bool operator!= (const Collision& other) const;
};

struct RidingIsland
{
    Entity* mpBase{ nullptr };
    Entity* mpTop{ nullptr };
    std::vector <Entity*> mvpRidingContacts{};

    RidingIsland(Entity& ridingObject, Entity& objectToRide);

    ~RidingIsland();

    void moveRidingContacts();

    void separateRidingContacts();

    void addRidingContact(Entity& entity);
};