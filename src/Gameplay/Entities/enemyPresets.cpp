#include "enemyPresets.h"

EEnemyPreset::EEnemyPreset() : EntityPreset()
{
	mEntityClassType          = EEntityClassTypes_ENEMY;
	mEntityType               = EEntityType_NON_STATIC;
	
	mCharacterMode			  = ECharacterModes_MOVING;

	mCurDirection = EDirection_LEFT;
	mJumpDistance = 40;

	mSpreadEdges			  = false;
	mSpreadEdgesInterval      = 0;
	mImmuneToStatusEffects    = false;

	mUseMovementEffect = false;

	mShouldTrap = true;
}

//EARTH ENEMIES
//DRAGUAR BLOSSOM
ERatPreset::ERatPreset() : EEnemyPreset()
{
	mEntityCharacterType    = EEntityCharacterTypes_E_RAT;
	mTypeName				= "RAT";
	
	mvMovementCodes			= {EEntityMovements_WALK};
	mMovementPath           = EEntityMovementPath_HORIZONTAL_CAN_FALL;
	mMovementVect2			= Vect2(5, 5);
	
	mRideable               = false; 

	mHitboxEdges = HitboxEdges(EEntityEdgeType_CRUSHABLE, EEntityEdgeType_HAZARDOUS, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL);

	mWidth = 60;
	mHeight = 25;

	const int imageOffsetX = 0;
	const int imageOffsetY = 5;
	const int maxImageWidth       = 90;
	const int maxImageHeight      = 90;
	const int  runFrameRate		= 15;
	const bool runMustFinish		= false;
	const std::vector <std::string> vAnimationRunFileNames = { "EarthEnemies/DraguarBlossom/draguarBlossomAnimation01.bmp", "EarthEnemies/DraguarBlossom/draguarBlossomAnimation02.bmp",
																"EarthEnemies/DraguarBlossom/draguarBlossomAnimation03.bmp", "EarthEnemies/DraguarBlossom/draguarBlossomAnimation04.bmp",
																"EarthEnemies/DraguarBlossom/draguarBlossomAnimation05.bmp", "EarthEnemies/DraguarBlossom/draguarBlossomAnimation06.bmp",
																"EarthEnemies/DraguarBlossom/draguarBlossomAnimation07.bmp", "EarthEnemies/DraguarBlossom/draguarBlossomAnimation08.bmp",
																"EarthEnemies/DraguarBlossom/draguarBlossomAnimation09.bmp", "EarthEnemies/DraguarBlossom/draguarBlossomAnimation10.bmp",
																"EarthEnemies/DraguarBlossom/draguarBlossomAnimation11.bmp", "EarthEnemies/DraguarBlossom/draguarBlossomAnimation12.bmp"};
	mvAnimationPresets = { AnimationPreset(EAnimationType_RUN, vAnimationRunFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, runFrameRate, runMustFinish) };
}

//SEEDLING
EFastRatPreset::EFastRatPreset() : EEnemyPreset()
{
	mEntityCharacterType    = EEntityCharacterTypes_E_FAST_RAT;
	mTypeName				= "FAST RAT";
	
	mvMovementCodes			= { EEntityMovements_WALK };
	mMovementPath           = EEntityMovementPath_HORIZONTAL_CAN_FALL;
	mMovementVect2			= Vect2(6, 6);
	
	mRideable               = false;

	mHitboxEdges = HitboxEdges(EEntityEdgeType_CRUSHABLE, EEntityEdgeType_HAZARDOUS, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL);

	mWidth = 15;
	mHeight = 40;

	const int imageOffsetX = 0;
	const int imageOffsetY = 5;
	const int maxImageWidth       = 70;
	const int maxImageHeight      = 70;
	const int  runFrameRate		= 20;
	const bool runMustFinish		= false;
	const std::vector <std::string> vAnimationRunFileNames = { "EarthEnemies/Seedling/seedlingAnimation02.bmp", "EarthEnemies/Seedling/seedlingAnimation01.bmp",
																"EarthEnemies/Seedling/seedlingAnimation02.bmp", "EarthEnemies/Seedling/seedlingAnimation03.bmp",
																"EarthEnemies/Seedling/seedlingAnimation02.bmp", "EarthEnemies/Seedling/seedlingAnimation04.bmp"};
	mvAnimationPresets = { AnimationPreset(EAnimationType_RUN, vAnimationRunFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, runFrameRate, runMustFinish) };
}

