#include "platformPresets.h"

PPlatformPreset::PPlatformPreset() : EntityPreset()
{
	mEntityClassType			= EEntityClassTypes_PLATFORM;
	mvEntityCharacteristicTypes	= { EEntityCharacteristicsTypes_INVINCIBLE };
	mEntityType					= EEntityType_STATIC;

	mCharacterMode  = ECharacterModes_STATIC;
	mvMovementCodes  = { EEntityMovements_NONE };
	mMovementPath	= EEntityMovementPath_NONE;
	
	mCurDirection = EDirection_NONE;

	mMovementVect2 = Vect2(0, 0);

	mVulnerableToProjectiles	= false;
	mRideable					= true;

	mSpreadEdges			= false;
	mSpreadEdgesInterval	= 0;
	mImmuneToStatusEffects	= false;

	mMovementEffect = 0;

	mWidth  = -1;
	mHeight = -1;

	mExtraWidth = 0;
	mExtraHeight = 0;
}



PStandardPreset::PStandardPreset(int worldNumber) : PPlatformPreset()
{
	mEntityCharacterType      = EEntityCharacterTypes_P_STANDARD;
	mTypeName = "STANDARD";

	mHitboxEdges = HitboxEdges(EEntityEdgeType_NEUTRAL, EEntityEdgeType_NON_EXISTENT, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL);

	setUpAnimationPresets(EWorldType(worldNumber));
}

void PStandardPreset::setUpAnimationPresets(EWorldType worldType)
{
	std::vector <std::string> vHorizontalFileNames;
	std::vector <std::string> vVerticalFileNames;
	switch (worldType)
	{
	case EWorldType_EARTH:
		vHorizontalFileNames = { "Platforms/Earth/platformStandardEarth.bmp" };
		vVerticalFileNames	= { "Platforms/Earth/platformStandardEarthV.bmp" };
		break;
	case EWorldType_FIRE:
		vHorizontalFileNames = { "Platforms/Fire/platformStandardFire.bmp" };
		vVerticalFileNames	= { "Platforms/Fire/platformStandardFireV.bmp" };
		break;
	case EWorldType_WATER:
		vHorizontalFileNames = { "Platforms/Water/platformStandardWater.bmp" };
		vVerticalFileNames	= { "Platforms/Water/platformStandardWaterV.bmp"};
		break;
	case EWorldType_AIR:
	default:
		vHorizontalFileNames = { "Platforms/Air/platformStandardAir.bmp" };
		vVerticalFileNames	= { "Platforms/Air/platformStandardAirV.bmp"};
		break;
	}

	mHorizontalAnimationPresets = { vHorizontalFileNames };
	mVerticalAnimationPresets	= { vVerticalFileNames };
}



PSolidPreset::PSolidPreset(int worldNumber) : PPlatformPreset()
{
	mEntityCharacterType = EEntityCharacterTypes_P_SOLID;
	mTypeName = "SOLID";

	mHitboxEdges = HitboxEdges(EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL);

	setUpAnimationPresets(EWorldType(worldNumber));
}

void PSolidPreset::setUpAnimationPresets(EWorldType worldType)
{
	std::vector <std::string> vHorizontalFileNames;
	std::vector <std::string> vVerticalFileNames;
	switch (worldType)
	{
	case EWorldType_EARTH:
		vHorizontalFileNames = { "Platforms/Earth/platformSolidEarth.bmp" };
		vVerticalFileNames	= { "Platforms/Earth/platformSolidEarthV.bmp"};
		break;
	case EWorldType_FIRE:
		vHorizontalFileNames = { "Platforms/Fire/platformSolidFire.bmp" };
		vVerticalFileNames	= { "Platforms/Fire/platformSolidFireV.bmp"};
		break;
	case EWorldType_WATER:
	default:
		vHorizontalFileNames = { "Platforms/Water/platformSolidWater.bmp" };
		vVerticalFileNames	= { "Platforms/Water/platformSolidWaterV.bmp" };
		break;
	}

	mHorizontalAnimationPresets = { vHorizontalFileNames };
	mVerticalAnimationPresets	= { vVerticalFileNames };
}



