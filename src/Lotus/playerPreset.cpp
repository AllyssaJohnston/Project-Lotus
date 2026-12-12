#include "playerPreset.h"

CPlayerPreset::CPlayerPreset() : EntityPreset()
{
	mEntityType             = EEntityType_NON_STATIC;
	mTypeName				= "PLAYER";
	
	mCharacterMode			= ECharacterModes_MOVING;
	mvMovementCodes			= { EEntityMovements_INPUT };
	mMovementPath           = EEntityMovementPath_HORIZONTAL_CAN_FALL;

	mInputDriven			= true;

	mCurDirection			= EDirection_LEFT;
	mMovementVect2			= Vect2(8, 5);
	mJumpDistance		    = 75;

	mHitboxEdges			= HitboxEdges(EEntityEdgeType_NEUTRAL, EEntityEdgeType_HAZARDOUS, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL);
	mSpreadEdges			= false;
	mSpreadEdgesInterval    = 0;
	mImmuneToStatusEffects  = false;

	mWidth = 30;
	mHeight = 70;
	const int imageOffsetX		= 0;
	const int imageOffsetY		= 0;
	const int maxImageWidth       = 125;
	const int maxImageHeight      = 100;

	const int  standardStandFrameRate		= 7;
	const bool standardStandMustFinish		= false;
	const std::vector <std::string> vStandardAnimationStandFileNames	= { "Lotus/LotusStanding.bmp" };
	const std::vector <std::string> vBWAnimationStandFileNames			= { "Lotus/LotusStandingBW.bmp" };
	const std::vector <std::vector<std::string>> vvStandOutfits = { vStandardAnimationStandFileNames, vBWAnimationStandFileNames };
	mvAnimationPresets.push_back(AnimationPreset(EAnimationType_STATIONARY, vvStandOutfits, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, standardStandFrameRate, standardStandMustFinish));


	const int  standardRunFrameRate = 7;
	const bool standardRunMustFinish = false;
	const std::vector <std::string> vStandardAnimationRunFileNames	= { "Lotus/LotusWalk.bmp" };
	const std::vector <std::string> vBWAnimationRunFileNames		= { "Lotus/LotusWalkBW.bmp" };
	const std::vector <std::vector<std::string>> vvRunOutfits = { vStandardAnimationRunFileNames, vBWAnimationRunFileNames };
	mvAnimationPresets.push_back(AnimationPreset(EAnimationType_RUN, vvRunOutfits,  maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, standardRunFrameRate, standardRunMustFinish));


	const int  standardJumpFrameRate = 12;
	const bool standardJumpMustFinish = false;
	const std::vector <std::string> vStandardAnimationJumpFileNames	= { "Lotus/LotusJump.bmp" };
	const std::vector <std::string> vBWAnimationJumpFileNames		= { "Lotus/LotusJumpBW.bmp" };
	const std::vector <std::vector<std::string>> vvJumpOutfits = { vStandardAnimationJumpFileNames, vBWAnimationJumpFileNames };
	mvAnimationPresets.push_back(AnimationPreset(EAnimationType_JUMP, vvJumpOutfits, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, standardJumpFrameRate, standardJumpMustFinish));


	const int  standardFallFrameRate = 12;
	const bool standardFallMustFinish = false;
	const std::vector <std::string> vStandardAnimationFallFileNames	= { "Lotus/LotusFall.bmp" };
	const std::vector <std::string> vBWAnimationFallFileNames		= { "Lotus/LotusFallBW.bmp" };
	const std::vector <std::vector<std::string>> vvFallOutfits = { vStandardAnimationFallFileNames, vBWAnimationFallFileNames };
	mvAnimationPresets.push_back(AnimationPreset(EAnimationType_FALL, vvFallOutfits, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, standardFallFrameRate, standardFallMustFinish));


	const int  standardWallGripFrameRate = 7;
	const bool standardWallGripMustFinish = false;
	const std::vector <std::string> vStandardAnimationWallGripFileNames	= { "Lotus/LotusWallGrip.bmp" };
	const std::vector <std::string> vBWAnimationWallGripFileNames		= { "Lotus/LotusWallGripBW.bmp" };
	const std::vector <std::vector<std::string>> vvWallGripOutfits = { vStandardAnimationWallGripFileNames, vBWAnimationWallGripFileNames };
	mvAnimationPresets.push_back(AnimationPreset(EAnimationType_WALL_GRIP, vvWallGripOutfits, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, standardWallGripFrameRate, standardWallGripMustFinish));
}