//SHROOM VIPER
EBouncyRatPreset::EBouncyRatPreset() : EEnemyPreset()
{
	mEntityCharacterType    = EEntityCharacterTypes_E_BOUNCY_RAT;
	mTypeName = "BOUNCY RAT";

	mvMovementCodes			= { EEntityMovements_WALK };
	mMovementPath           = EEntityMovementPath_HORIZONTAL_CAN_FALL;
	mMovementVect2			= Vect2(4, 4);
	
	mRideable               = false;

	mHitboxEdges = HitboxEdges(EEntityEdgeType_BOUNCY, EEntityEdgeType_HAZARDOUS, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL);

	mWidth = 50;
	mHeight = 25;

	const int imageOffsetX = 0;
	const int imageOffsetY = 10;
	const int maxImageWidth  = 80;
	const int maxImageHeight = 80;

	const int  runFrameRate  = 15;
	const bool runMustFinish = false;
	const std::vector <std::string> vAnimationRunFileNames = { "EarthEnemies/ShroomViper/shroomViperAnimation01.bmp", "EarthEnemies/ShroomViper/shroomViperAnimation02.bmp",
																"EarthEnemies/ShroomViper/shroomViperAnimation04.bmp" };
	mvAnimationPresets = { AnimationPreset(EAnimationType_RUN, vAnimationRunFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, runFrameRate, runMustFinish) };
}

//FROCODILE
EFrogPreset::EFrogPreset() : EEnemyPreset()
{
	mEntityCharacterType    = EEntityCharacterTypes_E_FROG;
	mTypeName				= "FROG";
	
	mvMovementCodes			= { EEntityMovements_JUMP };
	mMovementPath           = EEntityMovementPath_HORIZONTAL_CAN_FALL;
	
	mMovementVect2			= Vect2(5, 3);
	mJumpDistance			= 60;
	
	mRideable               = false;

	mHitboxEdges = HitboxEdges(EEntityEdgeType_CRUSHABLE, EEntityEdgeType_HAZARDOUS, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL);

	mWidth					= 60;
	mHeight					= 35;

	const int imageOffsetX			= 0;
	const int imageOffsetY			= 10;
	const int maxImageWidth			= 100;
	const int maxImageHeight		= 100;
	const int  stationaryFrameRate	= 0;
	const bool stationaryMustFinish = false;
	const std::vector <std::string> vAnimationStationaryFileNames = { "EarthEnemies/Frocodile/frocodileAnimation01.bmp" };
	mvAnimationPresets.push_back(AnimationPreset(EAnimationType_STATIONARY, vAnimationStationaryFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, stationaryFrameRate, stationaryMustFinish));


	const int  jumpFrameRate = 10;
	const bool jumpMustFinish = false;
	const std::vector <std::string> vAnimationJumpFileNames = { "EarthEnemies/Frocodile/frocodileAnimation02.bmp", "EarthEnemies/Frocodile/frocodileAnimation03.bmp" };
	mvAnimationPresets.push_back(AnimationPreset(EAnimationType_JUMP, vAnimationJumpFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, jumpFrameRate, jumpMustFinish));

	const int  fallFrameRate = 10;
	const bool fallMustFinish = false;
	const std::vector <std::string> vAnimationFallFileNames = { "EarthEnemies/Frocodile/frocodileAnimation04.bmp", "EarthEnemies/Frocodile/frocodileAnimation05.bmp" };
	mvAnimationPresets.push_back(AnimationPreset(EAnimationType_FALL, vAnimationFallFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, fallFrameRate, fallMustFinish));
}

//FROG SHROOM
EBouncyFrogPreset::EBouncyFrogPreset() : EEnemyPreset()
{
	mEntityCharacterType    = EEntityCharacterTypes_E_BOUNCY_FROG;
	mTypeName				= "FROG";

	mvMovementCodes			= { EEntityMovements_JUMP };
	mMovementPath           = EEntityMovementPath_HORIZONTAL_CAN_FALL;
	
	mMovementVect2			= Vect2(5, 3);
	mJumpDistance			= 50;
	
	mRideable               = false;

	mHitboxEdges			= HitboxEdges(EEntityEdgeType_BOUNCY, EEntityEdgeType_HAZARDOUS, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL);
	
	mWidth					= 60;
	mHeight					= 35;

	const int imageOffsetX			= 0;
	const int imageOffsetY			= 10;
	const int maxImageWidth			= 100;
	const int maxImageHeight		= 100;

	const int  stationaryFrameRate = 0;
	const bool stationaryMustFinish = false;
	const std::vector <std::string> vAnimationStationaryFileNames = { "EarthEnemies/FrogShroom/frogShroomAnimation01.bmp" };
	mvAnimationPresets.push_back(AnimationPreset(EAnimationType_STATIONARY, vAnimationStationaryFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, stationaryFrameRate, stationaryMustFinish));


	const int  jumpFrameRate = 12;
	const bool jumpMustFinish = false;
	const std::vector <std::string> vAnimationJumpFileNames = { "EarthEnemies/FrogShroom/frogShroomAnimation02.bmp", "EarthEnemies/FrogShroom/frogShroomAnimation03.bmp" };
	mvAnimationPresets.push_back(AnimationPreset(EAnimationType_JUMP, vAnimationJumpFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, jumpFrameRate, jumpMustFinish));

	const int  fallFrameRate = 12;
	const bool fallMustFinish = false;
	const std::vector <std::string> vAnimationFallFileNames = { "EarthEnemies/FrogShroom/frogShroomAnimation04.bmp", "EarthEnemies/FrogShroom/frogShroomAnimation05.bmp" };
	mvAnimationPresets.push_back(AnimationPreset(EAnimationType_FALL, vAnimationFallFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, fallFrameRate, fallMustFinish));
}

