#include "collectiblePresets.h"

CCollectiblePreset::CCollectiblePreset() : EntityPreset()
{
	mEntityClassType		= EEntityClassTypes_COLLECTIBLE;
	mEntityCharacterType	= EEntityCharacterTypes_C_ENTITY;
	mEntityType				= EEntityType_STATIC;
	mTypeName				= "COLLECTIBLE";

	mCharacterMode  = ECharacterModes_STATIC;
	mvMovementCodes  = { EEntityMovements_NONE };
	mMovementPath	= EEntityMovementPath_NONE;

	mCurDirection = EDirection_LEFT;

	mHitboxEdges = HitboxEdges(EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL, EEntityEdgeType_NEUTRAL);

	mWidth	= -1;
	mHeight = -1;
}

CKeyPreset::CKeyPreset() : CCollectiblePreset()
{
	mEntityCharacterType	= EEntityCharacterTypes_C_KEY;
	mTypeName				= "KEY";
	
	mWidth	= 40;
	mHeight = 40;

	const int maxImageWidth  = 50;
	const int maxImageHeight = 50;

	const int imageOffsetX = 0;
	const int imageOffsetY = 0;

	const int  stationaryFrameRate = 0;
	const bool stationaryMustFinish = false;
	const std::vector <std::string> vAnimationStationaryFileNames = { "Collectibles/key.bmp" };
	mvAnimationPresets.push_back(AnimationPreset(EAnimationType_STATIONARY, vAnimationStationaryFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, stationaryFrameRate, stationaryMustFinish));
}

CSavePointPreset::CSavePointPreset() : CCollectiblePreset()
{
	mEntityCharacterType	= EEntityCharacterTypes_C_SAVE_POINT;
	mTypeName				= "SAVE POINT";
	
	mWidth = 40;
	mHeight = 40;

	const int maxImageWidth  = 60;
	const int maxImageHeight = 60;

	const int imageOffsetX = 0;
	const int imageOffsetY = 0;

	const int  stationaryFrameRate = 0;
	const bool stationaryMustFinish = false;
	const std::vector <std::string> animationStationaryFileNames = { "Collectibles/savePoint.bmp" };
	mvAnimationPresets.push_back(AnimationPreset(EAnimationType_STATIONARY, animationStationaryFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, stationaryFrameRate, stationaryMustFinish));
}

CLotusCollectiblePreset::CLotusCollectiblePreset() : CCollectiblePreset()
{
	mEntityCharacterType = EEntityCharacterTypes_C_LOTUS_COLLECTIBLE;
	mTypeName = "LOTUS COLLECTIBLE";
	
	mWidth = 30;
	mHeight = 30;

	const int maxImageWidth  = 40;
	const int maxImageHeight = 40;

	const int imageOffsetX = 0;
	const int imageOffsetY = 0;

	const int  stationaryFrameRate = 0;
	const bool stationaryMustFinish = false;
	const std::vector <std::string> animationStationaryFileNames = { "Collectibles/lotusFlower.bmp" };
	mvAnimationPresets.push_back(AnimationPreset(EAnimationType_STATIONARY, animationStationaryFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, stationaryFrameRate, stationaryMustFinish));
}


CEndOfLevelPreset::CEndOfLevelPreset(const bool vertical) : CCollectiblePreset()
{
	mEntityCharacterType	= EEntityCharacterTypes_C_END_OF_LEVEL;
	mTypeName				= "END OF LEVEL";
	
	mWidth = 40;
	mHeight = 40;

	const int imageLongDim = 90;
	const int imageShortDim = 60;

	const int imageOffsetX = 0;
	const int imageOffsetY = 10;

	const int  stationaryFrameRate = 0;
	const bool stationaryMustFinish = false;
	if (vertical)
	{
		std::vector <std::string> animationVFileNames = { "Collectibles/portalV.bmp" };
		mvAnimationPresets.push_back(AnimationPreset(EAnimationType_STATIONARY, animationVFileNames, imageShortDim, imageLongDim, imageOffsetX, imageOffsetY, stationaryFrameRate, stationaryMustFinish));

	}
	else // horizontal
	{
		std::vector <std::string> animationHFileNames = { "Collectibles/portalH.bmp" };
		mvAnimationPresets.push_back(AnimationPreset(EAnimationType_STATIONARY, animationHFileNames, imageLongDim, imageShortDim, imageOffsetX, imageOffsetY, stationaryFrameRate, stationaryMustFinish));
	}
}


CMiniGameLevelPreset::CMiniGameLevelPreset(const EEntityCharacterTypes enemyType, const LevelData givenNextLevelData) : CCollectiblePreset(), nextLevelData(givenNextLevelData)
{
	mEntityCharacterType = EEntityCharacterTypes_C_MINI_GAME_LEVEL;
	mTypeName = "MINI GAME LEVEL";
	
	mWidth = 40;
	mHeight = 40;

	setUpAnimationPresets(enemyType);
}

void CMiniGameLevelPreset::setUpAnimationPresets(const EEntityCharacterTypes enemyType)
{
	int maxImageWidth = 130;
	int maxImageHeight = 130;
	
	int imageOffsetX = 0;
	int imageOffsetY = 10;

	const int  frameRate = 14;
	const bool mustFinish = false;

	std::vector <std::string> animationRunFileNames;
	switch (enemyType)
	{
	case EEntityCharacterTypes_E_RAT:
	default:
		mWidth	= 80;
		mHeight = 50;
		maxImageWidth	= 90;
		maxImageHeight	= 90;
		animationRunFileNames = {	"EarthEnemies/DraguarBlossom/draguarBlossomAnimationGhost01.bmp",  "EarthEnemies/DraguarBlossom/draguarBlossomAnimationGhost02.bmp",
									"EarthEnemies/DraguarBlossom/draguarBlossomAnimationGhost03.bmp",  "EarthEnemies/DraguarBlossom/draguarBlossomAnimationGhost04.bmp",
									"EarthEnemies/DraguarBlossom/draguarBlossomAnimationGhost05.bmp",  "EarthEnemies/DraguarBlossom/draguarBlossomAnimationGhost06.bmp",
									"EarthEnemies/DraguarBlossom/draguarBlossomAnimationGhost07.bmp",  "EarthEnemies/DraguarBlossom/draguarBlossomAnimationGhost08.bmp",
									"EarthEnemies/DraguarBlossom/draguarBlossomAnimationGhost09.bmp",  "EarthEnemies/DraguarBlossom/draguarBlossomAnimationGhost10.bmp",
									"EarthEnemies/DraguarBlossom/draguarBlossomAnimationGhost11.bmp",  "EarthEnemies/DraguarBlossom/draguarBlossomAnimationGhost12.bmp"};
		break;
	}
	mvAnimationPresets.push_back(AnimationPreset(EAnimationType_RUN, animationRunFileNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, frameRate, mustFinish));
}