PStickyPreset::PStickyPreset() : PPlatformPreset()
{
	mEntityCharacterType = EEntityCharacterTypes_P_STICKY;
	mTypeName = "STICKY";
	
	mHitboxEdges = HitboxEdges(EEntityEdgeType_STICKY, EEntityEdgeType_NON_EXISTENT, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL);

	mMovementEffect = -4;

	const std::vector <std::string> vHorizontalFileNames = { "Platforms/Fire/platformSticky.bmp" };
	mHorizontalAnimationPresets = { vHorizontalFileNames};
}



PIcyPreset::PIcyPreset() : PPlatformPreset()
{
	mEntityCharacterType		= EEntityCharacterTypes_P_ICY;
	mvEntityCharacteristicTypes = { EEntityCharacteristicsTypes_SLIPPERY };
	mTypeName = "ICY";
	
	mHitboxEdges				= HitboxEdges(EEntityEdgeType_ICY, EEntityEdgeType_NON_EXISTENT, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL);

	mMovementEffect = 2;

	const std::vector <std::string> vHorizontalFileNames = { "Platforms/Water/platformIcy.bmp" };
	mHorizontalAnimationPresets = {vHorizontalFileNames };
}



PMagneticPreset::PMagneticPreset() : PPlatformPreset()
{
	mEntityCharacterType		= EEntityCharacterTypes_P_MAGNETIC;
	mvEntityCharacteristicTypes = { EEntityCharacteristicsTypes_MAGNETIC };
	mTypeName = "METALLIC";
	
	mHitboxEdges				= HitboxEdges(EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL);

	const std::vector <std::string> vHorizontalFileNames = { "Platforms/Water/platformMetallic.bmp" };
	mHorizontalAnimationPresets = { vHorizontalFileNames };	
}



PCrumblingPreset::PCrumblingPreset() : PPlatformPreset()
{
	mEntityCharacterType = EEntityCharacterTypes_P_CRUMBLING;
	mTypeName = "CRUMBLING";
	
	mHitboxEdges =		 HitboxEdges(EEntityEdgeType_CRUMBLING,    EEntityEdgeType_NON_EXISTENT, EEntityEdgeType_NEUTRAL,	   EEntityEdgeType_NEUTRAL);
	mHiddenHitboxEdges = HitboxEdges(EEntityEdgeType_NON_EXISTENT, EEntityEdgeType_NON_EXISTENT, EEntityEdgeType_NON_EXISTENT, EEntityEdgeType_NON_EXISTENT);

	const int imageOffsetX = 0;
	const int imageOffsetY = 0;
	const int  frameRate  = 4;
	const bool mustFinish = true;
	const std::vector <std::string> vHorizontalFileNames = {"Platforms/Fire/platformCrumbling01.bmp", "Platforms/Fire/platformCrumbling02.bmp",
															"Platforms/Fire/platformCrumbling03.bmp", "Platforms/Fire/platformCrumbling04.bmp",
															"Platforms/Fire/platformCrumbling05.bmp", "Platforms/Fire/platformCrumbling06.bmp",
															"Platforms/Fire/platformCrumbling07.bmp", "Platforms/Fire/platformCrumbling08.bmp",
															"Platforms/Fire/platformCrumbling09.bmp", "Platforms/Fire/platformCrumbling10.bmp"};
	mHorizontalAnimationPresets = { AnimationPreset(EAnimationType_PLAY, vHorizontalFileNames, imageOffsetX, imageOffsetY, frameRate, mustFinish) };
}



PSpikePreset::PSpikePreset() : PPlatformPreset()
{
	mEntityCharacterType      = EEntityCharacterTypes_P_SPIKE;
	mTypeName = "SPIKE";
	
	mHitboxEdges = HitboxEdges(EEntityEdgeType_SPIKEY, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL);

	mHowToDetermineWidthHeight = EImageRendering_SPLICE;

	const std::vector <std::string> vHorizontalFileNames = { "Platforms/platformSpike1.bmp", "Platforms/platformSpike2.bmp", "Platforms/platformSpike3.bmp" };
	mHorizontalAnimationPresets = { vHorizontalFileNames };	
}



PLavaPreset::PLavaPreset() : PPlatformPreset()
{
	mEntityCharacterType      = EEntityCharacterTypes_P_LAVA;
	mTypeName = "LAVA";

	mHitboxEdges = HitboxEdges(EEntityEdgeType_BURNING, EEntityEdgeType_BURNING, EEntityEdgeType_BURNING, EEntityEdgeType_BURNING);


	const std::vector <std::string> vHorizontalFileNames = { "Platforms/platformLava.bmp" };
	mHorizontalAnimationPresets = { vHorizontalFileNames };

	const std::vector <std::string> vVerticalFileNames = { "Platforms/platformLavaV.bmp" };
	mVerticalAnimationPresets = { vVerticalFileNames };
}