//SPIDERIG
EHidingRatPreset::EHidingRatPreset() : EEnemyPreset()
{
	mEntityCharacterType    = EEntityCharacterTypes_E_HIDING_RAT;
	mTypeName				= "HIDING RAT";

	mvMovementCodes			= { EEntityMovements_WALK, EEntityMovements_NONE };
	mMovementPath           = EEntityMovementPath_HORIZONTAL_CAN_FALL;
	mMovementCodeInterval	= 100;

	mMovementVect2			= Vect2(8, 8);

	mRideable               = false;

	mHitboxEdges			= HitboxEdges(EEntityEdgeType_CRUSHABLE, EEntityEdgeType_HAZARDOUS, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL);
	
	mWidth					= 60;
	mHeight					= 25;

	const int imageOffsetX           = 0;
	const int imageOffsetY           = 5;
	const int maxImageWidth       = 90;
	const int maxImageHeight      = 90;

	const int  stationaryFrameRate = 0;
	const bool stationaryMustFinish = false;
	const std::vector <std::string> vAnimationStationaryFileNames = { "EarthEnemies/Spiderig/spiderigAnimation04.bmp" };
	mvAnimationPresets.push_back(AnimationPreset(EAnimationType_STATIONARY, vAnimationStationaryFileNames, maxImageWidth, maxImageHeight - 20, imageOffsetX, imageOffsetY, stationaryFrameRate, stationaryMustFinish));


	const int  runFrameRate = 15;
	const bool runMustFinish = false;
	const std::vector <std::string> vAnimationRunFileNames = { "EarthEnemies/Spiderig/spiderigAnimation01.bmp", "EarthEnemies/Spiderig/spiderigAnimation02.bmp","EarthEnemies/Spiderig/spiderigAnimation01.bmp",
																"EarthEnemies/Spiderig/spiderigAnimation03.bmp" };
	mvAnimationPresets.push_back(AnimationPreset(EAnimationType_RUN, vAnimationRunFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, runFrameRate, runMustFinish));
}


//FIRE ENEMIES
//FIRMUS
EFireRatPreset::EFireRatPreset() : EEnemyPreset()
{
	mEntityCharacterType    = EEntityCharacterTypes_E_FIRE_RAT;
	mvEntityCharacteristicTypes = { EEntityCharacteristicsTypes_FIRE_RESISTENT };
	mTypeName				= "FIRE RAT";
	
	mvMovementCodes			= {EEntityMovements_WALK};
	mMovementPath           = EEntityMovementPath_HORIZONTAL_CAN_FALL;
	mMovementVect2			= Vect2(5, 5);
	
	mRideable               = false;

	mHitboxEdges = HitboxEdges(EEntityEdgeType_BURNING, EEntityEdgeType_HAZARDOUS, EEntityEdgeType_BURNING, EEntityEdgeType_BURNING);

	mWidth					= 60;
	mHeight					= 35;

	const int imageOffsetX		= 0;
	const int imageOffsetY		= 5;
	const int maxImageWidth		= 90;
	const int maxImageHeight	= 90;
	const int  runFrameRate = 22;
	const bool runMustFinish = false;
	const std::vector <std::string> vAnimationRunFileNames = { "FireEnemies/Firmus/firmusAnimation01.bmp", "FireEnemies/Firmus/firmusAnimation02.bmp" };
	mvAnimationPresets = { AnimationPreset(EAnimationType_RUN, vAnimationRunFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, runFrameRate, runMustFinish) };
}

//FIERLINE
EFireBatVPreset::EFireBatVPreset() : EEnemyPreset()
{
	mEntityCharacterType    = EEntityCharacterTypes_E_FIRE_BAT_V;
	mvEntityCharacteristicTypes = { EEntityCharacteristicsTypes_FIRE_RESISTENT };
	mTypeName				= "FIRE BAT V";
	
	mvMovementCodes			= {EEntityMovements_FLY};
	mMovementPath           = EEntityMovementPath_VERTICAL;
	mMovementVect2			= Vect2(0, 4);
	
	mRideable               = false;

	mHitboxEdges = HitboxEdges(EEntityEdgeType_BURNING, EEntityEdgeType_BURNING, EEntityEdgeType_BURNING, EEntityEdgeType_BURNING);

	mWidth					= 50;
	mHeight					= 50;

	const int imageOffsetX		= 0;
	const int imageOffsetY		= 0;
	const int maxImageWidth		= 160;
	const int maxImageHeight	= 160;

	const int  flyFrameRate		= 15;
	const bool flyMustFinish	= false;
	const std::vector <std::string> vAnimationFlyFileNames = { "FireEnemies/Fierline/fierlineAnimation01.bmp", "FireEnemies/Fierline/fierlineAnimation02.bmp",
																"FireEnemies/Fierline/fierlineAnimation03.bmp", "FireEnemies/Fierline/fierlineAnimation04.bmp",
																"FireEnemies/Fierline/fierlineAnimation05.bmp", "FireEnemies/Fierline/fierlineAnimation04.bmp",
																"FireEnemies/Fierline/fierlineAnimation03.bmp", "FireEnemies/Fierline/fierlineAnimation02.bmp" };
	mvAnimationPresets = { AnimationPreset(EAnimationType_FLY, vAnimationFlyFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, flyFrameRate, flyMustFinish) };
}

