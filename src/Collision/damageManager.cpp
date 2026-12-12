#include "damageManager.h"

bool willKillCharacter(const Entity& entityInDanger, const Entity& dangeringEntity, const EEntityEdgeType edgeType)
{
    if (entityInDanger.hasCharacteristic(EEntityCharacteristicsTypes_INVINCIBLE))
    {
        return false;
    }

    return ( willSquishCharacter(entityInDanger, dangeringEntity, edgeType)
         or (edgeType == EEntityEdgeType_SPIKEY     and !entityInDanger.hasCharacteristic(EEntityCharacteristicsTypes_SPIKE_RESISTENT))
         or (edgeType == EEntityEdgeType_BURNING    and !entityInDanger.hasCharacteristic(EEntityCharacteristicsTypes_FIRE_RESISTENT))
         or (edgeType == EEntityEdgeType_ELECTRIC   and !entityInDanger.hasCharacteristic(EEntityCharacteristicsTypes_ELECTRICITY_RESISTENT)));
}

bool willSquishCharacter(const Entity& entityInDanger, const Entity& dangeringEntity, const EEntityEdgeType edgeType)
{
    const bool crushing = edgeType == EEntityEdgeType_HAZARDOUS && !entityInDanger.hasCharacteristic(EEntityCharacteristicsTypes_CRUSH_RESISTENT);
    const bool crushable = entityInDanger.mMovementManager.isOnGround() || (!entityInDanger.mMovementManager.isOnGround() && !dangeringEntity.mMovementManager.isOnGround());
    return crushing and crushable;
}

void spreadEdges(Entity& spreadingEntity, Entity& entityToSpreadTo)
{
    if (spreadingEntity.getAmAlive() and entityToSpreadTo.getAmAlive() and 
        ( spreadingEntity.mSpreadEdges or (spreadingEntity.mMovementManager.haveStatusEffect() and !entityToSpreadTo.mImmuneToStatusEffects)))
    {
        const HitboxEdges edges    = spreadingEntity.mMovementManager.getHitboxEdges();
        const int         interval = spreadingEntity.mSpreadEdgesInterval;
        entityToSpreadTo.mMovementManager.setCurHitboxEdges(edges, interval);
    }
}