PElectricPreset::PElectricPreset() : PPlatformPreset()
{
	mEntityCharacterType      = EEntityCharacterTypes_P_ELECTRIC;
	mTypeName = "ELECTRIC";
	
	mHitboxEdges = HitboxEdges(EEntityEdgeType_ELECTRIC, EEntityEdgeType_ELECTRIC, EEntityEdgeType_ELECTRIC, EEntityEdgeType_ELECTRIC);
	mSpreadEdges = true;
	mSpreadEdgesInterval = 15;

	std::vector <std::string> vHorizontalFileNames = { "Platforms/Water/platformElectric.bmp" };
	mHorizontalAnimationPresets = { vHorizontalFileNames};

	std::vector <std::string> vVerticalFileNames = { "Platforms/Water/platformElectricV.bmp" };
	mVerticalAnimationPresets = {vVerticalFileNames};
}



PBouncyPreset::PBouncyPreset() : PPlatformPreset()
{
	mEntityCharacterType      = EEntityCharacterTypes_P_BOUNCY;
	mTypeName = "BOUNCY";
	
	mHitboxEdges = HitboxEdges(EEntityEdgeType_BOUNCY, EEntityEdgeType_NON_EXISTENT, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL);

	std::vector <std::string> vHorizontalFileNames = { "Platforms/Earth/platformBouncy.bmp" };
	mHorizontalAnimationPresets = { vHorizontalFileNames };

	std::vector <std::string> vVerticalFileNames = { "Platforms/Earth/platformBouncyV.bmp" };
	mVerticalAnimationPresets = { vVerticalFileNames};
}



PWallJumpablePreset::PWallJumpablePreset() : PPlatformPreset()
{
	mEntityCharacterType      = EEntityCharacterTypes_P_WALL_JUMPABLE;
	mTypeName = "WALL JUMPABLE";
	
	mHitboxEdges = HitboxEdges(EEntityEdgeType_NEUTRAL, EEntityEdgeType_NON_EXISTENT, EEntityEdgeType_WALL_JUMPABLE, EEntityEdgeType_WALL_JUMPABLE);

	std::vector <std::string> vHorizontalFileNames = { "Platforms/platformBouncy.bmp" };
	mHorizontalAnimationPresets = { vHorizontalFileNames };

	std::vector <std::string> vVerticalFileNames = { "Platforms/platformBouncyV.bmp" };
	mVerticalAnimationPresets = { vVerticalFileNames };
}



PGatePreset::PGatePreset(int worldNumber) : PPlatformPreset()
{
	mEntityCharacterType	= EEntityCharacterTypes_P_GATE;
	mTypeName = "GATE";
	
	mHitboxEdges			= HitboxEdges(EEntityEdgeType_NEUTRAL,	   EEntityEdgeType_NEUTRAL,		 EEntityEdgeType_NEUTRAL,	   EEntityEdgeType_NEUTRAL);
	mHiddenHitboxEdges		= HitboxEdges(EEntityEdgeType_NON_EXISTENT, EEntityEdgeType_NON_EXISTENT, EEntityEdgeType_NON_EXISTENT, EEntityEdgeType_NON_EXISTENT);
	
	mHowToDetermineWidthHeight = EImageRendering_USE_WIDTH_AND_HEIGHT_INPUT;

	setUpAnimationPresets(EWorldType(worldNumber));
}

void PGatePreset::setUpAnimationPresets(EWorldType worldType)
{
	mExtraWidth = 25;

	std::vector <std::string> vVerticalFileNames;
	switch (worldType)
	{
	case EWorldType_EARTH:
		vVerticalFileNames = { "Platforms/Earth/platformGateEarth.bmp" };
		mExtraWidth = 35;
		break;
	case EWorldType_FIRE:
		vVerticalFileNames = { "Platforms/Fire/platformGateFire.bmp" };
		break;
	case EWorldType_WATER:
	default:
		vVerticalFileNames = { "Platforms/Water/platformGateWater.bmp" };
		break;
	}

	mVerticalAnimationPresets = { vVerticalFileNames };
}