//FIRIKIN
EFireFrogPreset::EFireFrogPreset() : EEnemyPreset()
{
	mEntityCharacterType    = EEntityCharacterTypes_E_FIRE_FROG;
	mvEntityCharacteristicTypes = { EEntityCharacteristicsTypes_FIRE_RESISTENT };
	mTypeName = "FIRE FROG";
	
	mvMovementCodes			= {EEntityMovements_JUMP, EEntityMovements_NONE};
	mMovementPath           = EEntityMovementPath_HORIZONTAL_CAN_FALL;
	mMovementCodeInterval	= 100;

	mMovementVect2			= Vect2(6, 3);
	mJumpDistance           = 30;
	
	mRideable               = false;
	
	mHitboxEdges = HitboxEdges(EEntityEdgeType_BURNING, EEntityEdgeType_HAZARDOUS, EEntityEdgeType_BURNING, EEntityEdgeType_BURNING);

	mWidth = 45;
	mHeight = 40;

	const int imageOffsetX = 0;
	const int imageOffsetY = 5;
	const int maxImageWidth       = 120;
	const int maxImageHeight      = 100;

	const int  stationaryFrameRate = 0;
	const bool stationaryMustFinish = false;
	const std::vector <std::string> vAnimationStationaryFileNames = { "FireEnemies/Firikin/firikinAnimation01.bmp" };
	mvAnimationPresets.push_back(AnimationPreset(EAnimationType_STATIONARY, vAnimationStationaryFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, stationaryFrameRate, stationaryMustFinish));


	const int  jumpFrameRate = 10;
	const bool jumpMustFinish = false;
	const std::vector <std::string> vAnimationJumpFileNames = { "FireEnemies/Firikin/firikinAnimation02.bmp", "FireEnemies/Firikin/firikinAnimation03.bmp" };
	mvAnimationPresets.push_back(AnimationPreset(EAnimationType_JUMP, vAnimationJumpFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, jumpFrameRate, jumpMustFinish));

	const int  fallFrameRate = 0;
	const bool fallMustFinish = false;
	const std::vector <std::string> vAnimationFallFileNames = { "FireEnemies/Firikin/firikinAnimation05.bmp" };
	mvAnimationPresets.push_back(AnimationPreset(EAnimationType_FALL, vAnimationFallFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, fallFrameRate, fallMustFinish));
}

//SCORPUS
ESnailPreset::ESnailPreset() : EEnemyPreset()
{
	mEntityCharacterType    = EEntityCharacterTypes_E_SNAIL;
	mvEntityCharacteristicTypes = { EEntityCharacteristicsTypes_CRUSH_RESISTENT, EEntityCharacteristicsTypes_SPIKE_RESISTENT, EEntityCharacteristicsTypes_FIRE_RESISTENT };
	mTypeName = "SNAIL";

	mvMovementCodes			= {EEntityMovements_WALK};
	mMovementPath           = EEntityMovementPath_HORIZONTAL_CAN_FALL;
	mMovementVect2			= Vect2(6, 5);
	
	mRideable               = true;
	
	mHitboxEdges = HitboxEdges(EEntityEdgeType_NEUTRAL, EEntityEdgeType_HAZARDOUS, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL);

	mWidth					= 60;
	mHeight					= 35;

	const int imageOffsetX		= 0;
	const int imageOffsetY		= 5;
	const int maxImageWidth		= 160;
	const int maxImageHeight	= 160;

	const int  runFrameRate		= 15;
	const bool runMustFinish		= false;
	const std::vector <std::string> vAnimationRunFileNames = { "FireEnemies/Scorpus/scorpusAnimation01.bmp", "FireEnemies/Scorpus/scorpusAnimation02.bmp", "FireEnemies/Scorpus/scorpusAnimation03.bmp" };
	mvAnimationPresets = { AnimationPreset(EAnimationType_RUN, vAnimationRunFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, runFrameRate, runMustFinish) };
}

