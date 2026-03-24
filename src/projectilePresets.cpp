#include "projectilePresets.h"

ProjectilePreset::ProjectilePreset() : EntityPreset()
{
	mEntityClassType			= EEntityClassTypes_PROJECTILE;
	mEntityType					= EEntityType_NON_STATIC;

	mCharacterMode = ECharacterModes_MOVING;
	mvMovementCodes = { EEntityMovements_FLY };
	mMovementPath = EEntityMovementPath_DIAGONAL;

	mHitboxEdges				= HitboxEdges(EEntityEdgeType_HAZARDOUS, EEntityEdgeType_HAZARDOUS, EEntityEdgeType_HAZARDOUS, EEntityEdgeType_HAZARDOUS);
	mSpreadEdges = false;
	mSpreadEdgesInterval = 0;
	mImmuneToStatusEffects = false;

	mVulnerableToProjectiles = true;
}

PlayerProjectilePreset::PlayerProjectilePreset(EEntityMovementPath movementPath) : ProjectilePreset()
{
	mEntityCharacterType      = EEntityCharacterTypes_PJ_PLAYER_PROJECTILE;
	mTypeName = "PLAYER PROJECTILE";

	mMovementVect2            = Vect2(6, 6);
	mMovementPath             = movementPath;

	std::vector <std::string> vAnimationStationaryFileNames;
	if (mMovementPath == EEntityMovementPath_HORIZONTAL)
	{
		mWidth  = 30;
		mHeight = 13;
		vAnimationStationaryFileNames = { "Projectiles/sword.bmp" };
	}
	else
	{
		mWidth  = 13;
		mHeight = 30;
		vAnimationStationaryFileNames = { "Projectiles/SwordV.bmp" };
	}

	const int imageOffsetX = 0;
	const int imageOffsetY = 0;
	const int maxImageWidth  = 80;
	const int maxImageHeight = 80;
	const int  stationaryFrameRate = 0;
	const bool stationaryMustFinish = false;
	mvAnimationPresets = { AnimationPreset(EAnimationType_STATIONARY, vAnimationStationaryFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, stationaryFrameRate, stationaryMustFinish) };
}

EnemyProjectilePreset::EnemyProjectilePreset() : ProjectilePreset()
{
	mEntityCharacterType      = EEntityCharacterTypes_PJ_ENEMY_PROJECTILE;
	mTypeName = "ENEMY PROJECTILE";

	mMovementVect2            = Vect2(5, 5);

	mWidth                    = 25;
	mHeight                   = 25;

	const int imageOffsetX = 0;
	const int imageOffsetY = 0;
	int maxImageWidth         = 35;
	int maxImageHeight        = 35;
	int  stationaryFrameRate = 0;
	bool stationaryMustFinish = false;
	std::vector <std::string> vAnimationStationaryFileNames = { "Projectiles/Fireball.bmp" };
	mvAnimationPresets = { AnimationPreset(EAnimationType_STATIONARY, vAnimationStationaryFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, stationaryFrameRate, stationaryMustFinish) };
}