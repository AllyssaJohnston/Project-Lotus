#pragma once
#include <corecrt_math_defines.h>
#include <algorithm>
#include "globals.h"
#include "player.h"
#include "world.h"
#include "Entities/projectile.h"
#include "screen.h"
#include "collisionManager.h"
#include "damageManager.h"
#include "Entities/platform.h"
#include "Entities/entity.h"
#include "Entities/enemy.h"
#include "levelEffects.h"
#include "Movement/movementManager.h"
#include "Movement/movementHelpers.h"
#include "slashManager.h"
#include "levelmanager.h"
#include "physicsWorld.h"
#include "physicsWorldHelpers.h"
#include "worldDataHelpers.h"


class WorldData
{
public:
    Player						mPlayer{ Player() };
    std::vector <World*>        mvpWorlds{};
  
    int							mCurWorldNumber = -1;  //init in main
    int                         mCurLevelNumber = -1;  //init in main
    PhysicsWorld				mPhysicsWorld;
    LevelChunk					mCurLevelChunk;
    std::vector <Projectile*>   mvpProjectiles;
    int                         mProjectileLimit      = 3;
    const int					mMaxProjectileLimit   = 7;
    int                         mNumLotusCollectibles = 0;
    ScreenObject&               mScreen;

private:
    SlashManager&       mSlashManager;
    CollisionManager&   mCollisionManager;
    LevelManager&       mLevelManager;

public:

    WorldData(ScreenObject& screen, SlashManager& slashManager, CollisionManager& collisionManager, LevelManager& levelManager);

    ~WorldData();

    void entityPreTickCalcMovement();

    void createLevelChunk();

    void updateCurLevelChunk();

    void updateBackgroundEffects();

    void entityCollisions();


    void playerShootProjectile(const EEntityMovementPath path);

    void playerSwordSlash();

    void enemyShootProjectile(Enemy& curEnemy);

    int  getNumPlayerProjectiles();

    void clearDeadProjectiles();


    void entityPostTick();

  
    void updatePermanentCollectibles();


    void killedCharacter(Entity& characterKilled, const bool instantDeath = false);
   

    void resetStats();

    void resetToCheckpoint();

    void resetBaseStats();


    void setNextLevel();

    // Creates the Box2D world for the current level, fills it with static
    // fixtures and sensors, and destroys the previous world.
    void syncPhysicsWorld();

    void renderTexture(SDL_Texture* pHitboxTexture, const Hitbox& hitbox, const Vect2& imageOffset);
    void renderTexture(SDL_Texture* pHitboxTexture, const Hitbox& hitbox, const EImageOffset offsetType, const Vect2& imageOffset, const EDirection entityFacingDirection, 
        const bool rotating, const float rotation);

    void renderEntityWithHitbox(Entity& curEntity);
    void renderEntityWithHitbox(const ImageObject& curImageObject, SDL_Texture* pHitboxTexture, const EImageOffset offsetType, const EDirection entityFacingDirection, const Hitbox& entityHitbox,
        const bool rotating, const float rotation);

    void renderEntityViaChunk(Entity& curEntity);
    void renderEntityViaChunk(const ImageObject& curImageObject, const Hitbox& entityHitbox);

    void renderEntityViaSplice(Entity& curEntity);
    void renderEntityViaSplice(const AnimationManager& animationManager, const Hitbox& entityHitbox);

    void renderEntity(Entity& curEntity);
    void renderEntity(const ImageObject& curImageObject, const EImageOffset offsetType, const EDirection entityFacingDirection, const Hitbox& entityHitbox);
    void renderEntity(const ImageObject& curImageObject, const EImageOffset offsetType, const EDirection entityFacingDirection, const Hitbox& entityHitbox, const bool rotating, float rotation);

    void renderBackgrounds();

    void renderBackgroundEffects();

    void renderCircleGradient(const SDL_Color& color, const Vect2& center, const int radius);

private:
    void getAllDynamicEntities(std::vector<Entity*>& vpDynamicEntities, const Hitbox& hitbox);
    void getAllStaticEntities(std::vector<Entity*>& vpStaticEntities, const Hitbox& hitbox);

    void updateNonstaticMovement(std::vector<Entity*>& vpNonstaticEntities);

    void updatePlayerCollisions();
    void collideWithWorld(Entity& curEntity);
    void collideWithPlatforms(Entity& curEntity);
    void collideWithNonStaticPlatforms(Entity& curEntity);
    void collideWithEnemies(Entity& curEntity);
    void slashCollisions();
    void collectedCollectible(Collectible& collectible);

    void resolveMovingPlatformKinematic(Entity& entity, const Hitbox& levelHitbox);
    void resolveEnemyKinematic(Entity& entity, const Hitbox& levelHitbox);
    void resolveProjectileKinematic(Entity& entity, const Hitbox& levelHitbox);
    KinematicMove resolvePlayerKinematic(Level& level, MovementManager& movementManager);

	// Returns true when a teleporter should abort the rest of the player collision pass.
    bool applyStaticKinematicContacts(MovementManager& movementManager, const KinematicMove& move, bool& collidedWithWallJumpable);

    void stepAirVentRise(MovementManager& movementManager);

    void applyAreaEffectPushes(MovementManager& movementManager);

    void saveInGameStats();

    CanGoToNextLevelResults canGoToNextLevel();
};