//GEM BUG
ESpikeySnailPreset::ESpikeySnailPreset() : EEnemyPreset()
{
	mEntityCharacterType    = EEntityCharacterTypes_E_SPIKEY_SNAIL;
	mvEntityCharacteristicTypes = { EEntityCharacteristicsTypes_CRUSH_RESISTENT, EEntityCharacteristicsTypes_SPIKE_RESISTENT, EEntityCharacteristicsTypes_FIRE_RESISTENT };
	mTypeName = "SPIKEY SNAIL";

	mvMovementCodes			= {EEntityMovements_WALK};
	mMovementPath           = EEntityMovementPath_HORIZONTAL_CAN_FALL;
	mMovementVect2			= Vect2(5, 5);
	
	mRideable               = true;

	mHitboxEdges = HitboxEdges(EEntityEdgeType_SPIKEY, EEntityEdgeType_HAZARDOUS, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL);

	mWidth = 60;
	mHeight = 30;

	const int imageOffsetX = 0;
	const int imageOffsetY = 5;
	const int maxImageWidth       = 90;
	const int maxImageHeight      = 90;
	const int  runFrameRate		= 15;
	const bool runMustFinish		= false;
	const std::vector <std::string> vAnimationRunFileNames = { "FireEnemies/GemBug/gemBugAnimation01.bmp", "FireEnemies/GemBug/gemBugAnimation02.bmp", "FireEnemies/GemBug/gemBugAnimation03.bmp" };
	mvAnimationPresets = { AnimationPreset(EAnimationType_RUN, vAnimationRunFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, runFrameRate, runMustFinish) };
}

//GEM WALKER
ESpikeySnailChameleonPreset::ESpikeySnailChameleonPreset() : EEnemyPreset()
{
	mEntityCharacterType    = EEntityCharacterTypes_E_SPIKEY_SNAIL_CHAMELEON;
	mvEntityCharacteristicTypes = { EEntityCharacteristicsTypes_CRUSH_RESISTENT, EEntityCharacteristicsTypes_SPIKE_RESISTENT, EEntityCharacteristicsTypes_FIRE_RESISTENT };
	mTypeName				= "SPIKEY SNAIL CHAMELEON";

	mvStages				= { ECharacterModes_STATIC, ECharacterModes_MOVING };
	mCharacterMode			= mvStages[0];
	mvMovementCodes			= {EEntityMovements_WALK};
	mMovementPath           = EEntityMovementPath_HORIZONTAL_CAN_FALL;
	
	mMovementVect2			= Vect2(4, 5);
	
	mRideable               = true;

	mHitboxEdges			= HitboxEdges(EEntityEdgeType_SPIKEY, EEntityEdgeType_HAZARDOUS, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL);

	mWidth = 60;
	mHeight = 60;

	const int imageOffsetX = 0;
	const int imageOffsetY = 5;
	const int maxImageWidth       = 90;
	const int maxImageHeight      = 90;

	const int  stationaryFrameRate = 0;
	const bool stationaryMustFinish = false;
	const std::vector <std::string> vAnimationStationaryFileNames = { "FireEnemies/GemWalker/gemWalkerAnimation03.bmp" };
	mvAnimationPresets.push_back(AnimationPreset(EAnimationType_STATIONARY, vAnimationStationaryFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, stationaryFrameRate, stationaryMustFinish));


	const int  runFrameRate = 15;
	const bool runMustFinish = false;
	const std::vector <std::string> vAnimationRunFileNames = { "FireEnemies/GemWalker/gemWalkerAnimation01.bmp", "FireEnemies/GemWalker/gemWalkerAnimation02.bmp" };
	mvAnimationPresets.push_back(AnimationPreset(EAnimationType_RUN, vAnimationRunFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, runFrameRate, runMustFinish));

	const int  fallFrameRate = 15;
	const bool fallMustFinish = false;
	const std::vector <std::string> vAnimationFallFileNames = { "FireEnemies/GemWalker/gemWalkerAnimation02.bmp" };
	mvAnimationPresets.push_back(AnimationPreset(EAnimationType_FALL, vAnimationFallFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, fallFrameRate, fallMustFinish));
}



//WATER ENEMIES
//GLATA
EBatHPreset::EBatHPreset() : EEnemyPreset()
{
	mEntityCharacterType    = EEntityCharacterTypes_E_BAT_H;
	mvEntityCharacteristicTypes = { EEntityCharacteristicsTypes_ELECTRICITY_RESISTENT };
	mTypeName = "BAT H";

	mvMovementCodes			= {EEntityMovements_FLY};
	mMovementPath           = EEntityMovementPath_HORIZONTAL;
	mMovementVect2			= Vect2(4, 0);
	
	mRideable               = false;

	mHitboxEdges = HitboxEdges(EEntityEdgeType_CRUSHABLE, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL);

	mWidth					= 160;
	mHeight					= 30;
	
	const int imageOffsetX		= 0;
	const int imageOffsetY		= 0;
	const int maxImageWidth		= 200;
	const int maxImageHeight	= 130;
	const int  flyFrameRate		= 15;
	const bool flyMustFinish	= false;
	std::vector <std::string> vAnimationFlyFileNames = {"WaterEnemies/Glata/GlataAnimation01.bmp", "WaterEnemies/Glata/GlataAnimation02.bmp", "WaterEnemies/Glata/GlataAnimation03.bmp"};
	mvAnimationPresets = { AnimationPreset(EAnimationType_FLY, vAnimationFlyFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, flyFrameRate, flyMustFinish) };
}

