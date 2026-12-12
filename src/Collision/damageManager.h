#pragma once
#include "Entities/entity.h"

bool willKillCharacter(const Entity& entityInDanager, const Entity& dangeringEntity, const EEntityEdgeType edgeType);

bool willSquishCharacter(const Entity& entityInDanger, const Entity& dangeringEntity, const EEntityEdgeType edgeType);

void spreadEdges(Entity& spreadingEntity, Entity& entityToSpreadTo);