PTargetGatePreset::PTargetGatePreset(int worldNumber) : PGatePreset(worldNumber)
{
	mEntityCharacterType = EEntityCharacterTypes_P_TARGET_GATE;
	mTypeName = "TARGET GATE";

	setUpAnimationPresets(EWorldType(worldNumber));
}

void PTargetGatePreset::setUpAnimationPresets(EWorldType worldType)
{
	mExtraWidth = 25;

	std::vector <std::string> vVerticalFileNames;
	switch (worldType)
	{
	case EWorldType_EARTH:
		vVerticalFileNames = { "Platforms/Earth/platformTargetGateEarth.bmp" };
		mExtraWidth = 35;
		break;
	case EWorldType_FIRE:
		vVerticalFileNames = { "Platforms/Fire/platformTargetGateFire.bmp" };
		break;
	case EWorldType_WATER:
		vVerticalFileNames = { "Platforms/Water/platformTargetGateWater.bmp" };
		break;
	}
	
	mVerticalAnimationPresets = { vVerticalFileNames };
}


PPressureOperatedGatePreset::PPressureOperatedGatePreset() : PGatePreset(0)
{
	mEntityCharacterType      = EEntityCharacterTypes_P_PRESSURE_OPERATED_GATE;
	mTypeName = "PRESSURE OPERATED GATE";

	mExtraWidth = 25;
	mHowToDetermineWidthHeight = EImageRendering_USE_WIDTH_AND_HEIGHT_INPUT;

	std::vector <std::string> vVerticalFileNames = { "Platforms/Fire/platformPressureOperatedGate.bmp" };
	mVerticalAnimationPresets = { vVerticalFileNames };
}



PTargetPreset::PTargetPreset(int worldNumber) : PPlatformPreset()
{
	mEntityCharacterType = EEntityCharacterTypes_P_TARGET;
	mTypeName = "TARGET";

	mVulnerableToProjectiles = true;

	mHitboxEdges =		 HitboxEdges(EEntityEdgeType_NEUTRAL,	   EEntityEdgeType_NEUTRAL,      EEntityEdgeType_NEUTRAL,      EEntityEdgeType_NEUTRAL);
	mHiddenHitboxEdges = HitboxEdges(EEntityEdgeType_NON_EXISTENT, EEntityEdgeType_NON_EXISTENT, EEntityEdgeType_NON_EXISTENT, EEntityEdgeType_NON_EXISTENT);
	
	mHowToDetermineWidthHeight = EImageRendering_GET_BEST_IMAGE_RATIO;
	mExtraWidth  = 10;
	mExtraHeight = 10;

	setUpAnimationPresets(EWorldType(worldNumber));
}

void PTargetPreset::setUpAnimationPresets(EWorldType worldType)
{
	std::vector <std::string> vHorizontalFileNames;
	switch (worldType)
	{
	case EWorldType_EARTH:
		vHorizontalFileNames = { "Platforms/Earth/platformTargetEarth.bmp" };
		break;
	case EWorldType_FIRE:
		vHorizontalFileNames = { "Platforms/Fire/platformTargetFire.bmp" };
		break;
	case EWorldType_WATER:
		vHorizontalFileNames = { "Platforms/Water/platformTargetWater.bmp" };
		break;
	case EWorldType_AIR:
	default:
		vHorizontalFileNames = { "Platforms/Air/platformTargetAir.bmp" };
		break;
	}
	
	mHorizontalAnimationPresets = { vHorizontalFileNames };
}



PCratePreset::PCratePreset() : PPlatformPreset()
{
	mEntityCharacterType		= EEntityCharacterTypes_P_CRATE;
	mEntitySubClassType			= EEntitySubClassTypes_CRATE;
	mEntityType					= EEntityType_NON_STATIC;
	mvEntityCharacteristicTypes = { EEntityCharacteristicsTypes_CRUSH_RESISTENT, EEntityCharacteristicsTypes_SPIKE_RESISTENT, EEntityCharacteristicsTypes_ELECTRICITY_RESISTENT };
	mTypeName = "CRATE";

	mCharacterMode  = ECharacterModes_MOVING;
	mvMovementCodes	= { EEntityMovements_FALL };
	mMovementPath	= EEntityMovementPath_HORIZONTAL_CAN_FALL;
	
	mShouldTrap = true;

	mAutoMoveRule   = EMovementAutoMoveRule_USE_LAST_DIRECTIONAL_DIRECTION;
	mCalcXDirection = true;

	mCurDirection = EDirection_LEFT;
	mMovementVect2 = Vect2(7, 5);
	mJumpDistance	= 75;

	mVulnerableToProjectiles = true;

	mHitboxEdges = HitboxEdges(EEntityEdgeType_NEUTRAL, EEntityEdgeType_HAZARDOUS, EEntityEdgeType_MOVEABLE, EEntityEdgeType_MOVEABLE);
	mSpreadEdges = false;
	mSpreadEdgesInterval = 0;
	mImmuneToStatusEffects = false;

	mHowToDetermineWidthHeight = EImageRendering_USE_WIDTH_AND_HEIGHT_INPUT;

	std::vector <std::string> vHorizontalFileNames = { "Platforms/platformCrate.bmp" };
	mHorizontalAnimationPresets = { vHorizontalFileNames };
}