//SERPHISH
EBatVPreset::EBatVPreset() : EEnemyPreset()
{
	mEntityCharacterType    = EEntityCharacterTypes_E_BAT_V;
	mvEntityCharacteristicTypes = { EEntityCharacteristicsTypes_ELECTRICITY_RESISTENT };
	mTypeName = "BAT V";
	
	mvMovementCodes			= {EEntityMovements_FLY};
	mMovementPath           = EEntityMovementPath_VERTICAL;
	mMovementVect2			= Vect2(0, 4);
	
	mRideable               = false;

	mHitboxEdges			= HitboxEdges(EEntityEdgeType_CRUSHABLE, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL);

	mWidth = 30;
	mHeight = 140;
	const int imageOffsetX = 0;
	const int imageOffsetY = 0;

	const int maxImageWidth       = 95;
	const int maxImageHeight      = 160;

	const int  flyFrameRate		= 15;
	const bool flyMustFinish		= false;
	const std::vector <std::string> vAnimationFlyFileNames = {"WaterEnemies/Serphish/SerphishAnimation01.bmp", "WaterEnemies/Serphish/SerphishAnimation02.bmp"};
	mvAnimationPresets = { AnimationPreset(EAnimationType_FLY, vAnimationFlyFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, flyFrameRate, flyMustFinish) };
}

//JELISH
EBatDPreset::EBatDPreset() : EEnemyPreset()
{
	mEntityCharacterType    = EEntityCharacterTypes_E_BAT_D;
	mvEntityCharacteristicTypes = { EEntityCharacteristicsTypes_ELECTRICITY_RESISTENT };
	mTypeName = "BAT H";

	mvMovementCodes			= {EEntityMovements_FLY};
	mMovementPath           = EEntityMovementPath_DIAGONAL;
	mMovementVect2			= Vect2(4, 4);
	
	mRideable               = false;

	mHitboxEdges = HitboxEdges(EEntityEdgeType_CRUSHABLE, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL);

	mWidth = 30;
	mHeight = 50;

	const int imageOffsetX		= 0;
	const int imageOffsetY		= 10;
	const int maxImageWidth		= 80;
	const int maxImageHeight	= 100;
	const int  flyFrameRate		= 15;
	const bool flyMustFinish	= false;
	const std::vector <std::string> vAnimationFlyFileNames = {"WaterEnemies/Jelish/JelishAnimation01.bmp", "WaterEnemies/Jelish/JelishAnimation02.bmp", "WaterEnemies/Jelish/JelishAnimation03.bmp"};
	mvAnimationPresets = { AnimationPreset(EAnimationType_FLY, vAnimationFlyFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, flyFrameRate, flyMustFinish) };
}

//SHELL BEAST
EHidingSnailPreset::EHidingSnailPreset() : EEnemyPreset()
{
	mEntityCharacterType    = EEntityCharacterTypes_E_HIDING_SNAIL;
	mvEntityCharacteristicTypes = { EEntityCharacteristicsTypes_CRUSH_RESISTENT, EEntityCharacteristicsTypes_ELECTRICITY_RESISTENT };
	mTypeName				= "HIDING SNAIL";

	mvMovementCodes			= {EEntityMovements_WALK, EEntityMovements_NONE };
	mMovementPath           = EEntityMovementPath_HORIZONTAL_CAN_FALL;
	mMovementCodeInterval	= 80;

	mMovementVect2			= Vect2(6, 5);
	
	mRideable               = true;

	mHitboxEdges = HitboxEdges(EEntityEdgeType_NEUTRAL, EEntityEdgeType_HAZARDOUS, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL);

	mWidth = 80;
	mHeight = 50;
	const int imageOffsetX = 0;
	const int imageOffsetY = 5;

	int maxImageWidth       = 110;
	int maxImageHeight      = 110;
	
	const int  stationaryFrameRate = 0;
	const bool stationaryMustFinish = false;
	const std::vector <std::string> vAnimationStationaryFileNames = { "WaterEnemies/ShellBeast/ShellBeastAnimation01.bmp" };
	mvAnimationPresets = { AnimationPreset(EAnimationType_STATIONARY, vAnimationStationaryFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, stationaryFrameRate, stationaryMustFinish) };

	maxImageWidth       = 180;
	maxImageHeight      = 170;

	int  runFrameRate = 15;
	bool runMustFinish = false;
	const std::vector <std::string> vAnimationRunFileNames = { "WaterEnemies/ShellBeast/ShellBeastAnimation02.bmp", "WaterEnemies/ShellBeast/ShellBeastAnimation03.bmp", "WaterEnemies/ShellBeast/ShellBeastAnimation04.bmp" };
	mvAnimationPresets = { AnimationPreset(EAnimationType_RUN, vAnimationRunFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, runFrameRate, runMustFinish) };
}

//SPINE SHELL
EGrabbingSnailPreset::EGrabbingSnailPreset() : EEnemyPreset()
{
	mEntityCharacterType    = EEntityCharacterTypes_E_GRABBING_SNAIL;
	mvEntityCharacteristicTypes = { EEntityCharacteristicsTypes_CRUSH_RESISTENT, EEntityCharacteristicsTypes_ELECTRICITY_RESISTENT };
	mTypeName				= "GRABBING SNAIL";

	mvMovementCodes			= {EEntityMovements_WALK};
	mMovementPath           = EEntityMovementPath_HORIZONTAL_CAN_FALL;
	mMovementVect2			= Vect2(3, 5);
	
	mRideable               = true;
	mHasAttachmentPoint		= true;
	mAttachmentPoint		= Vect2(35, 0);

	mHitboxEdges = HitboxEdges(EEntityEdgeType_NEUTRAL, EEntityEdgeType_HAZARDOUS, EEntityEdgeType_GRABBING, EEntityEdgeType_GRABBING);

	mWidth					= 90;
	mHeight					= 30;
	const int imageOffsetX	= 0;
	const int imageOffsetY	= 5;

	const int maxImageWidth		= 170;
	const int maxImageHeight	= 100;

	const int  runFrameRate = 12;
	const bool runMustFinish = false;
	const std::vector <std::string> vAnimationRunFileNames = { "WaterEnemies/SpineShell/SpineShellAnimation01.bmp", "WaterEnemies/SpineShell/SpineShellAnimation02.bmp",
																"WaterEnemies/SpineShell/SpineShellAnimation03.bmp", "WaterEnemies/SpineShell/SpineShellAnimation04.bmp" };
	mvAnimationPresets.push_back(AnimationPreset(EAnimationType_RUN, vAnimationRunFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, runFrameRate, runMustFinish));

	const int  grabbingFrameRate = 8;
	const bool grabbingMustFinish = true;
	const std::vector <std::string> vAnimationGrabbingFileNames = {	"WaterEnemies/SpineShell/SpineShellAnimation01.bmp", "WaterEnemies/SpineShell/SpineShellAnimation05.bmp",
																	"WaterEnemies/SpineShell/SpineShellAnimation06.bmp", "WaterEnemies/SpineShell/SpineShellAnimation07.bmp" };
	mvAnimationPresets.push_back(AnimationPreset(EAnimationType_GRABBING, vAnimationGrabbingFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, grabbingFrameRate, grabbingMustFinish));
}


//AIR ENEMIES
//MOTHA
EWalkingFrogPreset::EWalkingFrogPreset() : EEnemyPreset()
{
	mEntityCharacterType    = EEntityCharacterTypes_E_WALKING_FROG;
	mTypeName				= "WALKING FROG";
	
	mvMovementCodes		    = { EEntityMovements_WALK, EEntityMovements_JUMP };
	mMovementPath           = EEntityMovementPath_HORIZONTAL_CAN_FALL;
	mMovementCodeInterval   = 80;
	
	mMovementVect2			= Vect2(4, 4);
	mJumpDistance			= 60;
	
	mRideable               = false;

	mHitboxEdges			= HitboxEdges(EEntityEdgeType_CRUSHABLE, EEntityEdgeType_HAZARDOUS, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL);
	
	mWidth					= 30;
	mHeight					= 20;
	const int imageOffsetX	= 0;
	const int imageOffsetY	= 10;

	const int maxImageWidth		= 60;
	const int maxImageHeight	= 60;

	const int  stationaryFrameRate = 0;
	const bool stationaryMustFinish = false;
	const std::vector <std::string> vAnimationStationaryFileNames = { "AirEnemies/Motha/mothaAnimation01.bmp" };
	mvAnimationPresets.push_back(AnimationPreset(EAnimationType_STATIONARY, vAnimationStationaryFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, stationaryFrameRate, stationaryMustFinish));

	const int  walkFrameRate = 10;
	const bool walkMustFinish = false;
	const std::vector <std::string> vAnimationWalkFileNames = { "AirEnemies/Motha/mothaAnimation01.bmp", "AirEnemies/Motha/mothaAnimation02.bmp", "AirEnemies/Motha/mothaAnimation03.bmp" };
	mvAnimationPresets.push_back(AnimationPreset(EAnimationType_RUN, vAnimationWalkFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, walkFrameRate, walkMustFinish));


	const int  jumpFrameRate = 10;
	const bool jumpMustFinish = false;
	const std::vector <std::string> vAnimationJumpFileNames = { "AirEnemies/Motha/mothaAnimation05.bmp", "AirEnemies/Motha/mothaAnimation06.bmp" };
	mvAnimationPresets.push_back(AnimationPreset(EAnimationType_JUMP, vAnimationJumpFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, jumpFrameRate, jumpMustFinish));

	const int  fallFrameRate = 10;
	const bool fallMustFinish = false;
	const std::vector <std::string> vAnimationFallFileNames = { "AirEnemies/Motha/mothaAnimation08.bmp", "AirEnemies/Motha/mothaAnimation09.bmp" };
	mvAnimationPresets.push_back(AnimationPreset(EAnimationType_FALL, vAnimationFallFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, fallFrameRate, fallMustFinish));
}