PMagneticCratePreset::PMagneticCratePreset() : PCratePreset()
{
	mEntityCharacterType		=	EEntityCharacterTypes_P_MAGNETIC_CRATE;
	mvEntityCharacteristicTypes	= { EEntityCharacteristicsTypes_CRUSH_RESISTENT, EEntityCharacteristicsTypes_SPIKE_RESISTENT, EEntityCharacteristicsTypes_FIRE_RESISTENT,
									EEntityCharacteristicsTypes_ELECTRICITY_RESISTENT, EEntityCharacteristicsTypes_MAGNETIC };
	mTypeName = "MAGNETIC CRATE";

	mVulnerableToProjectiles = true;

	mHitboxEdges				= HitboxEdges(EEntityEdgeType_MAGNETIC, EEntityEdgeType_NEUTRAL, EEntityEdgeType_MOVEABLE, EEntityEdgeType_MOVEABLE);
	
	mHowToDetermineWidthHeight = EImageRendering_USE_WIDTH_AND_HEIGHT_INPUT;

	mHorizontalAnimationPresets.clear();
	std::vector <std::string> vHorizontalFileNames = { "Platforms/Water/platformMetalCrate.bmp" };
	mHorizontalAnimationPresets = { vHorizontalFileNames };
}

PArmoredCratePreset::PArmoredCratePreset() : PCratePreset()
{
	mEntityCharacterType      = EEntityCharacterTypes_P_ARMORED_CRATE;
	mvEntityCharacteristicTypes = { EEntityCharacteristicsTypes_CRUSH_RESISTENT, EEntityCharacteristicsTypes_SPIKE_RESISTENT, EEntityCharacteristicsTypes_FIRE_RESISTENT };
	mTypeName = "ARMORED CRATE";

	mHitboxEdges = HitboxEdges(EEntityEdgeType_NEUTRAL, EEntityEdgeType_HAZARDOUS, EEntityEdgeType_MOVEABLE, EEntityEdgeType_MOVEABLE);
	
	mVulnerableToProjectiles = false;

	mHowToDetermineWidthHeight = EImageRendering_USE_WIDTH_AND_HEIGHT_INPUT;

	mHorizontalAnimationPresets.clear();
	std::vector <std::string> vHorizontalFileNames = { "Platforms/Fire/platformArmoredCrate.bmp" };
	mHorizontalAnimationPresets = { vHorizontalFileNames };
}




PPressurePlatePreset::PPressurePlatePreset() : PPlatformPreset()
{
	mEntityCharacterType      = EEntityCharacterTypes_P_PRESSURE_PLATE;
	mTypeName = "PRESSURE PLATE";
	
	mHitboxEdges = HitboxEdges(EEntityEdgeType_WEIGHT_SENSITIVE, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL);

	mHowToDetermineWidthHeight = EImageRendering_USE_WIDTH_AND_HEIGHT_INPUT;

	std::vector <std::string> vHorizontalFileNames = { "Platforms/Fire/platformPressurePlate.bmp" };
	mHorizontalAnimationPresets = { vHorizontalFileNames};
}