//SWOOPER
ESlowBatHPreset::ESlowBatHPreset() : EEnemyPreset()
{
	mEntityCharacterType    = EEntityCharacterTypes_E_BAT_H;
	mvEntityCharacteristicTypes = { EEntityCharacteristicsTypes_ELECTRICITY_RESISTENT };
	mTypeName				= "SLOW BAT H";

	mvMovementCodes			= {EEntityMovements_FLY};
	mMovementPath           = EEntityMovementPath_HORIZONTAL;
	mMovementVect2			= Vect2(2, 0);
	
	mRideable               = false;

	mHitboxEdges			= HitboxEdges(EEntityEdgeType_CRUSHABLE, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL);
	
	mWidth = 80;
	mHeight = 20;
	const int mImageOffsetX = 0;
	const int mImageOffsetY = 0;
	const int maxImageWidth       = 180;
	const int maxImageHeight      = 180;
	const int  flyFrameRate		= 8;
	const bool flyMustFinish		= false;
	const std::vector <std::string> vAnimationFlyFileNames = {	"AirEnemies/Swooper/SwooperAnimation01.bmp", "AirEnemies/Swooper/SwooperAnimation02.bmp", "AirEnemies/Swooper/SwooperAnimation03.bmp",
																"AirEnemies/Swooper/SwooperAnimation04.bmp", "AirEnemies/Swooper/SwooperAnimation05.bmp", "AirEnemies/Swooper/SwooperAnimation06.bmp",
																"AirEnemies/Swooper/SwooperAnimation07.bmp", "AirEnemies/Swooper/SwooperAnimation08.bmp", "AirEnemies/Swooper/SwooperAnimation09.bmp",
																"AirEnemies/Swooper/SwooperAnimation10.bmp", "AirEnemies/Swooper/SwooperAnimation11.bmp", "AirEnemies/Swooper/SwooperAnimation12.bmp",
																"AirEnemies/Swooper/SwooperAnimation13.bmp", "AirEnemies/Swooper/SwooperAnimation12.bmp", "AirEnemies/Swooper/SwooperAnimation11.bmp",
																"AirEnemies/Swooper/SwooperAnimation10.bmp", "AirEnemies/Swooper/SwooperAnimation09.bmp", "AirEnemies/Swooper/SwooperAnimation08.bmp",
																"AirEnemies/Swooper/SwooperAnimation07.bmp", "AirEnemies/Swooper/SwooperAnimation06.bmp", "AirEnemies/Swooper/SwooperAnimation05.bmp",
																"AirEnemies/Swooper/SwooperAnimation04.bmp", "AirEnemies/Swooper/SwooperAnimation03.bmp", "AirEnemies/Swooper/SwooperAnimation02.bmp"};
	mvAnimationPresets = { AnimationPreset(EAnimationType_FLY, vAnimationFlyFileNames, maxImageWidth, maxImageHeight, mImageOffsetX, mImageOffsetY, flyFrameRate, flyMustFinish) };
}

//FELIGA
EProjectileBatVPreset::EProjectileBatVPreset() : EEnemyPreset()
{
	mEntityCharacterType    = EEntityCharacterTypes_E_BAT_V;
	mvEntityCharacteristicTypes = { EEntityCharacteristicsTypes_ELECTRICITY_RESISTENT };
	mTypeName				= "PROJECTILE BAT V";
	
	mvMovementCodes			= {EEntityMovements_FLY};
	mMovementPath           = EEntityMovementPath_VERTICAL;
	mMovementVect2			= Vect2(0, 4);
	
	mRideable               = false;
	mProjectilePath         = EEntityMovementPath_HORIZONTAL;
	mProjectileInterval     = 90;

	mHitboxEdges = HitboxEdges(EEntityEdgeType_CRUSHABLE, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL);

	mWidth = 45;
	mHeight = 70;
	const int imageOffsetX		= 0;
	const int imageOffsetY		= 0;
	const int maxImageWidth		= 70;
	const int maxImageHeight    = 250;
	const int  flyFrameRate		= 15;
	const bool flyMustFinish	= false;
	const std::vector <std::string> vAnimationFlyFileNames = {"AirEnemies/Feliga/FeligaAnimation01.bmp", "AirEnemies/Feliga/FeligaAnimation02.bmp", "AirEnemies/Feliga/FeligaAnimation03.bmp"};
	mvAnimationPresets.push_back(AnimationPreset(EAnimationType_FLY, vAnimationFlyFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, flyFrameRate, flyMustFinish));

	const int  projectileFrameRate  = 15;
	const bool projectileMustFinish = true;
	const  std::vector <std::string> vAnimationProjectileFileNames = {"AirEnemies/Feliga/FeligaAnimation04.bmp"};
	mvAnimationPresets.push_back(AnimationPreset(EAnimationType_SHOOTING_PROJECTILE, vAnimationProjectileFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, projectileFrameRate, projectileMustFinish));
}