PMovingPreset::PMovingPreset(int worldNumber) : PPlatformPreset()
{
	mEntityCharacterType      = EEntityCharacterTypes_P_MOVING_PLATFORM;
	mEntityType = EEntityType_NON_STATIC;
	mTypeName = "MOVING PLATFORM";

	mCharacterMode = ECharacterModes_MOVING;
	mvMovementCodes = { EEntityMovements_FLY };
	mMovementPath = EEntityMovementPath_INVALID;

	mJumpDistance = 0;
	mMovementVect2 = Vect2(4, 5);

	mShouldTrap = true;

	mHitboxEdges = HitboxEdges(EEntityEdgeType_NEUTRAL, EEntityEdgeType_NON_EXISTENT, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL);

	mHowToDetermineWidthHeight = EImageRendering_CHUNK_IMAGES;
	setUpAnimationPresets(EWorldType(worldNumber));
}

void PMovingPreset::setUpAnimationPresets(EWorldType worldType)
{
	int  frameRate = 0;
	bool mustFinish = false;

	std::vector <std::string> vHorizontalFileNames;
	std::vector <std::string> vVerticalFileNames;
	switch (worldType)
	{
	case EWorldType_EARTH:
		vHorizontalFileNames = { "Platforms/platformStandardEarth.bmp" };
		vVerticalFileNames = { "Platforms/platformStandardEarthV.bmp" };
		break;
	case EWorldType_FIRE:
		vHorizontalFileNames = { "Platforms/platformStandardFire.bmp" };
		vVerticalFileNames = { "Platforms/platformStandardFireV.bmp" };
		break;
	case EWorldType_WATER:
	default:
		vHorizontalFileNames = { "Platforms/platformStandardWater.bmp" };
		vVerticalFileNames = { "Platforms/platformStandardWaterV.bmp" };
		break;
	}
	
	mHorizontalAnimationPresets = { vHorizontalFileNames };
	mVerticalAnimationPresets	= { vVerticalFileNames };
}



PAreaEffectPlatformPreset::PAreaEffectPlatformPreset() : PPlatformPreset()
{
	mEntitySubClassType		= EEntitySubClassTypes_AREA_EFFECT;
}


PWindGustPlatformPreset::PWindGustPlatformPreset() : PAreaEffectPlatformPreset()
{
	mEntityCharacterType    = EEntityCharacterTypes_P_WIND_GUST;
	mTypeName = "WIND GUST";
	
	mHitboxEdges			= HitboxEdges(EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL);
	mAreaEffectMovement     = 5;
	mLaunchDurationFrames   = 30;

	setUpAnimationPresets();

	mWidth = -1;
	mHeight = -1;
}

void PWindGustPlatformPreset::setUpAnimationPresets()
{
	if (DEMO == 0)
	{
		std::vector <std::string> vUpAnimationFileNames = { "blue.bmp" };
		mvUpAnimationPresets = { vUpAnimationFileNames };

		std::vector <std::string> vDownAnimationFileNames = { "blue.bmp" };
		mvDownAnimationPresets = { vDownAnimationFileNames };

		std::vector <std::string> vLeftAnimationFileNames = { "blue.bmp" };
		mvLeftAnimationPresets = { vLeftAnimationFileNames };

		std::vector <std::string> vRightAnimationFileNames = { "blue.bmp" };
		mvRightAnimationPresets = { vRightAnimationFileNames };

		const int imageOffsetX = 0;
		const int imageOffsetY = 0;
		const int frameRate = 10;
		const int mustFinish = true;

		std::vector <std::string> vUpAreaEffectFileNames = { "pink.bmp" };
		mvAreaEffectUpAnimationPresets = { AnimationPreset(EAnimationType_STATIONARY,	vUpAreaEffectFileNames,		imageOffsetX, imageOffsetY, frameRate, mustFinish) };

		std::vector <std::string> vDownAreaEffectFileNames = { "pink.bmp" };
		mvAreaEffectDownAnimationPresets = { AnimationPreset(EAnimationType_STATIONARY,	vDownAreaEffectFileNames,	imageOffsetX, imageOffsetY, frameRate, mustFinish) };

		std::vector <std::string> vLeftAreaEffectFileNames = { "pink.bmp" };
		mvAreaEffectLeftAnimationPresets = { AnimationPreset(EAnimationType_STATIONARY,	vLeftAreaEffectFileNames,	imageOffsetX, imageOffsetY, frameRate, mustFinish) };

		std::vector <std::string> vRightAreaEffectFileNames = { "pink.bmp" };
		mvAreaEffectRightAnimationPresets = { AnimationPreset(EAnimationType_STATIONARY,	vRightAreaEffectFileNames,	imageOffsetX, imageOffsetY, frameRate, mustFinish) };
	}
}