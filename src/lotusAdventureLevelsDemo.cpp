#include "lotusAdventureLevelsDemo.h"

void createNames(Level* pCurLevel)
{
	for (int count = 0; count < pCurLevel->mvpPlatforms.size(); count++)
	{
		pCurLevel->mvpPlatforms[count]->mName = pCurLevel->mvpPlatforms[count]->mTypeName + " " + std::to_string(count);
	}
	for (int count = 0; count < pCurLevel->mvpAllNonStaticPlatforms.size(); count++)
	{
		pCurLevel->mvpAllNonStaticPlatforms[count]->mName = pCurLevel->mvpAllNonStaticPlatforms[count]->mTypeName + " " + std::to_string(count);
	}
	for (int count = 0; count < pCurLevel->mvpAllEnemies.size(); count++)
	{
		pCurLevel->mvpAllEnemies[count]->mName = pCurLevel->mvpAllEnemies[count]->mTypeName + " " + std::to_string(count);
	}
	for (int count = 0; count < pCurLevel->mvpAllCollectibles.size(); count++)
	{
		pCurLevel->mvpAllCollectibles[count]->mName = pCurLevel->mvpAllCollectibles[count]->mTypeName + " " + std::to_string(count);
	}
}

void createMiniGameNames(MiniGameStage* pCurStage)
{
	std::map<ECombatCharacterSpecies, int> numOfType;
	for (int count = 0; count < pCurStage->mCombatManager.getAllCharacters().size(); count++)
	{
		CombatCharacter& character = *pCurStage->mCombatManager.getFromAllCharacters(count);
		if (character.mType == ECombatCharacterType_PLAYER)
		{
			continue;
		}
		numOfType[character.mSpecies]++;
		character.mName = character.mName + " " + std::to_string(numOfType[character.mSpecies]);
	}
}

#if DEMO != 0
void createLevels(WorldData& worldData, MiniGameWorldData& mgWorldData, ScreenObject& screen) 
{
	createDemoLevels(worldData, mgWorldData, screen);

	for (World* pWorld : worldData.mvpWorlds)
	{
		for (Level* pLevel : pWorld->mvpLevels)
		{
			pLevel->setUp(screen.mpRenderer);
			createNames(pLevel);
		}
	}

	for (MiniGameWorld* pWorld : mgWorldData.mvpMiniGameWorlds)
	{
		for (MiniGameLevel* pLevel : pWorld->mvpLevels)
		{
			for (MiniGameStage* pStage : pLevel->mvpStages)
			{
				createMiniGameNames(pStage);
			}
		}
	}
}
#endif

void createDemoLevels(WorldData& worldData, MiniGameWorldData& mgWorldData, ScreenObject& screen)
{
	// MAIN GAME
	int curWorldNumber;
	int curLevelNumber;
	Vect2 playerStartingPosition;
	World* pCurWorld;
	Level* pCurLevel;

	// No functionality at this point - used to create if statements so that I can collapse level building code
	bool build = true;

	// WORLD 0 EARTH
	curWorldNumber = 0;
	worldData.mpWorlds.push_back(new World(curWorldNumber));
	pCurWorld = worldData.mpWorlds[curWorldNumber];

	// EARTH PLATFORMS
	const static	PStandardPreset		preset			    = PStandardPreset(curWorldNumber);
	const static	PSolidPreset		solidPreset			= PSolidPreset(curWorldNumber);
	const static	PBouncyPreset		bouncyPreset;
	const static	PWallJumpablePreset	wallJumpablePreset;
	const static	PCratePreset		cratePreset;
	const static	PGatePreset			gatePreset		    = PGatePreset(curWorldNumber);
	const static	PTargetGatePreset	targetGatePreset    = PTargetGatePreset(curWorldNumber);
	const static	PTargetPreset		targetPreset		= PTargetPreset(curWorldNumber);
	const static	PSpikePreset		spikePreset;
	const static	PLavaPreset			lavaPreset;

	// EARTH ENEMIES
	const static ERatPreset				ratPreset;
	const static EFastRatPreset			fastRatPreset;
	const static EBouncyRatPreset		bouncyRatPreset;
	const static EHidingRatPreset		hidingRatPreset;
	const static EFrogPreset			frogPreset;
	const static EBouncyFrogPreset		bouncyFrogPreset;

	// COLLECTIBLES
	const static CKeyPreset				keyPreset;
	const static CEndOfLevelPreset		endOfLevelPresetH = CEndOfLevelPreset(false);
	const static CEndOfLevelPreset		endOfLevelPresetV = CEndOfLevelPreset(true);

	// LEVEL INFO
	const bool doubleJumpAllowed				= false;
	bool throwProjectileAllowed					= false;
	const bool throwDownwardProjectileAllowed	= false;
	const bool slashAllowed						= false;
	const bool mustKillAllEnemies				= false;
	LevelInfo levelInfo =  LevelInfo(doubleJumpAllowed, throwProjectileAllowed, throwDownwardProjectileAllowed, slashAllowed, mustKillAllEnemies);

	int levelBlockX = 0;
	int levelBlockY = 0;



	// MINI GAME
	const static LotusCombatPreset		mgLotusPreset		= LotusCombatPreset();
	const static EzraCombatPreset		mgEzraPreset		= EzraCombatPreset();
	const static RatCombatPreset		mgRatPreset			= RatCombatPreset();
	const static BouncyRatCombatPreset	mgBouncyRatPreset	= BouncyRatCombatPreset();
	const static FrogCombatPreset		mgFrogPreset		= FrogCombatPreset();
	const static BouncyFrogCombatPreset	mgBouncyFrogPreset	= BouncyFrogCombatPreset();
	const static HidingRatCombatPreset	mgHidingRatPreset	= HidingRatCombatPreset();
	const static FastRatCombatPreset	mgFastRatPreset		= FastRatCombatPreset();

	const static ImpassableTilePreset mgImpassiblePreset = ImpassableTilePreset();


	int mgWorldNumber = 0;
	int mgLevelNumber = 0;
	int mgStageNumber = 0;

	MiniGameWorld*	pMGCurWorld		= nullptr;
	MiniGameLevel*	pMGCurLevel		= nullptr;
	MiniGameStage*	pMGCurStage		= nullptr;
	CombatManager*	pCombatManager	= nullptr;
	Grid*			pGrid			= nullptr;

	// MG WORLD 0
	mgWorldData.mvpMiniGameWorlds.push_back(new MiniGameWorld(mgWorldNumber));
	pMGCurWorld = mgWorldData.mvpMiniGameWorlds[mgWorldNumber];

	
	// LEVEL 0
	if (build) 
	{
		curLevelNumber = 0;
		playerStartingPosition = Vect2(100, 1100);
		worldData.mpWorlds[curWorldNumber]->mvpLevels.push_back(new Level(curLevelNumber, playerStartingPosition, levelInfo, LevelData(curWorldNumber, curLevelNumber + 1)));
		pCurLevel = worldData.mpWorlds[curWorldNumber]->mvpLevels[curLevelNumber];
		pCurLevel->mArtFileName = "EarthWorld/earthWorldLevel0Background.bmp";


		//LEVEL BLOCK - JUMPING
		levelBlockX = 0;
		levelBlockY = 825;

		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2(0,    25,    25,   800,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2(0,    1050,  800,  825,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2(1050, 1975,  800,  825,  levelBlockX, levelBlockY), spikePreset				));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2(1975, 4000,  800,  825,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2(0,    3975,  0,    25,   levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2(3975, 4150,  0,    25,   levelBlockX, levelBlockY), solidPreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2(3975, 4000,  25,   700,  levelBlockX, levelBlockY), wallJumpablePreset			));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2(4125, 4150,  200,  1625, levelBlockX, levelBlockY), wallJumpablePreset 	    ));
		pCurLevel->mvpPlatforms.push_back(new Gate(			  CoordsX1X2Y1Y2(4125, 4150,  25,   200,  levelBlockX, levelBlockY), gatePreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2(25,   275,   500,  525,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2(100,  300,   325,  350,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2(200,  475,   650,  675,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2(550,  700,   575,  600,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2(800,  950,   575,  600,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2(1100, 1200,  575,  600,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2(1500, 1650,  575,  600,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2(2050, 2175,  575,  600,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2(2200, 2375,  675,  700,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2(2350, 2375,  475,  800,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2(2225, 2500,  450,  475,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2(2575, 2700,  550,  575,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2(2425, 2550,  675,  700,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2(2575, 2800,  325,  350,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2(3300, 3500,  450,  475,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(3350, 3375,  475,  800,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2(3575, 3700,  550,  575,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2(3425, 3525,  675,  700,  levelBlockX, levelBlockY), preset 					));

		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(Vect2(3800 + levelBlockX, 700 + levelBlockY)));


		//LEVEL BLOCK - CRATES and SPIKES
		levelBlockX = 1800;
		levelBlockY = 1650;

		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,    400,   800,  825,  levelBlockX, levelBlockY), preset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(400,  1725,  800,  825,  levelBlockX, levelBlockY), solidPreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1725, 1850,  810,  825,  levelBlockX, levelBlockY), spikePreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1850, 2350,  800,  825,  levelBlockX, levelBlockY), preset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,    25,    0,    800,  levelBlockX, levelBlockY), preset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2175, 2200,  0,    625,  levelBlockX, levelBlockY), wallJumpablePreset	));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(2175, 2250,  725,  800,  levelBlockX, levelBlockY), cratePreset		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1900, 1925,  600,  800,  levelBlockX, levelBlockY), preset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1800, 2025,  575,  600,  levelBlockX, levelBlockY), preset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1500, 1750,  475,  500,  levelBlockX, levelBlockY), preset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(950,  1425,  425,  450,  levelBlockX, levelBlockY), preset 			));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(575,  675,   325,  425,  levelBlockX, levelBlockY), cratePreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(550,  800,   425,  450,  levelBlockX, levelBlockY), preset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(200,  450,   550,  575,  levelBlockX, levelBlockY), preset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(475,  750,   675,  700,  levelBlockX, levelBlockY), preset 			));

		pCurLevel->mvpAllCollectibles.push_back(new Collectible(Vect2(100 + levelBlockX, 350 + levelBlockY), keyPreset));


		//LEVEL BLOCK - CRATES
		levelBlockX = 3500;
		levelBlockY = 0;

		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,      2300,  0,    25,   levelBlockX, levelBlockY), solidPreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(650,    2300,  1025, 1050, levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,        25,  0,    825,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1300,   1525,  875,  900,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1125,   1225,  750,  775,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1275,   1750,  625,  650,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1800,   2200,  725,  750,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2025,   2050,  200,  600,  levelBlockX, levelBlockY), wallJumpablePreset		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2175,   2200,  25,   725,  levelBlockX, levelBlockY), wallJumpablePreset		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1400,   1425,  100,  275,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1025,   2025,  275,  300,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(325,    1225,  425,  450,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1225,   1250,  375,  450,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(1800,   1875,  200,  275,  levelBlockX, levelBlockY), cratePreset 				));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(1200,   1275,  200,  275,  levelBlockX, levelBlockY), cratePreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2275,   2300,  875, 1025,  levelBlockX, levelBlockY), preset 					));

		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(Vect2(1900 + levelBlockX, 950 + levelBlockY)));


		//LEVEL BLOCK - SPIKES
		levelBlockX = 5800;
		levelBlockY = 0;

		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2(   0, 625,     0,   25, levelBlockX, levelBlockY), solidPreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2( -25,  75,   850,  875, levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2(  50,  75,   300,  850, levelBlockX, levelBlockY), wallJumpablePreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2(  75, 100,   300, 1725, levelBlockX, levelBlockY), lavaPreset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2(   0, 200,   275,  300, levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2( 250, 400,   200,  225, levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2( 450, 600,   400,  425, levelBlockX, levelBlockY), lavaPreset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2( 250, 400,   700,  725, levelBlockX, levelBlockY), lavaPreset					));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2( 450, 600,   900,  925, levelBlockX, levelBlockY), lavaPreset					));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2( 150, 300,  1100, 1125, levelBlockX, levelBlockY), lavaPreset					));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2( 350, 600,  1400, 1425, levelBlockX, levelBlockY), lavaPreset					));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2( 100, 275,  1700, 1725, levelBlockX, levelBlockY), lavaPreset					));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2( 600, 625,     0, 1725, levelBlockX, levelBlockY), lavaPreset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2( 600, 625,  1725, 2000, levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2(-800, 625,  2000, 2025, levelBlockX, levelBlockY), preset 						));



		//LEVEL BLOCK - Sword
		levelBlockX = 4150;
		levelBlockY = 1050;

		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2(0,    1650,  0,    25,    levelBlockX, levelBlockY), solidPreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2(0,    600,   950,  975,   levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2(1500, 1525,  975,  1425,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2(650,  800,   1075, 1100,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2(400,  425,   1150, 1200,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2(300,  1500,  1200, 1225,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2(0,    1300,  1400, 1425,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(	      CoordsX1X2Y1Y2(100,  250,   1275, 1300,  levelBlockX, levelBlockY), preset 					));

		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(100 + levelBlockX, 900  + levelBlockY), ratPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(600 + levelBlockX, 1150 + levelBlockY), ratPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(900 + levelBlockX, 1150 + levelBlockY), ratPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(200 + levelBlockX, 1300 + levelBlockY), ratPreset));

		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(Vect2(1700 + levelBlockX, 850 + levelBlockY)));


		//LEVEL BLOCK - Jump Challenge
		levelBlockX = 2200;
		levelBlockY = 2475;

		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1800, 3475,     950, 975, levelBlockX, levelBlockY), preset					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,      25,     0,   575, levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(3450, 3475,     0,   950, levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2000, 3450,     575, 600, levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(3000, 3075,     500, 575, levelBlockX, levelBlockY), cratePreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2400, 2425,     775, 950, levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2775, 2800,     775, 950, levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1975, 2000,     575, 800, levelBlockX, levelBlockY), wallJumpablePreset		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1800, 1825,     575, 950, levelBlockX, levelBlockY), wallJumpablePreset		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,    625,      575, 600, levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(625,  900,      575, 600, levelBlockX, levelBlockY), spikePreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(925,  1200,     575, 600, levelBlockX, levelBlockY), spikePreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1225, 1500,     575, 600, levelBlockX, levelBlockY), spikePreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1525, 1550,     575, 600, levelBlockX, levelBlockY), preset		 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1550, 1650,     575, 600, levelBlockX, levelBlockY), bouncyPreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1625, 1800,     575, 600, levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1475, 1550,     400, 425, levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1500, 1525,     425, 600, levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1200, 1225,     400, 600, levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(900,  950,      400, 425, levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(900,  925,      425, 600, levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(600,  625,      300, 575, levelBlockX, levelBlockY), wallJumpablePreset		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(300,  325,      200, 575, levelBlockX, levelBlockY), wallJumpablePreset		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(25,   150,      300, 325, levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(3200, 3225,     600, 800, levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Gate(				CoordsX1X2Y1Y2(3200, 3225,     800, 950, levelBlockX, levelBlockY), gatePreset				));

		pCurLevel->mvpAllCollectibles.push_back(new Collectible(Vect2(100  + levelBlockX,  250 + levelBlockY), keyPreset));
		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(  Vect2(3300 + levelBlockX,  475 + levelBlockY)));
		pCurLevel->mvpAllCollectibles.push_back(new EndOfLevelCollectible(Vect2(3325 + levelBlockX, 850 + levelBlockY), endOfLevelPresetV));
	}

	// LEVEL 1 
	if (build)
	{
		curLevelNumber = 1;
		playerStartingPosition = Vect2(2030, 725);
		worldData.mpWorlds[curWorldNumber]->mvpLevels.push_back(new Level(curLevelNumber, playerStartingPosition, levelInfo, LevelData(curWorldNumber, curLevelNumber + 1)));
		pCurLevel = worldData.mpWorlds[curWorldNumber]->mvpLevels[curLevelNumber];
		pCurLevel->mArtFileName = "EarthWorld/earthWorldLevel1Background.bmp";

		//LEVEL BLOCK - 1 SECRET
		levelBlockX = 0;
		levelBlockY = 0;
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1050, 1700,  2000,    2025,   levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1500, 1700,  2000,    2025,   levelBlockX, levelBlockY), bouncyPreset		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1800, 2000,  1825,    1850,   levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(1800, 1875,  1675,    1750,   levelBlockX, levelBlockY), cratePreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1800, 1825,  1225,    1750,   levelBlockX, levelBlockY), preset 				));

		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1075, 1400,  1600,    1625,   levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1400, 1700,  1600,    1625,   levelBlockX, levelBlockY), bouncyPreset		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1075, 1250,  1425,    1450,   levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(1150, 1225,  1350,    1425,   levelBlockX, levelBlockY), cratePreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1225, 1250,  400,     1350,   levelBlockX, levelBlockY), preset 		 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1050, 1225,  975,     1000,   levelBlockX, levelBlockY), solidPreset 		));

		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1500, 1700,  1000,    1025,   levelBlockX, levelBlockY), preset 		 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1500, 1525,  700,     1000,   levelBlockX, levelBlockY), wallJumpablePreset	));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1675, 1700,  600,     1225,   levelBlockX, levelBlockY), wallJumpablePreset	));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1700, 1825,  1200,    1225,   levelBlockX, levelBlockY), solidPreset	 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1250, 1500,  900,     925,    levelBlockX, levelBlockY), preset 		 		));

		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1050, 1075,  1000,    2000,   levelBlockX, levelBlockY), preset 		 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1225, 2025,  375,     400,    levelBlockX, levelBlockY), solidPreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2225, 2250,  1975,    2000,   levelBlockX, levelBlockY), preset 		 		));

		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(	   Vect2(1925 + levelBlockX, 1950 + levelBlockY)));
		pCurLevel->mvpAllCollectibles.push_back(new LotusCollectible(Vect2(1350 + levelBlockX, 800  + levelBlockY)));


		//LEVEL BLOCK - 2
		levelBlockX = 2000;
		levelBlockY = 0;

		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,    2400,  700,    725,   levelBlockX, levelBlockY), solidPreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2400, 2500,  700,    725,   levelBlockX, levelBlockY), bouncyPreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,    25,    400,    1850,  levelBlockX, levelBlockY), preset 			    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(25,   100,   1000,   1025,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(25,   500,   1200,   1225,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(500,  800,   1225,   1250,  levelBlockX, levelBlockY), bouncyPreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(800,  1300,  1200,   1225,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(200,  225,   725,    900,   levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(200,  225,   900,    1075,  levelBlockX, levelBlockY), lavaPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(300,  1000,  950,    975,   levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(500,  525,   975,    1125,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1100, 1125,  725,    1075,  levelBlockX, levelBlockY), lavaPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1300, 1500,  1225,   1250,  levelBlockX, levelBlockY), bouncyPreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1500, 2000,  1200,   1225,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1200, 1500,  950,    975,   levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1300, 1325,  975,    1125,  levelBlockX, levelBlockY), preset				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1600, 1625,  725,    1075,  levelBlockX, levelBlockY), lavaPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1975, 2000,  1225,   1500,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2000, 2300,  1475,   1500,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2300, 2450,  1475,   1500,  levelBlockX, levelBlockY), bouncyPreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2200, 2850,  1200,   1225,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2500, 2525,  1000,   1200,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2525, 3000,  1000,   1025,  levelBlockX, levelBlockY), solidPreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2500, 2700,  1475,   1500,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2775, 3000,  1475,   1500,  levelBlockX, levelBlockY), bouncyPreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(3000, 3025,  125,    2025,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2500, 3000,  1650,   1675,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(-300, 650,   2000,   2025,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(650,  675,   2010,   2025,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(675,  1050,  2000,   2025,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1050, 1075,  2010,   2025,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1075, 1425,  2000,   2025,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1425, 1450,  2010,   2025,  levelBlockX, levelBlockY), preset		 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1450, 1850,  2000,   2025,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1850, 2000,  2000,   2025,  levelBlockX, levelBlockY), bouncyPreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2000, 3000,  2000,   2025,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2500, 2525,  1675,   1850,  levelBlockX, levelBlockY), preset				));
		pCurLevel->mvpPlatforms.push_back(new Gate(				CoordsX1X2Y1Y2(2500, 2525,  1850,   2000,  levelBlockX, levelBlockY), gatePreset			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2150, 2300,  1750,   1775,  levelBlockX, levelBlockY), bouncyPreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1400, 2150,  1750,   1775,  levelBlockX, levelBlockY), preset	 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1400, 1425,  1550,   1775,  levelBlockX, levelBlockY), wallJumpablePreset 	));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1550, 1575,  1450,   1675,  levelBlockX, levelBlockY), wallJumpablePreset 	));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1125, 1400,  1700,   1725,  levelBlockX, levelBlockY), preset	 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1100, 1125,  1500,   1725,  levelBlockX, levelBlockY), wallJumpablePreset 	));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(800,  1100,  1500,   1525,  levelBlockX, levelBlockY), preset		 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(25,   400,   1500,   1525,  levelBlockX, levelBlockY), preset		 		));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(325,  400,   1425,   1500,  levelBlockX, levelBlockY), cratePreset	 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(300,  600,   1725,   1750,  levelBlockX, levelBlockY), bouncyPreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2550, 2800,  850,    875,   levelBlockX, levelBlockY), preset		 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2350, 2375,  575,    700,   levelBlockX, levelBlockY), preset				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2200, 2325,  675,    700,   levelBlockX, levelBlockY), spikePreset			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1700, 1725,  125,    700,   levelBlockX, levelBlockY), preset		 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1700, 3025,  100,    125,   levelBlockX, levelBlockY), solidPreset		 	));

		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(400  + levelBlockX, 1150 + levelBlockY), ratPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(1100 + levelBlockX, 1150 + levelBlockY), ratPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(1600 + levelBlockX, 1150 + levelBlockY), fastRatPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(2800 + levelBlockX, 1600 + levelBlockY), fastRatPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(2800 + levelBlockX, 1975 + levelBlockY), ratPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(1000 + levelBlockX, 1975 + levelBlockY), ratPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(900  + levelBlockX, 1525 + levelBlockY), fastRatPreset));

		pCurLevel->mvpAllCollectibles.push_back(new Collectible(			Vect2(2600 + levelBlockX, 1150 + levelBlockY), keyPreset));
		pCurLevel->mvpAllCollectibles.push_back(new EndOfLevelCollectible(Vect2(1800 + levelBlockX, 550  + levelBlockY), endOfLevelPresetV));
	}

	// LEVEL 2 (--> MG 0)
	if (build)
	{
		curLevelNumber = 2;
		playerStartingPosition = Vect2(75, 275);
		worldData.mpWorlds[curWorldNumber]->mvpLevels.push_back(new Level(curLevelNumber, playerStartingPosition, levelInfo, LevelData(curWorldNumber, curLevelNumber + 1)));
		pCurLevel = worldData.mpWorlds[curWorldNumber]->mvpLevels[curLevelNumber];
		pCurLevel->mArtFileName = "EarthWorld/earthWorldLevel2Background.bmp";

		//LEVEL BLOCK 1
		levelBlockX = 0;
		levelBlockY = 0;

		pCurLevel->mvpPlatforms.push_back(new Platform(CoordsX1X2Y1Y2(0,	1100,	 800,	825, levelBlockX, levelBlockY), solidPreset));
		pCurLevel->mvpPlatforms.push_back(new Platform(CoordsX1X2Y1Y2(0,	1100,	 0,		25,  levelBlockX, levelBlockY), solidPreset));
		pCurLevel->mvpPlatforms.push_back(new Platform(CoordsX1X2Y1Y2(0,	25,		 25,	800, levelBlockX, levelBlockY), preset));
		pCurLevel->mvpPlatforms.push_back(new Platform(CoordsX1X2Y1Y2(1075,	1100,	 25,	800, levelBlockX, levelBlockY), preset));
		pCurLevel->mvpPlatforms.push_back(new Platform(CoordsX1X2Y1Y2(700,	725,     25,    675, levelBlockX, levelBlockY), preset));

		
		pCurLevel->mvpAllCollectibles.push_back(new MiniGameLevelCollectible(Vect2(675 + levelBlockX, 700 + levelBlockY), CMiniGameLevelPreset(EEntityCharacterTypes_E_RAT, LevelData(mgWorldNumber, mgLevelNumber, mgStageNumber))));
		pCurLevel->mvpAllCollectibles.push_back(new EndOfLevelCollectible(Vect2(	 900 + levelBlockX, 700 + levelBlockY), endOfLevelPresetV));
	}

	// MG LEVEL 0
	if (build)
	{
		pMGCurWorld->mvpLevels.push_back(new MiniGameLevel(mgLevelNumber, LevelData(GO_TO_MAIN_WORLD, GO_TO_MAIN_WORLD)));
		pMGCurLevel = pMGCurWorld->mvpLevels[mgLevelNumber];

		// STAGE 0
		mgStageNumber = 0;
		pMGCurLevel->mvpStages.push_back(new MiniGameStage(mgStageNumber));
		pMGCurStage		= pMGCurLevel->mvpStages[mgStageNumber];
		pCombatManager	= &pMGCurStage->mCombatManager;
		pGrid			= &pMGCurStage->mGrid;
		
		pGrid->createGrid(8, 8);
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(1, 1)], mgLotusPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(1, 5)], mgRatPreset));

		// STAGE 1
		mgStageNumber = 1;
		pMGCurLevel->mvpStages.push_back(new MiniGameStage(mgStageNumber));
		pMGCurStage		= pMGCurLevel->mvpStages[mgStageNumber];
		pCombatManager	= &pMGCurStage->mCombatManager;
		pGrid			= &pMGCurStage->mGrid;

		pGrid->createGrid(8, 8);
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(1, 1)], mgLotusPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(1, 5)], mgRatPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(5, 1)], mgRatPreset));

		pGrid->mvpTiles[pGrid->getIndex(1, 3)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(3, 4)]->setType(mgImpassiblePreset);

		// STAGE 2
		mgStageNumber = 2;
		pMGCurLevel->mvpStages.push_back(new MiniGameStage(mgStageNumber));
		pMGCurStage		= pMGCurLevel->mvpStages[mgStageNumber];
		pCombatManager	= &pMGCurStage->mCombatManager;
		pGrid			= &pMGCurStage->mGrid;

		pGrid->createGrid(12, 12);
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(1, 1)], mgLotusPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(1, 6)], mgRatPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(4, 1)], mgFastRatPreset));

		pGrid->mvpTiles[pGrid->getIndex(1, 4)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(3, 2)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(3, 6)]->setType(mgImpassiblePreset);

		// STAGE 3
		mgStageNumber = 3;
		pMGCurLevel->mvpStages.push_back(new MiniGameStage(mgStageNumber));
		pMGCurStage		= pMGCurLevel->mvpStages[mgStageNumber];
		pCombatManager	= &pMGCurStage->mCombatManager;
		pGrid			= &pMGCurStage->mGrid;

		pGrid->createGrid(10, 10);
		pCombatManager->addCharacter(0,  new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(2, 2)], mgLotusPreset));
		pCombatManager->addCharacter(0,  new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(0, 6)], mgFastRatPreset));
		pCombatManager->addCharacter(0,  new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(4, 5)], mgRatPreset));

		pCombatManager->addCharacter(15, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(1, 1)], mgFastRatPreset));
		
		pCombatManager->addCharacter(27, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(6, 1)], mgRatPreset));
		pCombatManager->addCharacter(27, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(1, 5)], mgRatPreset));

		pGrid->mvpTiles[pGrid->getIndex(1, 4)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(3, 2)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(3, 6)]->setType(mgImpassiblePreset);
	}

	// LEVEL 3 (--> MG 1)
	if (build)
	{
		mgLevelNumber = 1;
		mgStageNumber = 0;

		curLevelNumber = 3;
		playerStartingPosition = Vect2(75, 275);
		worldData.mpWorlds[curWorldNumber]->mvpLevels.push_back(new Level(curLevelNumber, playerStartingPosition, levelInfo, LevelData(curWorldNumber, curLevelNumber + 1)));
		pCurLevel = worldData.mpWorlds[curWorldNumber]->mvpLevels[curLevelNumber];
		pCurLevel->mArtFileName = "EarthWorld/earthWorldLevel3Background.bmp";


		//LEVEL BLOCK 1
		levelBlockX = 0;
		levelBlockY = 0;

		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,    2000,  800,   825,   levelBlockX, levelBlockY), solidPreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,    3200,  0,     25,    levelBlockX, levelBlockY), solidPreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,    25,    25,    450,   levelBlockX, levelBlockY), preset		 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,    25,    450,   800,   levelBlockX, levelBlockY), wallJumpablePreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(125,  150,   450,   600,   levelBlockX, levelBlockY), wallJumpablePreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(25,   350,   425,   450,   levelBlockX, levelBlockY), preset		 			));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(125,  325,   225,   425,   levelBlockX, levelBlockY), cratePreset				));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(100,  150,   760,   800,   levelBlockX, levelBlockY), cratePreset				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1100, 1300,  575,   600,   levelBlockX, levelBlockY), preset		 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(750,  950,   500,   525,   levelBlockX, levelBlockY), preset		 			));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(800,  950,   350,   500,   levelBlockX, levelBlockY), cratePreset				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1950, 1975,  550,   800,   levelBlockX, levelBlockY), preset	 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1975, 2000,  550,   1400,  levelBlockX, levelBlockY), wallJumpablePreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1975, 2000,  25,    400,   levelBlockX, levelBlockY), wallJumpablePreset 		));
		pCurLevel->mvpPlatforms.push_back(new Gate(				CoordsX1X2Y1Y2(2150, 2175,  25,    200,   levelBlockX, levelBlockY), gatePreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2150, 2175,  200,   1500,  levelBlockX, levelBlockY), wallJumpablePreset 		));

		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(Vect2(  1975 + levelBlockX,  500 + levelBlockY)));


		//LEVEL BLOCK 2
		levelBlockX = 0;
		levelBlockY = 825;

		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,    25,    0,     800,   levelBlockX, levelBlockY), preset	 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(250,  375,   625,   650,   levelBlockX, levelBlockY), preset	 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(25,   200,   500,   525,   levelBlockX, levelBlockY), preset	 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,    525,   800,   825,   levelBlockX, levelBlockY), preset	 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(525,  675,   800,   825,   levelBlockX, levelBlockY), bouncyPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(675,  3200,  800,   825,   levelBlockX, levelBlockY), preset	 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1825, 1850,  400,   800,   levelBlockX, levelBlockY), wallJumpablePreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1800, 1825,  400,   800,   levelBlockX, levelBlockY), preset	 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(450,  475,   300,   575,   levelBlockX, levelBlockY), wallJumpablePreset		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(475,  500,   325,   575,   levelBlockX, levelBlockY), preset					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(500,  700,   325,   350,   levelBlockX, levelBlockY), lavaPreset				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(475,  1300,  300,   325,   levelBlockX, levelBlockY), preset	 				));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(850,  900,   250,   300,   levelBlockX, levelBlockY), cratePreset	 			));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(925,  1000,  225,   300,   levelBlockX, levelBlockY), cratePreset	 			));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(1025, 1125,  200,   300,   levelBlockX, levelBlockY), cratePreset	 			));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(1150, 1275,  175,   300,   levelBlockX, levelBlockY), cratePreset	 			));


		pCurLevel->mvpAllCollectibles.push_back(new Collectible(Vect2(     100 + levelBlockX,  400 + levelBlockY), keyPreset));
		pCurLevel->mvpAllCollectibles.push_back(new LotusCollectible(Vect2(575 + levelBlockX,  400 + levelBlockY)));


		//LEVEL BLOCK 3
		levelBlockX = 2175;
		levelBlockY = 0;

		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(0,    25,   225,   1500,  levelBlockX, levelBlockY), preset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1000, 1025, 25,    1200,  levelBlockX, levelBlockY), preset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1000, 1025, 1400,  1625,  levelBlockX, levelBlockY), preset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1000, 1200, 1375,  1400,  levelBlockX, levelBlockY), preset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1175, 1200, 1225,  1375,  levelBlockX, levelBlockY), preset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(0,    150,  200,   225,   levelBlockX, levelBlockY), preset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(25,   400,  400,   425,   levelBlockX, levelBlockY), preset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(435,  800,  400,   425,   levelBlockX, levelBlockY), preset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(835,  1000, 400,   425,   levelBlockX, levelBlockY), preset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(25,   100,  575,   600,   levelBlockX, levelBlockY), preset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(135,  500,  575,   600,   levelBlockX, levelBlockY), preset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(535,  900,  575,   600,   levelBlockX, levelBlockY), preset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(935,  1000, 575,   600,   levelBlockX, levelBlockY), preset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(25,   400,  800,   825,   levelBlockX, levelBlockY), preset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(435,  800,  800,   825,   levelBlockX, levelBlockY), preset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(835,  1000, 800,   825,   levelBlockX, levelBlockY), preset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(25,   100,  975,   1000,  levelBlockX, levelBlockY), preset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(135,  500,  975,   1000,  levelBlockX, levelBlockY), preset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(535,  900,  975,   1000,  levelBlockX, levelBlockY), preset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(935,  1000, 975,   1000,  levelBlockX, levelBlockY), preset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(25,   765,  1200,  1225,  levelBlockX, levelBlockY), solidPreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(800,  1200, 1200,  1225,  levelBlockX, levelBlockY), solidPreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(650,  850,  1375,  1400,  levelBlockX, levelBlockY), preset 			));

		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(300 + levelBlockX, 350 + levelBlockY), frogPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(800 + levelBlockX, 750 + levelBlockY), frogPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(400 + levelBlockX,1150 + levelBlockY), frogPreset));

		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(Vect2(  100 + levelBlockX,  150 + levelBlockY)));
		pCurLevel->mvpAllCollectibles.push_back(new MiniGameLevelCollectible( Vect2(1000  + levelBlockX, 1275 + levelBlockY), CMiniGameLevelPreset(EEntityCharacterTypes_E_FROG, LevelData(mgWorldNumber, mgLevelNumber, mgStageNumber))));
		pCurLevel->mvpAllCollectibles.push_back(new EndOfLevelCollectible(	Vect2(1100 + levelBlockX, 1275 + levelBlockY), endOfLevelPresetV));
	}

	// MG LEVEL 1
	if (build)
	{
		pMGCurWorld->mvpLevels.push_back(new MiniGameLevel(mgLevelNumber, LevelData(GO_TO_MAIN_WORLD, GO_TO_MAIN_WORLD)));
		pMGCurLevel = pMGCurWorld->mvpLevels[mgLevelNumber];

		// STAGE 0
		mgStageNumber = 0;
		pMGCurLevel->mvpStages.push_back(new MiniGameStage(mgStageNumber));
		pMGCurStage = pMGCurLevel->mvpStages[mgStageNumber];
		pCombatManager = &pMGCurStage->mCombatManager;
		pGrid = &pMGCurStage->mGrid;

		pGrid->createGrid(10, 10);
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(3, 3)], mgLotusPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(1, 5)], mgRatPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(5, 2)], mgFrogPreset));

		pCombatManager->addCharacter(5, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(8, 7)], mgFastRatPreset));
		
		pCombatManager->addCharacter(10, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(5, 9)], mgFastRatPreset));
		
		pCombatManager->addCharacter(13, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(9, 9)], mgRatPreset));

		// STAGE 1
		mgStageNumber = 1;
		pMGCurLevel->mvpStages.push_back(new MiniGameStage(mgStageNumber));
		pMGCurStage = pMGCurLevel->mvpStages[mgStageNumber];
		pCombatManager = &pMGCurStage->mCombatManager;
		pGrid = &pMGCurStage->mGrid;

		pGrid->createGrid(10, 10);
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(8, 3)], mgLotusPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(5, 1)], mgRatPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(3, 2)], mgFastRatPreset));
		
		pCombatManager->addCharacter(3, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(3, 5)], mgFrogPreset));

		pCombatManager->addCharacter(7, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(5, 5)], mgRatPreset));
		
		pCombatManager->addCharacter(12, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(9, 9)], mgFastRatPreset));

		pGrid->mvpTiles[pGrid->getIndex(1, 3)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(3, 4)]->setType(mgImpassiblePreset);

		// STAGE 2
		mgStageNumber = 2;
		pMGCurLevel->mvpStages.push_back(new MiniGameStage(mgStageNumber));
		pMGCurStage = pMGCurLevel->mvpStages[mgStageNumber];
		pCombatManager = &pMGCurStage->mCombatManager;
		pGrid = &pMGCurStage->mGrid;

		pGrid->createGrid(12, 12);
		pCombatManager->addCharacter(0,  new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(7, 1)], mgLotusPreset));
		pCombatManager->addCharacter(0,  new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(1, 1)], mgFrogPreset));
		pCombatManager->addCharacter(0,  new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(3, 9)], mgFrogPreset));
		
		pCombatManager->addCharacter(5,  new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(9, 5)], mgRatPreset));

		pCombatManager->addCharacter(14, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(2, 5)], mgRatPreset));

		pCombatManager->addCharacter(20, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(4, 5)], mgRatPreset));

		pGrid->mvpTiles[pGrid->getIndex(3, 1)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(3, 2)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(7, 7)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(8, 7)]->setType(mgImpassiblePreset);
	}

	// LEVEL 4 (--> OPT MG 2)
	if (build) 
	{
		mgLevelNumber = 2;
		mgStageNumber = 0;

		curLevelNumber = 4;
		playerStartingPosition = Vect2(100, 275);
		worldData.mpWorlds[curWorldNumber]->mvpLevels.push_back(new Level(curLevelNumber, playerStartingPosition, levelInfo, LevelData(curWorldNumber, curLevelNumber + 1)));
		pCurLevel = worldData.mpWorlds[curWorldNumber]->mvpLevels[curLevelNumber];
		pCurLevel->mArtFileName = "EarthWorld/earthWorldLevel4Background.bmp";

		//LEVEL BLOCK - BOUNCY
		levelBlockX = 0;
		levelBlockY = 0;

		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,    3000,  0,     25,   levelBlockX, levelBlockY), solidPreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(25,   1350,  1000, 1025,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,    25,    0,    1025,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1350, 1875,  1010, 1025,  levelBlockX, levelBlockY), spikePreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1875, 2475,  1000, 1025,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(25,   225,   700,  725,   levelBlockX, levelBlockY), solidPreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(225,  650,   700,  725,   levelBlockX, levelBlockY), bouncyPreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(650,  750,   700,  725,   levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(200,  225,   25,   525,   levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(350,  750,   500,  525,   levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(750,  775,   300,  875,   levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(450,  475,   25,   400,   levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(375,  475,   400,  500,   levelBlockX, levelBlockY), cratePreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(350,  750,   500,  525,   levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(800,  925,   875,  1000,  levelBlockX, levelBlockY), cratePreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(350,  750,   500,  525,   levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(775,  900,   850,  875,   levelBlockX, levelBlockY), bouncyPreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(900,  925,   800,  875,   levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(900,  925,   25,   625,   levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(925,  1950,  500,  525,   levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2100, 2125,  25,   875,   levelBlockX, levelBlockY), wallJumpablePreset 		));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(1400, 1475,  425,  500,   levelBlockX, levelBlockY), cratePreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(925,  1200,  250,  275,   levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2450, 2475,  825,  1000,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2450, 2475,  0,    625,   levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Gate(		  		CoordsX1X2Y1Y2(2450, 2475,  625,  800,   levelBlockX, levelBlockY), gatePreset 				));

		pCurLevel->mvpAllCollectibles.push_back(new Collectible(	   Vect2(250  + levelBlockX, 150 + levelBlockY), keyPreset));
		pCurLevel->mvpAllCollectibles.push_back(new Collectible(	   Vect2(700  + levelBlockX, 650 + levelBlockY), keyPreset));
		pCurLevel->mvpAllCollectibles.push_back(new Collectible(	   Vect2(950  + levelBlockX, 450 + levelBlockY), keyPreset));
		pCurLevel->mvpAllCollectibles.push_back(new LotusCollectible(Vect2(1300 + levelBlockX, 150 + levelBlockY)));
		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(	   Vect2(2300 + levelBlockX, 900 + levelBlockY)));
		pCurLevel->mvpAllCollectibles.push_back(new MiniGameLevelCollectible(Vect2(2250 + levelBlockX, 100 + levelBlockY), CMiniGameLevelPreset(EEntityCharacterTypes_E_FROG, LevelData(mgWorldNumber, mgLevelNumber, mgStageNumber))));



		//LEVEL BLOCK - GATES
		levelBlockX = 2475;
		levelBlockY = 600;

		pCurLevel->mvpPlatforms.push_back(new Platform(	   CoordsX1X2Y1Y2(0,    800,  0,    25,   levelBlockX, levelBlockY), solidPreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(	   CoordsX1X2Y1Y2(-25,  650,  200,  225,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Gate(		   CoordsX1X2Y1Y2(200,  225,  25,   200,  levelBlockX, levelBlockY), gatePreset 				));
		pCurLevel->mvpPlatforms.push_back(new Gate(		   CoordsX1X2Y1Y2(400,  425,  25,   200,  levelBlockX, levelBlockY), gatePreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(	   CoordsX1X2Y1Y2(775,  800,  0,    650,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(	   CoordsX1X2Y1Y2(400,  425,  225,  450,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(	   CoordsX1X2Y1Y2(250,  400,  425,  450,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(	   CoordsX1X2Y1Y2(175,  250,  425,  450,  levelBlockX, levelBlockY), lavaPreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(	   CoordsX1X2Y1Y2(175,  200,  450,  650,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(	   CoordsX1X2Y1Y2(200,  775,  625,  650,  levelBlockX, levelBlockY), bouncyPreset 				));



		//LEVEL BLOCK - FROCODILE
		levelBlockX = 1000;
		levelBlockY = 1025;

		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1400,   1675,  200,  225,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1200,   1225,  0,    50,   levelBlockX, levelBlockY), lavaPreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1350,   1375,  150,  200,  levelBlockX, levelBlockY), lavaPreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1200,   1375,  200,  225,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(700,    1475,  500,  525,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1450,   1475,  225,  350,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Gate(				CoordsX1X2Y1Y2(1450,   1475,  350,  500,  levelBlockX, levelBlockY), gatePreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(700,    725,   300,  500,  levelBlockX, levelBlockY), wallJumpablePreset		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(400,    700,   300,  325,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,      25,    0,    1300, levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(25,     700,   500,  525,  levelBlockX, levelBlockY), spikePreset 				));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(500,    575,   225,  300,  levelBlockX, levelBlockY), cratePreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1450,   1475,  525,  700,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1475,   1700,  675,  700,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1700,   1725,  500,  700,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1900,   1925,  225,  1300, levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(1500,   1575,  1000, 1075, levelBlockX, levelBlockY), cratePreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(200,    1900,  1075, 1100, levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(200,    225,   525,  900,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Gate(				CoordsX1X2Y1Y2(200,    225,   900,  1075, levelBlockX, levelBlockY), gatePreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,      1925,  1275, 1300, levelBlockX, levelBlockY), preset 					));

		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(800   + levelBlockX,  250 + levelBlockY), frogPreset ));

		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(900   + levelBlockX,  825 + levelBlockY), frogPreset ));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(1300  + levelBlockX,  825 + levelBlockY), frogPreset ));

		pCurLevel->mvpAllCollectibles.push_back(new Collectible(Vect2(350 + levelBlockX,  200 + levelBlockY), keyPreset));
		pCurLevel->mvpAllCollectibles.push_back(new Collectible(Vect2(600 + levelBlockX,  800 + levelBlockY), keyPreset));
		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(Vect2( 1600 + levelBlockX,  400 + levelBlockY)));
		pCurLevel->mvpAllCollectibles.push_back(new EndOfLevelCollectible(Vect2(1800 + levelBlockX, 1150 + levelBlockY), endOfLevelPresetV));
	}

	// MG LEVEL 2
	if (build)
	{
		pMGCurWorld->mvpLevels.push_back(new MiniGameLevel(mgLevelNumber, LevelData(GO_TO_MAIN_WORLD, GO_TO_MAIN_WORLD)));
		pMGCurLevel = pMGCurWorld->mvpLevels[mgLevelNumber];

		// STAGE 0
		mgStageNumber = 0;
		pMGCurLevel->mvpStages.push_back(new MiniGameStage(mgStageNumber));
		pMGCurStage = pMGCurLevel->mvpStages[mgStageNumber];
		pCombatManager = &pMGCurStage->mCombatManager;
		pGrid = &pMGCurStage->mGrid;

		pGrid->createGrid(10, 10);
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(3, 2)], mgLotusPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(1, 1)], mgRatPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(0, 4)], mgFastRatPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(7, 0)], mgFastRatPreset));

		// STAGE 1
		mgStageNumber = 1;
		pMGCurLevel->mvpStages.push_back(new MiniGameStage(mgStageNumber));
		pMGCurStage = pMGCurLevel->mvpStages[mgStageNumber];
		pCombatManager = &pMGCurStage->mCombatManager;
		pGrid = &pMGCurStage->mGrid;

		pGrid->createGrid(10, 10);
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(1, 1)], mgLotusPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(4, 1)], mgFastRatPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(2, 3)], mgFastRatPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(0, 7)], mgFastRatPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(7, 5)], mgFrogPreset));

		pGrid->mvpTiles[pGrid->getIndex(4, 0)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(3, 2)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(1, 3)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(0, 5)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(5, 6)]->setType(mgImpassiblePreset);
	}

	// LEVEL 5
	if (build)
	{
		curLevelNumber = 5;
		playerStartingPosition = Vect2(100, 2600);
		worldData.mpWorlds[curWorldNumber]->mvpLevels.push_back(new Level(curLevelNumber, playerStartingPosition, levelInfo, LevelData(curWorldNumber, curLevelNumber + 1)));
		pCurLevel = worldData.mpWorlds[curWorldNumber]->mvpLevels[curLevelNumber];
		pCurLevel->mArtFileName = "EarthWorld/earthWorldLevel5Background.bmp";


		//LEVEL BLOCK - 1
		int levelBlockX = 0;
		int levelBlockY = 0;

		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(25,   800,    3000,  3025,  levelBlockX, levelBlockY), preset 			    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(800,  815,    3010,  3025,  levelBlockX, levelBlockY), preset 			    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(815,  1750,   3000,  3025,  levelBlockX, levelBlockY), preset 			    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1750, 2400,   3000,  3025,  levelBlockX, levelBlockY), spikePreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2400, 3400,   3000,  3025,  levelBlockX, levelBlockY), preset		 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,    3425,   1175,  1200,  levelBlockX, levelBlockY), solidPreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,    25,     1200,  3025,  levelBlockX, levelBlockY), preset 			    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(25,   200,    2825,  2850,  levelBlockX, levelBlockY), preset 			    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(650,  800,    2750,  2775,  levelBlockX, levelBlockY), preset 			    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1100, 1500,   2750,  2775,  levelBlockX, levelBlockY), preset 			    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1200, 1400,   2550,  2575,  levelBlockX, levelBlockY), preset 			    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(700,  1000,   2450,  2475,  levelBlockX, levelBlockY), preset 			    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(400,  600,    2350,  2375,  levelBlockX, levelBlockY), preset 			    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(800,  1100,   2250,  2275,  levelBlockX, levelBlockY), preset 			    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1100, 1200,   2250,  2275,  levelBlockX, levelBlockY), bouncyPreset 	    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1050, 1250,   2000,  2025,  levelBlockX, levelBlockY), preset 			    ));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(700,  775,    1725,  1800,  levelBlockX, levelBlockY), cratePreset 	    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(500,  950,    1800,  1825,  levelBlockX, levelBlockY), preset 			    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1250, 1450,   2050,  2075,  levelBlockX, levelBlockY), preset 			    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1200, 1700,   1825,  1850,  levelBlockX, levelBlockY), preset 			    ));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(800,  875,    1475,  1550,  levelBlockX, levelBlockY), cratePreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(775,  1000,   1550,  1575,  levelBlockX, levelBlockY), preset 			    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1000, 1025,   1200,  1575,  levelBlockX, levelBlockY), preset 			    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(600,  625,    1200,  1575,  levelBlockX, levelBlockY), preset 			    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1700, 1725,   1625,  3000,  levelBlockX, levelBlockY), preset 			    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1725, 2100,   1725,  1750,  levelBlockX, levelBlockY), preset 			    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2000, 2400,   1900,  1925,  levelBlockX, levelBlockY), bouncyPreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1725, 2000,   2150,  2175,  levelBlockX, levelBlockY), spikePreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2000, 2200,   2150,  2175,  levelBlockX, levelBlockY), bouncyPreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1725, 2200,   2175,  2200,  levelBlockX, levelBlockY), solidPreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2400, 2425,   1200,  2100,  levelBlockX, levelBlockY), preset 			    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2400, 2425,   2325,  3000,  levelBlockX, levelBlockY), wallJumpablePreset  ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2400, 2800,   2300,  2325,  levelBlockX, levelBlockY), preset 			    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1725, 1750,   2200,  3000,  levelBlockX, levelBlockY), wallJumpablePreset  ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2100, 2125,   2200,  2700,  levelBlockX, levelBlockY), lavaPreset 		    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(3000, 3300,   2300,  2325,  levelBlockX, levelBlockY), preset 			    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2900, 3400,   2100,  2125,  levelBlockX, levelBlockY), preset 			    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(3300, 3400,   1975,  2000,  levelBlockX, levelBlockY), preset 			    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(3150, 3300,   1800,  1825,  levelBlockX, levelBlockY), preset 			    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(3300, 3400,   1675,  1700,  levelBlockX, levelBlockY), preset 			    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2425, 2800,   1800,  1825,  levelBlockX, levelBlockY), preset 			    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2800, 2900,   1800,  1825,  levelBlockX, levelBlockY), spikePreset 	    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2700, 3200,   1525,  1550,  levelBlockX, levelBlockY), preset 			    ));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(2900, 3025,   1400,  1525,  levelBlockX, levelBlockY), cratePreset 		));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(2600, 2725,   1675,  1800,  levelBlockX, levelBlockY), cratePreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(3175, 3200,   1200,  1425,  levelBlockX, levelBlockY), preset 			    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(3400, 3425,   1200,  3025,  levelBlockX, levelBlockY), preset 			    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2425, 2450,   2325,  3000,  levelBlockX, levelBlockY), preset 			    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2625, 2650,   2325,  2800,  levelBlockX, levelBlockY), preset 			    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2450, 2625,   2700,  2725,  levelBlockX, levelBlockY), preset 			    ));


		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(600   + levelBlockX,  2950 + levelBlockY), bouncyRatPreset			));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(1200  + levelBlockX,  2700 + levelBlockY), bouncyRatPreset			));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(800   + levelBlockX,  2400 + levelBlockY), ratPreset				));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(900   + levelBlockX,  2200 + levelBlockY), fastRatPreset			));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(1300  + levelBlockX,  2000 + levelBlockY), bouncyRatPreset			));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(3200  + levelBlockX,  2250 + levelBlockY), bouncyRatPreset			));

		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(	   Vect2(475  + levelBlockX, 2250 + levelBlockY)));
		pCurLevel->mvpAllCollectibles.push_back(new LotusCollectible(Vect2(400  + levelBlockX, 1475 + levelBlockY)));
		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(	   Vect2(1700 + levelBlockX, 1500 + levelBlockY)));
		pCurLevel->mvpAllCollectibles.push_back(new LotusCollectible(Vect2(1900 + levelBlockX, 2300 + levelBlockY)));
		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(	   Vect2(2500 + levelBlockX, 2200 + levelBlockY)));

		pCurLevel->mvpAllCollectibles.push_back(new EndOfLevelCollectible(Vect2(2525 + levelBlockX, 2500 + levelBlockY), endOfLevelPresetV));
	}

	// LEVEL 6 (--> OPT MG 3, MG 4)
	if (build)
	{
		mgLevelNumber = 3;
		mgStageNumber = 0;

		curLevelNumber = 6;
		playerStartingPosition = Vect2(100, 100);
		worldData.mpWorlds[curWorldNumber]->mvpLevels.push_back(new Level(curLevelNumber, playerStartingPosition, levelInfo, LevelData(curWorldNumber, curLevelNumber + 1)));
		pCurLevel = worldData.mpWorlds[curWorldNumber]->mvpLevels[curLevelNumber];
		pCurLevel->mArtFileName = "EarthWorld/earthWorldLevel6Background.bmp";

		//LEVEL BLOCK - 1
		int levelBlockX = 0;
		int levelBlockY = 0;

		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(0,    575,   1100,  1125,  levelBlockX, levelBlockY), preset 			    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(575,  1000,  1100,  1125,  levelBlockX, levelBlockY), solidPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(0,    2125,  0,     25,    levelBlockX, levelBlockY), solidPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(0,    25,    0,     2550,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(25,   1000,  500,   525,   levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(200,  225,   25,    200,   levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(100,  500,   200,   225,   levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(975,  1000,  250,   500,   levelBlockX, levelBlockY), wallJumpablePreset 	));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(200,  450,   825,   850,   levelBlockX, levelBlockY), preset	 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(600,  975,   825,   850,   levelBlockX, levelBlockY), preset	 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(950,  975,   850,   1100,  levelBlockX, levelBlockY), solidPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(975,  1000,  675,   1750,  levelBlockX, levelBlockY), wallJumpablePreset 	));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1125, 1150,  25,    1400,  levelBlockX, levelBlockY), wallJumpablePreset 	));
		pCurLevel->mvpPlatforms.push_back(new Gate(			  CoordsX1X2Y1Y2(1125, 1150,  1400,  1550,  levelBlockX, levelBlockY), gatePreset		 	));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1125, 1150,  1550,  1600,  levelBlockX, levelBlockY), wallJumpablePreset 	));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(975,  1150,  1550,  1575,  levelBlockX, levelBlockY), preset			 	));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1125, 1150,  1725,  1900,  levelBlockX, levelBlockY), wallJumpablePreset 	));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1275, 1300,  525,   800,   levelBlockX, levelBlockY), wallJumpablePreset	));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1275, 1300,  900,   1900,  levelBlockX, levelBlockY), wallJumpablePreset	));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(0,    150,   1900,  1925,  levelBlockX, levelBlockY), preset	 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(150,  350,   1900,  1925,  levelBlockX, levelBlockY), bouncyPreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(350,  1325,  1900,  1925,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(825,  850,   1400,  1900,  levelBlockX, levelBlockY), wallJumpablePreset 	));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(575,  600,   1125,  1800,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(100,  450,   1650,  1675,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1125, 1850,  500,   525,   levelBlockX, levelBlockY), preset			 	));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1375, 1675,  250,   275,   levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1300, 1325,  925,   2225,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1300, 1825,  900,   925,   levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1625, 1825,  1150,  1175,  levelBlockX, levelBlockY), bouncyPreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1325, 1525,  1300,  1325,  levelBlockX, levelBlockY), bouncyPreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1625, 1825,  1450,  1475,  levelBlockX, levelBlockY), bouncyPreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1325, 1525,  1600,  1625,  levelBlockX, levelBlockY), bouncyPreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1625, 1825,  1750,  1775,  levelBlockX, levelBlockY), bouncyPreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1325, 1525,  1900,  1925,  levelBlockX, levelBlockY), bouncyPreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1625, 1825,  2050,  2075,  levelBlockX, levelBlockY), bouncyPreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1325, 1525,  2200,  2225,  levelBlockX, levelBlockY), bouncyPreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1625, 1825,  2350,  2375,  levelBlockX, levelBlockY), bouncyPreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1825, 1850,  525,   2375,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(0,    1925,  2525,  2550,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1925, 2100,  2525,  2550,  levelBlockX, levelBlockY), bouncyPreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1000, 1025,  2200,  2525,  levelBlockX, levelBlockY), wallJumpablePreset 	));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(500,  700,   2300,  2325,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(700,  725,   1925,  2325,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(2100, 2125,  25,    775,   levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(2100, 2525,  775,   800,   levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(2100, 2525,  975,   1000,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(2100, 2125,  1000,  2200,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(2100, 2125,  2400,  2550,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(2100, 2800,  2375,  2400,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(2100, 2800,  2175,  2200,  levelBlockX, levelBlockY), solidPreset			));
		pCurLevel->mvpPlatforms.push_back(new Gate(			  CoordsX1X2Y1Y2(2100, 2125,  2200,  2375,  levelBlockX, levelBlockY), gatePreset			));
		pCurLevel->mvpPlatforms.push_back(new Gate(		      CoordsX1X2Y1Y2(2200, 2225,  2200,  2375,  levelBlockX, levelBlockY), gatePreset			));
		pCurLevel->mvpPlatforms.push_back(new Gate(		      CoordsX1X2Y1Y2(2300, 2325,  2200,  2375,  levelBlockX, levelBlockY), gatePreset			));
		pCurLevel->mvpPlatforms.push_back(new Gate(		      CoordsX1X2Y1Y2(2400, 2425,  2200,  2375,  levelBlockX, levelBlockY), gatePreset			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(2775, 2800,  2200,  2375,  levelBlockX, levelBlockY), preset				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(2500, 2525,  1000,  1125,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(2525, 2925,  1100,  1125,  levelBlockX, levelBlockY), spikePreset 			));	
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(2925, 2950,  600,   1125,  levelBlockX, levelBlockY), wallJumpablePreset	));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(2925, 2950,  400,   600,   levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(2500, 2525,  100,   800,   levelBlockX, levelBlockY), wallJumpablePreset	));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(2825, 3525,  375,   400,   levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(2500, 4025,  75,    100,   levelBlockX, levelBlockY), solidPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(2950, 2975,  400,   1125,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(3100, 4000,  700,   725,   levelBlockX, levelBlockY), bouncyPreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(3400, 3425,  400,   475,   levelBlockX, levelBlockY), lavaPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(3400, 3425,  625,   700,   levelBlockX, levelBlockY), lavaPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(3200, 3225,  400,   475,   levelBlockX, levelBlockY), lavaPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(3200, 3225,  625,   700,   levelBlockX, levelBlockY), lavaPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(2975, 3150,  950,   975,   levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(3150, 3275,  950,   975,   levelBlockX, levelBlockY), bouncyPreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(3275, 3350,  950,   975,   levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(3350, 3475,  950,   975,   levelBlockX, levelBlockY), bouncyPreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(3475, 3700,  950,   975,   levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(4000, 4025,  100,   1300,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(3500, 3900,  1275,  1300,  levelBlockX, levelBlockY), bouncyPreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(3900, 4000,  1275,  1300,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(3500, 3525,  1125,  1275,  levelBlockX, levelBlockY), lavaPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(3700, 3725,  1125,  1275,  levelBlockX, levelBlockY), lavaPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(2300, 3500,  1600,  1625,  levelBlockX, levelBlockY), bouncyPreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(3500, 3525,  1300,  1625,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(3325, 3350,  975,   1300,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(3300, 3350,  1425,  1450,  levelBlockX, levelBlockY), lavaPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(3150, 3200,  1425,  1450,  levelBlockX, levelBlockY), lavaPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(3000, 3050,  1425,  1450,  levelBlockX, levelBlockY), lavaPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(2850, 2900,  1425,  1450,  levelBlockX, levelBlockY), lavaPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(2700, 2750,  1425,  1450,  levelBlockX, levelBlockY), lavaPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(2700, 2800,  1300,  1325,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(2300, 2325,  1000,  1600,  levelBlockX, levelBlockY), wallJumpablePreset 	));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(2475, 2500,  1000,  1400,  levelBlockX, levelBlockY), wallJumpablePreset 	));

		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(650  + levelBlockX, 450  + levelBlockY), bouncyFrogPreset	));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(500  + levelBlockX, 1050 + levelBlockY), bouncyFrogPreset	));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(300  + levelBlockX, 1575 + levelBlockY), bouncyRatPreset	));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(1600 + levelBlockX, 400  + levelBlockY), bouncyRatPreset	));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(800  + levelBlockX, 2450 + levelBlockY), bouncyRatPreset	));

		pCurLevel->mvpAllCollectibles.push_back(new Collectible(Vect2(325 + levelBlockX,  150  + levelBlockY), keyPreset));
		pCurLevel->mvpAllCollectibles.push_back(new Collectible(Vect2(100 + levelBlockX,  900  + levelBlockY), keyPreset));
		pCurLevel->mvpAllCollectibles.push_back(new Collectible(Vect2(225 + levelBlockX,  1375 + levelBlockY), keyPreset));
		pCurLevel->mvpAllCollectibles.push_back(new Collectible(Vect2(1500+ levelBlockX,  150  + levelBlockY), keyPreset));
		pCurLevel->mvpAllCollectibles.push_back(new Collectible(Vect2(550 + levelBlockX,  2200 + levelBlockY), keyPreset));
		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(	   Vect2(2300	   + levelBlockX, 875  + levelBlockY)));
		pCurLevel->mvpAllCollectibles.push_back(new LotusCollectible(Vect2(2375	   + levelBlockX, 1300 + levelBlockY)));
		pCurLevel->mvpAllCollectibles.push_back(new MiniGameLevelCollectible(Vect2(2700 + levelBlockX, 1200 + levelBlockY), CMiniGameLevelPreset(EEntityCharacterTypes_E_FAST_RAT, LevelData(mgWorldNumber, mgLevelNumber,	 mgStageNumber))));
		pCurLevel->mvpAllCollectibles.push_back(new MiniGameLevelCollectible(Vect2(2500 + levelBlockX, 2275 + levelBlockY), CMiniGameLevelPreset(EEntityCharacterTypes_E_FROG,	 LevelData(mgWorldNumber, mgLevelNumber + 1, mgStageNumber))));
		pCurLevel->mvpAllCollectibles.push_back(new EndOfLevelCollectible(Vect2(2650 + levelBlockX, 2250 + levelBlockY), endOfLevelPresetV));
	}

	// MG LEVEL 3
	if (build)
	{
		pMGCurWorld->mvpLevels.push_back(new MiniGameLevel(mgLevelNumber, LevelData(GO_TO_MAIN_WORLD, GO_TO_MAIN_WORLD)));
		pMGCurLevel = pMGCurWorld->mvpLevels[mgLevelNumber];

		// STAGE 0
		mgStageNumber = 0;
		pMGCurLevel->mvpStages.push_back(new MiniGameStage(mgStageNumber));
		pMGCurStage = pMGCurLevel->mvpStages[mgStageNumber];
		pCombatManager = &pMGCurStage->mCombatManager;
		pGrid = &pMGCurStage->mGrid;

		pGrid->createGrid(12, 12);
		pCombatManager->addCharacter(0,  new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(6, 1)],  mgLotusPreset));
		pCombatManager->addCharacter(0,  new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(9, 10)], mgEzraPreset));
		pCombatManager->addCharacter(0,  new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(4, 3)],  mgRatPreset));
		pCombatManager->addCharacter(0,  new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(2, 6)],  mgRatPreset));
		pCombatManager->addCharacter(0,  new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(1, 10)], mgFrogPreset));

		pCombatManager->addCharacter(7,  new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(1, 1)],  mgFrogPreset));
		pCombatManager->addCharacter(7,  new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(7, 5)],  mgFastRatPreset));

		pCombatManager->addCharacter(15, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(9, 1)],  mgFrogPreset));
		pCombatManager->addCharacter(15, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(3, 7)],  mgRatPreset));

		pCombatManager->addCharacter(20, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(11, 11)], mgFastRatPreset));
		pCombatManager->addCharacter(20, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(4,  11)], mgFastRatPreset));


		pGrid->mvpTiles[pGrid->getIndex(1, 4)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(2, 4)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(3, 4)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(0, 7)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(2, 7)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(3, 10)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(4, 10)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(5, 10)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(6, 10)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(7, 17)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(6, 2)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(6, 3)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(8, 3)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(10, 3)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(10, 4)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(10, 5)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(10, 6)]->setType(mgImpassiblePreset);

	}

	// MG LEVEL 4
	if (build)
	{
		mgLevelNumber = 4;
		pMGCurWorld->mvpLevels.push_back(new MiniGameLevel(mgLevelNumber, LevelData(GO_TO_MAIN_WORLD, GO_TO_MAIN_WORLD)));
		pMGCurLevel = pMGCurWorld->mvpLevels[mgLevelNumber];

		// STAGE 0
		mgStageNumber = 0;
		pMGCurLevel->mvpStages.push_back(new MiniGameStage(mgStageNumber));
		pMGCurStage = pMGCurLevel->mvpStages[mgStageNumber];
		pCombatManager = &pMGCurStage->mCombatManager;
		pGrid = &pMGCurStage->mGrid;

		pGrid->createGrid(8, 8);
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(3, 2)], mgLotusPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(3, 7)], mgEzraPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(7, 7)], mgBouncyRatPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(6, 1)], mgRatPreset));
		
		pCombatManager->addCharacter(4, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(1, 1)], mgBouncyRatPreset));
		pCombatManager->addCharacter(4, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(6, 7)], mgBouncyRatPreset));

		// STAGE 1
		mgStageNumber = 1;
		pMGCurLevel->mvpStages.push_back(new MiniGameStage(mgStageNumber));
		pMGCurStage = pMGCurLevel->mvpStages[mgStageNumber];
		pCombatManager = &pMGCurStage->mCombatManager;
		pGrid = &pMGCurStage->mGrid;

		pGrid->createGrid(10, 10);
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(6, 7)], mgLotusPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(1, 1)], mgEzraPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(2, 3)], mgBouncyFrogPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(6, 2)], mgBouncyRatPreset));

		pCombatManager->addCharacter(4, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(5, 1)], mgBouncyFrogPreset));
		pCombatManager->addCharacter(4, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(3, 8)], mgBouncyRatPreset));

		// STAGE 2
		mgStageNumber = 2;
		pMGCurLevel->mvpStages.push_back(new MiniGameStage(mgStageNumber));
		pMGCurStage = pMGCurLevel->mvpStages[mgStageNumber];
		pCombatManager = &pMGCurStage->mCombatManager;
		pGrid = &pMGCurStage->mGrid;

		pGrid->createGrid(10, 10);
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(6, 2)], mgLotusPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(4, 7)], mgEzraPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(1, 0)], mgBouncyFrogPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(3, 9)], mgBouncyRatPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(5, 0)], mgBouncyFrogPreset));

		pGrid->mvpTiles[pGrid->getIndex(1, 5)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(2, 6)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(3, 5)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(4, 6)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(5, 5)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(6, 6)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(7, 5)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(8, 6)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(9, 5)]->setType(mgImpassiblePreset);

	}

	// LEVEL 7
	if (build)
	{
		curLevelNumber = 7;
		playerStartingPosition = Vect2(100, 275);
		worldData.mpWorlds[curWorldNumber]->mvpLevels.push_back(new Level(curLevelNumber, playerStartingPosition, levelInfo, LevelData(curWorldNumber, curLevelNumber + 1)));
		pCurLevel = worldData.mpWorlds[curWorldNumber]->mvpLevels[curLevelNumber];
		pCurLevel->mArtFileName = "EarthWorld/earthWorldLevel7Background.bmp";

		//LEVEL BLOCK 1
		levelBlockX = 0;
		levelBlockY = 0;

		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,    1075,  700,   725,   levelBlockX, levelBlockY), preset			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1100, 1400,  700,   725,   levelBlockX, levelBlockY), bouncyPreset		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,    25,    25,    700,   levelBlockX, levelBlockY), preset			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,    2825,  0,     25,    levelBlockX, levelBlockY), solidPreset		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(875,  900,   25,    550,   levelBlockX, levelBlockY), preset			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1000, 1100,  525,   550,   levelBlockX, levelBlockY), preset			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(900,  1000,  400,   425,   levelBlockX, levelBlockY), preset			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1000, 1100,  275,   300,   levelBlockX, levelBlockY), preset			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1075, 1100,  200,   725,   levelBlockX, levelBlockY), preset			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1400, 1425,  25,    150,   levelBlockX, levelBlockY), preset			));
		pCurLevel->mvpPlatforms.push_back(new Gate(				CoordsX1X2Y1Y2(1400, 1425,  150,   300,   levelBlockX, levelBlockY), gatePreset		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1400, 1425,  300,   1200,  levelBlockX, levelBlockY), preset			));
		pCurLevel->mvpPlatforms.push_back(new Gate(				CoordsX1X2Y1Y2(1400, 1425,  1200,  1350,  levelBlockX, levelBlockY), gatePreset		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(25,   300,   525,   550,   levelBlockX, levelBlockY), preset			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1700, 1900,  400,   425,   levelBlockX, levelBlockY), bouncyPreset		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1425, 1625,  600,   625,   levelBlockX, levelBlockY), bouncyPreset		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1700, 1900,  800,   825,   levelBlockX, levelBlockY), bouncyPreset		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1425, 1625,  1000,  1025,  levelBlockX, levelBlockY), bouncyPreset		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1700, 1900,  1200,  1225,  levelBlockX, levelBlockY), bouncyPreset		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1900, 2000,  200,   225,   levelBlockX, levelBlockY), preset			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1900, 1925,  225,   1350,  levelBlockX, levelBlockY), preset			));
		pCurLevel->mvpPlatforms.push_back(new Gate(				CoordsX1X2Y1Y2(1900, 1925,  25,    200,   levelBlockX, levelBlockY), gatePreset		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1200, 1925,  1350,  1375,  levelBlockX, levelBlockY), preset			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1925, 2325,  1350,  1375,  levelBlockX, levelBlockY), bouncyPreset		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1100, 1200,  1350,  1375,  levelBlockX, levelBlockY), bouncyPreset		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(475,  1100,  1350,  1375,  levelBlockX, levelBlockY), preset			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1225, 1400,  1100,  1125,  levelBlockX, levelBlockY), spikePreset		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1200, 1225,  925,   1200,  levelBlockX, levelBlockY), wallJumpablePreset));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(600,  1225,  900,   925,   levelBlockX, levelBlockY), preset			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(975,  1000,  1150,  1350,  levelBlockX, levelBlockY), preset			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(500,  700,   1100,  1125,  levelBlockX, levelBlockY), preset			));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(625,  700,   925,   1000,  levelBlockX, levelBlockY), cratePreset		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(475,  500,   750,   1350,  levelBlockX, levelBlockY), preset			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(475,  1400,  725,   750,   levelBlockX, levelBlockY), solidPreset		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1925, 2290,  400,   425,   levelBlockX, levelBlockY), bouncyPreset		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1960, 2325,  750,   775,   levelBlockX, levelBlockY), bouncyPreset		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1925, 2095,  1100,  1125,  levelBlockX, levelBlockY), bouncyPreset		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2140, 2325,  1100,  1125,  levelBlockX, levelBlockY), bouncyPreset		));
		pCurLevel->mvpPlatforms.push_back(new Gate(				CoordsX1X2Y1Y2(2325, 2350,  25,    200,   levelBlockX, levelBlockY), gatePreset		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2325, 2500,  200,   225,   levelBlockX, levelBlockY), preset			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2325, 2350,  225,   1375,  levelBlockX, levelBlockY), preset			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2350, 2800,  1350,  1375,  levelBlockX, levelBlockY), preset			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2350, 2600,  600,   625,   levelBlockX, levelBlockY), spikePreset		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2400, 2800,  900,   925,   levelBlockX, levelBlockY), spikePreset		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2350, 2500,  1150,  1175,  levelBlockX, levelBlockY), spikePreset		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2800, 2825,  25,    1375,  levelBlockX, levelBlockY), preset			));

		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(500  + levelBlockX, 650  + levelBlockY), bouncyFrogPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(1300 + levelBlockX, 650  + levelBlockY), bouncyFrogPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(1800 + levelBlockX, 350  + levelBlockY), bouncyFrogPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(1600 + levelBlockX, 550  + levelBlockY), bouncyFrogPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(1800 + levelBlockX, 750  + levelBlockY), bouncyFrogPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(1600 + levelBlockX, 950  + levelBlockY), bouncyFrogPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(2000 + levelBlockX, 350  + levelBlockY), bouncyFrogPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(2000 + levelBlockX, 725  + levelBlockY), bouncyFrogPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(2200 + levelBlockX, 1050 + levelBlockY), bouncyFrogPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(2200 + levelBlockX, 1300 + levelBlockY), bouncyFrogPreset));

		pCurLevel->mvpAllCollectibles.push_back(new Collectible(		Vect2(600  + levelBlockX, 350  + levelBlockY), keyPreset));
		pCurLevel->mvpAllCollectibles.push_back(new Collectible(		Vect2(1825 + levelBlockX, 900  + levelBlockY), keyPreset));
		pCurLevel->mvpAllCollectibles.push_back(new Collectible(		Vect2(600  + levelBlockX, 1200 + levelBlockY), keyPreset));
		pCurLevel->mvpAllCollectibles.push_back(new Collectible(		Vect2(2000 + levelBlockX, 1200 + levelBlockY), keyPreset));
		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(			Vect2(1300 + levelBlockX, 1225 + levelBlockY)));
		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(			Vect2(1950 + levelBlockX, 125  + levelBlockY)));
		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(			Vect2(2400 + levelBlockX, 125  + levelBlockY)));
		pCurLevel->mvpAllCollectibles.push_back(new LotusCollectible(	Vect2(1300 + levelBlockX, 1060 + levelBlockY)));

		pCurLevel->mvpAllCollectibles.push_back(new EndOfLevelCollectible(Vect2(2700 + levelBlockX, 1200 + levelBlockY), endOfLevelPresetV));

	}

	// LEVEL 8 (--> OPT MG 5)
	if (build)
	{
		mgLevelNumber = 5;
		mgStageNumber = 0;

		curLevelNumber = 8;
		playerStartingPosition = Vect2(1100, 275);
		worldData.mpWorlds[curWorldNumber]->mvpLevels.push_back(new Level(curLevelNumber, playerStartingPosition, levelInfo, LevelData(curWorldNumber, curLevelNumber + 1)));
		pCurLevel = worldData.mpWorlds[curWorldNumber]->mvpLevels[curLevelNumber];
		pCurLevel->mArtFileName = "EarthWorld/earthWorldLevel8Background.bmp";

		//LEVEL BLOCK 1
		levelBlockX = 1000;
		levelBlockY = 0;

		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,    1825,  600,   625,   levelBlockX, levelBlockY), solidPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,    2525,  0,     25,    levelBlockX, levelBlockY), solidPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,    25,    0,     1000,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,    25,    1125,  1525,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(25,   150,   350,   375,   levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1000, 1025,  375,   600,   levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(850,  1175,  350,   375,   levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1400, 1425,  25,    400,   levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1800, 1825,  375,   825,   levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1650, 2275,  350,   375,   levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2500, 2525,  25,    1725,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2175, 2500,  575,   600,   levelBlockX, levelBlockY), spikePreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1825, 2250,  800,   825,   levelBlockX, levelBlockY), spikePreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(300,  1300,  1100,  1125,  levelBlockX, levelBlockY), spikePreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(250,  275,   625,   950,   levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1300, 2525,  1100,  1125,  levelBlockX, levelBlockY), solidPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1000, 1400,  925,   950,   levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(400,  800,   925,   950,   levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(100,  225,   1100,  1225,  levelBlockX, levelBlockY), cratePreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(25,   500,   1500,  1525,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(75,   350,   1325,  1350,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(200,  300,   1400,  1500,  levelBlockX, levelBlockY), cratePreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(475,  500,   1525,  1725,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(500,  700,   1700,  1725,  levelBlockX, levelBlockY), spikePreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(700,  725,   1375,  1725,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(550,  575,   1125,  1350,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(700,  1100,  1350,  1375,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1300, 1900,  1350,  1375,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2200, 2500,  1400,  1425,  levelBlockX, levelBlockY), solidPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2100, 2125,  1125,  1525,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2100, 2500,  1525,  1550,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(725,  2500,  1700,  1725,  levelBlockX, levelBlockY), spikePreset 			));

		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2( 600 + levelBlockX,  525 + levelBlockY), bouncyFrogPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(1400 + levelBlockX,  525 + levelBlockY), bouncyFrogPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(1800 + levelBlockX,  300 + levelBlockY), fastRatPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(1300 + levelBlockX,  850 + levelBlockY), ratPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2( 500 + levelBlockX,  850 + levelBlockY), ratPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(1700 + levelBlockX, 1275 + levelBlockY), fastRatPreset));

		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(Vect2(1900   + levelBlockX, 250  + levelBlockY)));
		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(Vect2(375    + levelBlockX, 1400 + levelBlockY)));
		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(Vect2(400    + levelBlockX, 750  + levelBlockY)));

		pCurLevel->mvpAllCollectibles.push_back(new MiniGameLevelCollectible(Vect2(2150 + levelBlockX, 1425 + levelBlockY), CMiniGameLevelPreset(EEntityCharacterTypes_E_BOUNCY_FROG, LevelData(mgWorldNumber, mgLevelNumber, mgStageNumber))));
		pCurLevel->mvpAllCollectibles.push_back(new EndOfLevelCollectible(Vect2(2350 + levelBlockX, 1275 + levelBlockY), endOfLevelPresetV));

		//LEVEL BLOCK 2 SECRET
		levelBlockX = 0; 
		levelBlockY = 0;

		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(650,  1000,  1150,  1175,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(925,  1000,  1075,  1150,  levelBlockX, levelBlockY), cratePreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(850,  900,   980,   1000,  levelBlockX, levelBlockY), spikePreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(675,  775,   980,   1000,  levelBlockX, levelBlockY), spikePreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(900,  1000,  975,   1000,  levelBlockX, levelBlockY), solidPreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(650,  675,   675,   1150,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(675,  1000,  825,   850,   levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(650,  1000,  650,   675,   levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(325,  1000,  400,   425,   levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(325,  350,   425,   1700,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(325,  775,   1700,  1725,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(450,  650,   700,   725,   levelBlockX, levelBlockY), spikePreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(350,  550,   900,   925,   levelBlockX, levelBlockY), spikePreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(450,  650,   1100,  1125,  levelBlockX, levelBlockY), spikePreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(750,  775,   1175,  1300,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(750,  775,   1400,  1700,  levelBlockX, levelBlockY), wallJumpablePreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(775,  1000,  1275,  1300,  levelBlockX, levelBlockY), preset	 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(775,  1000,  1500,  1525,  levelBlockX, levelBlockY), bouncyPreset 			));

		pCurLevel->mvpAllCollectibles.push_back(new LotusCollectible(Vect2(850 + levelBlockX, 1200 + levelBlockY)));
	}

	// MG LEVEL 5
	if (build)
	{
		pMGCurWorld->mvpLevels.push_back(new MiniGameLevel(mgLevelNumber, LevelData(GO_TO_MAIN_WORLD, GO_TO_MAIN_WORLD)));
		pMGCurLevel = pMGCurWorld->mvpLevels[mgLevelNumber];

		// STAGE 0
		mgStageNumber = 0;
		pMGCurLevel->mvpStages.push_back(new MiniGameStage(mgStageNumber));
		pMGCurStage = pMGCurLevel->mvpStages[mgStageNumber];
		pCombatManager = &pMGCurStage->mCombatManager;
		pGrid = &pMGCurStage->mGrid;

		pGrid->createGrid(12, 12);
		pCombatManager->addCharacter(0,  new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(3, 2)],  mgLotusPreset));
		pCombatManager->addCharacter(0,  new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(3, 5)],  mgEzraPreset));
		pCombatManager->addCharacter(0,  new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(1, 8)],  mgRatPreset));
		pCombatManager->addCharacter(0,  new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(5, 1)],  mgRatPreset));
		pCombatManager->addCharacter(0,  new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(6, 7)],  mgBouncyRatPreset));

		pGrid->mvpTiles[pGrid->getIndex(2, 2)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(2, 5)]->setType(mgImpassiblePreset);

		// STAGE 1
		mgStageNumber = 1;
		pMGCurLevel->mvpStages.push_back(new MiniGameStage(mgStageNumber));
		pMGCurStage = pMGCurLevel->mvpStages[mgStageNumber];
		pCombatManager = &pMGCurStage->mCombatManager;
		pGrid = &pMGCurStage->mGrid;

		pGrid->createGrid(12, 12);
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(3, 4)], mgLotusPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(5, 4)], mgEzraPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(8, 6)], mgRatPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(2, 1)], mgFrogPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(1, 7)], mgBouncyRatPreset));

		pCombatManager->addCharacter(5, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(7, 1)], mgBouncyRatPreset));

		pGrid->mvpTiles[pGrid->getIndex(4, 2)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(4, 3)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(4, 4)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(4, 5)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(4, 6)]->setType(mgImpassiblePreset);

		// STAGE 2
		mgStageNumber = 2;
		pMGCurLevel->mvpStages.push_back(new MiniGameStage(mgStageNumber));
		pMGCurStage = pMGCurLevel->mvpStages[mgStageNumber];
		pCombatManager = &pMGCurStage->mCombatManager;
		pGrid = &pMGCurStage->mGrid;

		pGrid->createGrid(16, 16);
		pCombatManager->addCharacter(0,  new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(7,  6)],  mgLotusPreset));
		pCombatManager->addCharacter(0,  new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(4,  11)], mgEzraPreset));
		pCombatManager->addCharacter(0,  new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(5,  2)],  mgRatPreset));
		pCombatManager->addCharacter(0,  new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(10, 2)],  mgBouncyRatPreset));
		pCombatManager->addCharacter(0,  new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(3,  11)], mgBouncyFrogPreset));

		pCombatManager->addCharacter(3,  new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(6,  9)],  mgRatPreset));
		
		pCombatManager->addCharacter(6,  new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(6,  13)], mgBouncyFrogPreset));
		pCombatManager->addCharacter(6,  new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(6,  9)],  mgRatPreset));

		pCombatManager->addCharacter(9,  new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(7,  0)],  mgRatPreset));

		pCombatManager->addCharacter(15, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(12, 1)],  mgBouncyFrogPreset));

		pCombatManager->addCharacter(20, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(11, 14)], mgFastRatPreset));

		pCombatManager->addCharacter(26, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(14, 13)], mgRatPreset));

		pCombatManager->addCharacter(30, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(10, 8)],  mgRatPreset));

		pGrid->mvpTiles[pGrid->getIndex(0,  5)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(2,  1)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(3,  10)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(5,  12)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(8,  5)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(8,  6)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(9,  1)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(11, 8)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(13, 14)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(13, 5)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(13, 12)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(14, 2)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(14, 9)]->setType(mgImpassiblePreset);
	}

	// LEVEL 9
	if (build)
	{
		curLevelNumber = 9;
		playerStartingPosition = Vect2(100, 1200);
		worldData.mpWorlds[curWorldNumber]->mvpLevels.push_back(new Level(curLevelNumber, playerStartingPosition, levelInfo, LevelData(curWorldNumber, curLevelNumber + 1)));
		pCurLevel = worldData.mpWorlds[curWorldNumber]->mvpLevels[curLevelNumber];
		pCurLevel->mArtFileName = "EarthWorld/earthWorldLevel9Background.bmp";


		//LEVEL BLOCK FROG SHROOM
		levelBlockX = 0;
		levelBlockY = 525;

		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(0,    25,    0,      800,   levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(0,    350,   800,    825,   levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(175,  350,   300,    325,   levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(175,  200,   325,    700,   levelBlockX, levelBlockY), wallJumpablePreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(325,  350,   325,    650,   levelBlockX, levelBlockY), wallJumpablePreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(325,  350,   650,    800,   levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(350,  800,   800,    825,   levelBlockX, levelBlockY), bouncyPreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(550,  575,   25,     400,   levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(800,  825,   0,      250,   levelBlockX, levelBlockY), wallJumpablePreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(800,  825,   400,    825,   levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(0,    800,   0,      25,    levelBlockX, levelBlockY), preset 						));

		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(700 + levelBlockX,   700 + levelBlockY), bouncyFrogPreset	 ));

		//LEVEL BLOCK FROCODILE
		int levelBlockX = 800;
		int levelBlockY = 100;

		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(-800, -775,    0,      425,   levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(-775, 1100,    0,      25,    levelBlockX, levelBlockY), solidPreset					));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(-250, 1125,    825,    850,   levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(0,    25,      25,     250,   levelBlockX, levelBlockY), wallJumpablePreset			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(150,  175,     625,    825,   levelBlockX, levelBlockY), wallJumpablePreset			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(175,  200,     625,    825,   levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(150,  175,     25,     500,   levelBlockX, levelBlockY), wallJumpablePreset			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(175,  200,     25,     500,   levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(350,  450,     650,    675,   levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(525,  625,     525,    550,   levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(725,  825,     450,    475,   levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(625,  725,     325,    350,   levelBlockX, levelBlockY), bouncyPreset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(200,  625,     325,    350,   levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(600,  625,     200,    325,   levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1100, 1125,    -75,    700,   levelBlockX, levelBlockY), wallJumpablePreset			));
		pCurLevel->mvpPlatforms.push_back(new Gate(			  CoordsX1X2Y1Y2(1100, 1125,    700,    825,   levelBlockX, levelBlockY), gatePreset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(950,  975,     200,    825,   levelBlockX, levelBlockY), wallJumpablePreset			));
		pCurLevel->mvpPlatforms.push_back(new Gate(			  CoordsX1X2Y1Y2(900,  925,     25,     175,   levelBlockX, levelBlockY), gatePreset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(800,  975,     175,    200,   levelBlockX, levelBlockY), preset 						));

		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(-500 + levelBlockX, 100 + levelBlockY), bouncyRatPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2( 800 + levelBlockX, 775 + levelBlockY), frogPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2( 200 + levelBlockX, 250 + levelBlockY), frogPreset));

		pCurLevel->mvpAllCollectibles.push_back(new Collectible(Vect2(-600 + levelBlockX,   150 + levelBlockY), keyPreset));
		pCurLevel->mvpAllCollectibles.push_back(new Collectible(Vect2(250  + levelBlockX,   100 + levelBlockY), keyPreset));
		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(Vect2(    75 + levelBlockX,   700 + levelBlockY)));


		//LEVEL BLOCK CRATE
		levelBlockX = 1925;
		levelBlockY = 0;

		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(-25,  1400,    0,        25,    levelBlockX, levelBlockY), solidPreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(675,  700,     450,      775,   levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,    800,     925,      950,   levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(800,  900,     925,      950,   levelBlockX, levelBlockY), bouncyPreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(200,  675,     700,      725,   levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(700,  800,     750,      775,   levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(800,  900,     750,      775,   levelBlockX, levelBlockY), bouncyPreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,    500,     475,      500,   levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(700,  800,     575,      600,   levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(800,  900,     575,      600,   levelBlockX, levelBlockY), bouncyPreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(675,  925,     425,      450,   levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,    300,     300,      325,   levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(200,  275,     225,      300,   levelBlockX, levelBlockY), cratePreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(900,  925,     450,      950,   levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(925,  950,     25,       300,   levelBlockX, levelBlockY), wallJumpablePreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(925,  950,     425,      1600,  levelBlockX, levelBlockY), wallJumpablePreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1075, 1400,    150,      175,   levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1375, 1400,    25,       150,   levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Gate(				CoordsX1X2Y1Y2(1225, 1250,    25,       150,   levelBlockX, levelBlockY), gatePreset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1075, 1100,    175,      1500,  levelBlockX, levelBlockY), wallJumpablePreset 			));

		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(Vect2(200 + levelBlockX,   825 + levelBlockY)));
		pCurLevel->mvpAllCollectibles.push_back(new EndOfLevelCollectible(Vect2(1300 + levelBlockX, 50 + levelBlockY), endOfLevelPresetV));

		//LEVEL BLOCK SPIKES
		levelBlockX = 800;
		levelBlockY = 950;

		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(25,   2050,    0,          25,     levelBlockX, levelBlockY), solidPreset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(0,    1600,    800,        825,    levelBlockX, levelBlockY), lavaPreset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1600, 2425,    800,        825,    levelBlockX, levelBlockY), solidPreset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(2400, 2425,    550,        800,    levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(2225, 2425,    525,        550,    levelBlockX, levelBlockY), solidPreset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1600, 1625,    650,        800,    levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1600, 1625,    25,         425,    levelBlockX, levelBlockY), solidPreset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(2175, 2275,    675,        700,    levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1400, 1625,    625,        650,    levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1350, 1400,    625,        650,    levelBlockX, levelBlockY), lavaPreset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1000, 1125,    525,        550,    levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1125, 1225,    525,        550,    levelBlockX, levelBlockY), lavaPreset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1225, 1300,    525,        550,    levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(600,  775,     425,        450,    levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(775,  825,     425,        450,    levelBlockX, levelBlockY), lavaPreset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(825,  900,     425,        450,    levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(300,  500,     350,        375,    levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(200,  350,     225,        250,    levelBlockX, levelBlockY), lavaPreset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(550,  650,     225,        250,    levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(750,  775,     150,        275,    levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(725,  750,     200,        250,    levelBlockX, levelBlockY), lavaPreset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(950,  1050,    225,        250,    levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1050, 1250,    225,        250,    levelBlockX, levelBlockY), spikePreset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1250, 1450,    225,        250,    levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1400, 1575,    400,        425,    levelBlockX, levelBlockY), lavaPreset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(0,    25,      400,        800,    levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1725, 1975,    525,        550,    levelBlockX, levelBlockY), preset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(475,  500,     375,        800,    levelBlockX, levelBlockY), wallJumpablePreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(300,  325,     375,        500,    levelBlockX, levelBlockY), wallJumpablePreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(300,  320,     500,        600,    levelBlockX, levelBlockY), lavaPreset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(200,  300,     475,        500,    levelBlockX, levelBlockY), lavaPreset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(75,   150,     600,        625,    levelBlockX, levelBlockY), lavaPreset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(275,  350,     750,        775,    levelBlockX, levelBlockY), bouncyPreset 				));

		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(1800 + levelBlockX,   700 + levelBlockY), frogPreset	 ));

		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(Vect2(  1800 + levelBlockX,  325 + levelBlockY)));
		pCurLevel->mvpAllCollectibles.push_back(new Collectible(Vect2(1500 + levelBlockX,  225 + levelBlockY), keyPreset));
		pCurLevel->mvpAllCollectibles.push_back(new LotusCollectible(Vect2(375 + levelBlockX, 425 + levelBlockY)));
	}

	// LEVEL 10 (--> MG 6)
	if (build)
	{
		mgLevelNumber = 6;
		mgStageNumber = 0;

		curLevelNumber = 10;
		playerStartingPosition = Vect2(50, 275);
		worldData.mpWorlds[curWorldNumber]->mvpLevels.push_back(new Level(curLevelNumber, playerStartingPosition, levelInfo, LevelData(curWorldNumber, curLevelNumber + 1)));
		pCurLevel = worldData.mpWorlds[curWorldNumber]->mvpLevels[curLevelNumber];
		pCurLevel->mArtFileName = "EarthWorld/earthWorldLevel10Background.bmp";


		//LEVEL BLOCK 1
		levelBlockX = 0;
		levelBlockY = 0;

		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,    2225,  0,     25,    levelBlockX, levelBlockY), solidPreset				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(25,   1000,  800,   825,   levelBlockX, levelBlockY), solidPreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1000, 1900,  800,   825,   levelBlockX, levelBlockY), spikePreset				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,    25,    25,    1725,  levelBlockX, levelBlockY), preset					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(300,  500,   650,   675,   levelBlockX, levelBlockY), preset					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(25,   325,   525,   550,   levelBlockX, levelBlockY), preset					));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(100,  200,   425,   525,   levelBlockX, levelBlockY), cratePreset				));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(200,  300,   425,   525,   levelBlockX, levelBlockY), cratePreset				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(500,  700,   425,   450,   levelBlockX, levelBlockY), preset					));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(550,  650,   325,   425,   levelBlockX, levelBlockY), cratePreset				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(700,  725,   25,    450,   levelBlockX, levelBlockY), preset					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1100, 1400,  575,   600,   levelBlockX, levelBlockY), preset					));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(1175, 1275,  475,   575,   levelBlockX, levelBlockY), cratePreset				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1400, 1425,  25,    600,   levelBlockX, levelBlockY), preset					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2200, 2225,  25,    1425,  levelBlockX, levelBlockY), preset					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(25,   150,   1400,  1425,  levelBlockX, levelBlockY), preset					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(200,  2200,  1400,  1425,  levelBlockX, levelBlockY), preset					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1875, 1900,  825,   1200,  levelBlockX, levelBlockY), preset					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1700, 1725,  1000,  1400,  levelBlockX, levelBlockY), wallJumpablePreset		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1500, 1525,  1250,  1400,  levelBlockX, levelBlockY), preset					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1300, 1325,  1250,  1400,  levelBlockX, levelBlockY), preset					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(300,  400,   1250,  1275,  levelBlockX, levelBlockY), preset					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(25,   100,   1125,  1150,  levelBlockX, levelBlockY), preset					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(135,  300,   1125,  1150,  levelBlockX, levelBlockY), preset					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(335,  500,   1125,  1150,  levelBlockX, levelBlockY), preset					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(535,  700,   1125,  1150,  levelBlockX, levelBlockY), preset					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(735,  900,   1125,  1150,  levelBlockX, levelBlockY), preset					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(875,  900,   825,   1150,  levelBlockX, levelBlockY), preset					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(25,   800,   1700,  1725,  levelBlockX, levelBlockY), preset					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(800,  1000,  1700,  1725,  levelBlockX, levelBlockY), bouncyPreset				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1000, 2000,  1700,  1725,  levelBlockX, levelBlockY), preset					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1000, 1025,  1425,  1450,  levelBlockX, levelBlockY), preset					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1000, 1025,  1575,  1700,  levelBlockX, levelBlockY), preset					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1400, 1425,  1525,  1700,  levelBlockX, levelBlockY), preset					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1800, 1825,  1425,  1575,  levelBlockX, levelBlockY), preset					));
		pCurLevel->mvpPlatforms.push_back(new Gate(				CoordsX1X2Y1Y2(1800, 1825,  1575,  1700,  levelBlockX, levelBlockY), gatePreset				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2000, 2025,  1425,  1725,  levelBlockX, levelBlockY), preset					));

		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(1400 + levelBlockX, 1200 + levelBlockY), frogPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(500  + levelBlockX, 1075 + levelBlockY), frogPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(200  + levelBlockX, 1200 + levelBlockY), frogPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(1200 + levelBlockX, 1600 + levelBlockY), bouncyRatPreset));

		pCurLevel->mvpAllCollectibles.push_back(new Collectible(Vect2(     50   + levelBlockX,  1050 + levelBlockY), keyPreset));
		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(Vect2(		 2100 + levelBlockX,  1325 + levelBlockY)));
		pCurLevel->mvpAllCollectibles.push_back(new LotusCollectible(Vect2(1800 + levelBlockX,  450  + levelBlockY)));
		pCurLevel->mvpAllCollectibles.push_back(new MiniGameLevelCollectible(Vect2(1875 + levelBlockX, 1600 + levelBlockY), CMiniGameLevelPreset(EEntityCharacterTypes_E_FROG, LevelData(mgWorldNumber, mgLevelNumber, mgStageNumber))));
		pCurLevel->mvpAllCollectibles.push_back(new EndOfLevelCollectible(Vect2(1900 + levelBlockX, 1500 + levelBlockY), endOfLevelPresetV));
	}

	throwProjectileAllowed			= true;
	levelInfo =  LevelInfo(doubleJumpAllowed, throwProjectileAllowed, throwDownwardProjectileAllowed, slashAllowed, mustKillAllEnemies);

	// MG LEVEL 6
	if (build)
	{
		pMGCurWorld->mvpLevels.push_back(new MiniGameLevel(mgLevelNumber, LevelData(GO_TO_MAIN_WORLD, GO_TO_MAIN_WORLD)));
		pMGCurLevel = pMGCurWorld->mvpLevels[mgLevelNumber];

		// STAGE 0
		mgStageNumber = 0;
		pMGCurLevel->mvpStages.push_back(new MiniGameStage(mgStageNumber));
		pMGCurStage = pMGCurLevel->mvpStages[mgStageNumber];
		pCombatManager = &pMGCurStage->mCombatManager;
		pGrid = &pMGCurStage->mGrid;

		pGrid->createGrid(12, 12);
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(1, 8)],  mgLotusPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(3, 11)], mgEzraPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(1, 2)],  mgRatPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(5, 9)],  mgBouncyFrogPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(4, 0)],  mgFastRatPreset));

		pCombatManager->addCharacter(4, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(5, 1)],  mgFrogPreset));

		pCombatManager->addCharacter(8, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(3, 6)],  mgBouncyFrogPreset));
		pCombatManager->addCharacter(8, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(6, 11)], mgFrogPreset));
		
		pCombatManager->addCharacter(14, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(10, 6)], mgRatPreset));

		pCombatManager->addCharacter(18, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(11, 10)], mgFastRatPreset));

		pGrid->mvpTiles[pGrid->getIndex(1, 9)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(2, 8)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(4, 9)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(4, 10)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(4, 11)]->setType(mgImpassiblePreset);

		// STAGE 1
		mgStageNumber = 1;
		pMGCurLevel->mvpStages.push_back(new MiniGameStage(mgStageNumber));
		pMGCurStage = pMGCurLevel->mvpStages[mgStageNumber];
		pCombatManager = &pMGCurStage->mCombatManager;
		pGrid = &pMGCurStage->mGrid;

		pGrid->createGrid(10, 10);
		pCombatManager->addCharacter(0,  new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(2,  1)],  mgLotusPreset));
		pCombatManager->addCharacter(0,  new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(8,  9)],  mgEzraPreset));
		pCombatManager->addCharacter(0,  new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(4,  0)],  mgBouncyRatPreset));
		pCombatManager->addCharacter(0,  new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(0,  8)],  mgBouncyFrogPreset));
		pCombatManager->addCharacter(0,  new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(2,  9)],  mgBouncyFrogPreset));

		pCombatManager->addCharacter(4,  new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(1,  1)],  mgRatPreset));

		pCombatManager->addCharacter(8,  new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(2,  3)],  mgBouncyRatPreset));
		pCombatManager->addCharacter(8,  new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(8,  2)],  mgRatPreset));

		pGrid->mvpTiles[pGrid->getIndex(0, 2)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(1, 2)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(2, 2)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(3, 3)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(4, 4)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(5, 4)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(6, 4)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(7, 4)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(8, 4)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(9, 4)]->setType(mgImpassiblePreset);

		// STAGE 2
		mgStageNumber = 2;
		pMGCurLevel->mvpStages.push_back(new MiniGameStage(mgStageNumber));
		pMGCurStage = pMGCurLevel->mvpStages[mgStageNumber];
		pCombatManager = &pMGCurStage->mCombatManager;
		pGrid = &pMGCurStage->mGrid;

		pGrid->createGrid(10, 16);
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(3, 8)],  mgLotusPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(2, 10)], mgEzraPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(1, 2)],  mgFastRatPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(5, 1)],  mgFastRatPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(4, 3)],  mgFrogPreset));

		pCombatManager->addCharacter(4, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(8, 4)],  mgFastRatPreset));

		pCombatManager->addCharacter(8, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(8, 14)], mgFrogPreset));

		pGrid->mvpTiles[pGrid->getIndex(1, 4)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(3, 2)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(4, 2)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(3, 4)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(5, 6)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(5, 8)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(7, 14)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(7, 8)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(8, 10)]->setType(mgImpassiblePreset);
	}

	// LEVEL 11
	if (build)
	{
		curLevelNumber = 11;
		playerStartingPosition = Vect2(150, 275);
		worldData.mpWorlds[curWorldNumber]->mvpLevels.push_back(new Level(curLevelNumber, playerStartingPosition, levelInfo, LevelData(curWorldNumber, curLevelNumber + 1)));
		pCurLevel = worldData.mpWorlds[curWorldNumber]->mvpLevels[curLevelNumber];
		pCurLevel->mArtFileName = "EarthWorld/earthWorldLevel11Background.bmp";


		//LEVEL BLOCK 1
		levelBlockX = 0;
		levelBlockY = 0;

		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(25,   1325,  500,   525,   levelBlockX, levelBlockY), solidPreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(0,    25,    25,    1525,  levelBlockX, levelBlockY), preset	 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1300, 1325,  25,    375,   levelBlockX, levelBlockY), preset	 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(0,    1325,  0,     25,    levelBlockX, levelBlockY), solidPreset 				));
		pCurLevel->mvpPlatforms.push_back(new Target(		  CoordsX1X2Y1Y2(1100, 1150,  400,   450,   levelBlockX, levelBlockY), targetPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Gate(			  CoordsX1X2Y1Y2(1300, 1325,  375,   500,   levelBlockX, levelBlockY), targetGatePreset 		));

		//LEVEL BLOCK 2
		levelBlockX = 1325;
		levelBlockY = 0;

		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(0,    1025,  500,   525,   levelBlockX, levelBlockY), solidPreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1000, 1025,  25,    350,   levelBlockX, levelBlockY), preset	 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(0,    1025,  0,     25,    levelBlockX, levelBlockY), solidPreset 				));
		pCurLevel->mvpPlatforms.push_back(new Target(		  CoordsX1X2Y1Y2(800,  850,   300,   350,   levelBlockX, levelBlockY), targetPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Target(		  CoordsX1X2Y1Y2(800,  850,   400,   450,   levelBlockX, levelBlockY), targetPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Gate(			  CoordsX1X2Y1Y2(1000, 1025,  350,   500,   levelBlockX, levelBlockY), targetGatePreset 		));

		//LEVEL BLOCK 3
		levelBlockX = 2350;
		levelBlockY = 325;

		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(0,    700,   0,    25,   levelBlockX, levelBlockY), solidPreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(0,    500,   175,  200,  levelBlockX, levelBlockY), solidPreset 				));
		pCurLevel->mvpPlatforms.push_back(new Gate(			  CoordsX1X2Y1Y2(300,  325,   25,   175,  levelBlockX, levelBlockY), targetGatePreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(675,  700,   25,   700,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(475,  500,   200,  500,  levelBlockX, levelBlockY), preset 					));

		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(Vect2(  375 + levelBlockX,  100 + levelBlockY)));

		//LEVEL BLOCK 4
		levelBlockX = 1100;
		levelBlockY = 525;

		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(0,    25,    0,     350,   levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Gate(			  CoordsX1X2Y1Y2(0,    25,    375,   500,   levelBlockX, levelBlockY), targetGatePreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(0,    1350,  500,   525,   levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1350, 1550,  500,   525,   levelBlockX, levelBlockY), bouncyPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1550, 1950,  500,   525,   levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Target(		  CoordsX1X2Y1Y2(900,  950,   200,   250,   levelBlockX, levelBlockY), targetPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Target(		  CoordsX1X2Y1Y2(900,  950,   300,   350,   levelBlockX, levelBlockY), targetPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(875,  900,   0,     325,   levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Gate(			  CoordsX1X2Y1Y2(875,  900,   350,   500,   levelBlockX, levelBlockY), targetGatePreset 		));
		pCurLevel->mvpPlatforms.push_back(new Gate(			  CoordsX1X2Y1Y2(775,  800,   350,   500,   levelBlockX, levelBlockY), targetGatePreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(775,  900,   325,   350,   levelBlockX, levelBlockY), solidPreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(300,  425,   250,   275,   levelBlockX, levelBlockY), bouncyPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Target(		  CoordsX1X2Y1Y2(450,  485,   75,    105,   levelBlockX, levelBlockY), targetPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Target(		  CoordsX1X2Y1Y2(100,  135,   100,   135,   levelBlockX, levelBlockY), targetPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Target(		  CoordsX1X2Y1Y2(225,  260,   375,   410,   levelBlockX, levelBlockY), targetPreset 			));

		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(400 + levelBlockX,   450 + levelBlockY), bouncyFrogPreset));

		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(Vect2(  950 + levelBlockX,  400 + levelBlockY)));

		//LEVEL BLOCK 5
		levelBlockX = 0;
		levelBlockY = 525;

		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(0,      1100,    1000,    1025,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(300,    325,     350,     525,   levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(325,    525,     500,     525,   levelBlockX, levelBlockY), bouncyPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(525,    1100,    500,     525,   levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Gate(			  CoordsX1X2Y1Y2(1000,   1025,    375,     500,   levelBlockX, levelBlockY), targetGatePreset 		));
		pCurLevel->mvpPlatforms.push_back(new Gate(			  CoordsX1X2Y1Y2(900,    925,     375,     500,   levelBlockX, levelBlockY), targetGatePreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(900,    1125,    350,     375,   levelBlockX, levelBlockY), solidPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Target(		  CoordsX1X2Y1Y2(1000,   1050,    200,     250,   levelBlockX, levelBlockY), targetPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(850,    1000,    875,     900,   levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1075,   1100,    525,     800,   levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1075,   1100,    825,     850,   levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Gate(			  CoordsX1X2Y1Y2(1075,   1100,    850,     1000,  levelBlockX, levelBlockY), targetGatePreset 		));

		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(Vect2(  800 + levelBlockX,  400 + levelBlockY)));


		//LEVEL BLOCK 6
		levelBlockX = 1100;
		levelBlockY = 1025;

		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(0,      900,     500,    525,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(900,    1000,    500,    525,  levelBlockX, levelBlockY), bouncyPreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1000,   1425,    500,    525,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(0,      325,     325,    350,  levelBlockX, levelBlockY), solidPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Gate(			  CoordsX1X2Y1Y2(100,    125,     350,    500,  levelBlockX, levelBlockY), targetGatePreset 	));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(300,    325,     25,     325,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Target(		  CoordsX1X2Y1Y2(150,    200,     275,    325,  levelBlockX, levelBlockY), targetPreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(325,    550,     300,    325,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(550,    575,     25,     225,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(575,    800,     200,    225,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1100,   1200,    375,    400,  levelBlockX, levelBlockY), bouncyPreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1400,   1425,    25,     250,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1400,   1425,    325,    500,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1400,   1700,    300,    325,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1700,   1725,    25,     325,  levelBlockX, levelBlockY), preset 				));

		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2( 250 + levelBlockX, 250 + levelBlockY), ratPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2( 400 + levelBlockX, 250 + levelBlockY), ratPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2( 700 + levelBlockX, 150 + levelBlockY), ratPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(1500 + levelBlockX, 250 + levelBlockY), ratPreset	));

		pCurLevel->mvpAllCollectibles.push_back(new EndOfLevelCollectible(Vect2(1300 + levelBlockX, 400 + levelBlockY), endOfLevelPresetV));
	}

	// LEVEL 12
	if (build)
	{
		mgLevelNumber = 7;
		mgStageNumber = 0;

		curLevelNumber = 12;
		playerStartingPosition = Vect2(150, 1800);
		worldData.mpWorlds[curWorldNumber]->mvpLevels.push_back(new Level(curLevelNumber, playerStartingPosition, levelInfo, LevelData(curWorldNumber, curLevelNumber + 1)));
		pCurLevel = worldData.mpWorlds[curWorldNumber]->mvpLevels[curLevelNumber];
		pCurLevel->mArtFileName = "EarthWorld/earthWorldLevel12Background.bmp";

		//LEVEL BLOCK 1
		levelBlockX = 0;
		levelBlockY = 1225;

		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,    200,   775,   800,   levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(25,   1400,  800,   825,   levelBlockX, levelBlockY), solidPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,    25,    25,    1825,  levelBlockX, levelBlockY), preset				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,    1400,  0,     25,    levelBlockX, levelBlockY), solidPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1375, 1400,  25,    650,   levelBlockX, levelBlockY), preset				));
		pCurLevel->mvpPlatforms.push_back(new Gate(				CoordsX1X2Y1Y2(1375, 1400,  650,   800,   levelBlockX, levelBlockY), targetGatePreset		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(300,  700,   550,   575,   levelBlockX, levelBlockY), preset	 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(800,  900,   425,   450,   levelBlockX, levelBlockY), bouncyPreset	 		));
		pCurLevel->mvpPlatforms.push_back(new Target(			CoordsX1X2Y1Y2(1300, 1350,  275,   325,   levelBlockX, levelBlockY), targetPreset	 		));
		pCurLevel->mvpPlatforms.push_back(new Target(			CoordsX1X2Y1Y2(1275, 1350,  400,   475,   levelBlockX, levelBlockY), targetPreset			));
		pCurLevel->mvpPlatforms.push_back(new Target(			CoordsX1X2Y1Y2(1300, 1350,  525,   575,   levelBlockX, levelBlockY), targetPreset	 		));

		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(800 + levelBlockX, 750 + levelBlockY), bouncyRatPreset	));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(500 + levelBlockX, 500 + levelBlockY), ratPreset		));

		//LEVEL BLOCK 2
		levelBlockX = 1400;
		levelBlockY = 1225;

		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(-5,   325,   625,   650,   levelBlockX, levelBlockY), solidPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Gate(			  CoordsX1X2Y1Y2(100,  125,   650,   800,   levelBlockX, levelBlockY), targetGatePreset		));
		pCurLevel->mvpPlatforms.push_back(new Gate(			  CoordsX1X2Y1Y2(300,  325,   650,   800,   levelBlockX, levelBlockY), targetGatePreset		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(0,    1100,  800,   825,   levelBlockX, levelBlockY), solidPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(0,    75,    0,     25,    levelBlockX, levelBlockY), solidPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(300,  500,   0,     25,    levelBlockX, levelBlockY), preset	 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(500,  1525,  0,     25,    levelBlockX, levelBlockY), solidPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(0,    150,   450,   475,   levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1100, 1125,  350,   1150,  levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Gate(			  CoordsX1X2Y1Y2(1100, 1125,  1150,  1300,  levelBlockX, levelBlockY), gatePreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(250,  700,   325,   350,   levelBlockX, levelBlockY), preset				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(800,  825,   25,    325,   levelBlockX, levelBlockY), lavaPreset			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(625,  950,   450,   475,   levelBlockX, levelBlockY), preset				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(850,  1200,  325,   350,   levelBlockX, levelBlockY), preset				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1500, 1525,  25,    1300,  levelBlockX, levelBlockY), lavaPreset			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1125, 1300,  450,   475,   levelBlockX, levelBlockY), lavaPreset			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1300, 1500,  700,   725,   levelBlockX, levelBlockY), lavaPreset			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1125, 1350,  1000,  1025,  levelBlockX, levelBlockY), lavaPreset			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1450, 1500,  1000,  1025,  levelBlockX, levelBlockY), lavaPreset			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(200,  400,   150,   175,   levelBlockX, levelBlockY), preset	 			));

		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2( 500 + levelBlockX,  750 + levelBlockY), bouncyFrogPreset	));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(1100 + levelBlockX,  275 + levelBlockY), fastRatPreset		));

		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(  Vect2(1125 + levelBlockX, 150 + levelBlockY)));
		pCurLevel->mvpAllCollectibles.push_back(new Collectible(Vect2(1200 + levelBlockX, 850 + levelBlockY), keyPreset));

		//LEVEL BLOCK 3
		levelBlockX = 1000;
		levelBlockY = 0;

		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(100,  125,  425,  1225,   levelBlockX, levelBlockY), wallJumpablePreset				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(425,  450,  625,  1225,   levelBlockX, levelBlockY), wallJumpablePreset				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(450,  475,  625,  1050,   levelBlockX, levelBlockY), preset							));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(450,  475,  200,  425,    levelBlockX, levelBlockY), wallJumpablePreset				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(450,  475,  1050, 1225,   levelBlockX, levelBlockY), preset							));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(475,  650,  1050, 1075,   levelBlockX, levelBlockY), preset							));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(775,  1025, 925,  950,    levelBlockX, levelBlockY), bouncyPreset						));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1025, 1200, 925,  950,    levelBlockX, levelBlockY), preset							));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(900,  925,  950,  1225,   levelBlockX, levelBlockY), preset							));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(925,  1400, 1200, 1225,   levelBlockX, levelBlockY), bouncyPreset						));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1400, 1800, 1025, 1050,   levelBlockX, levelBlockY), preset							));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(1600, 1675, 950,  1025,   levelBlockX, levelBlockY), cratePreset 						));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1800, 1825, 225,  1225,   levelBlockX, levelBlockY), preset							));
		pCurLevel->mvpPlatforms.push_back(new Target(			CoordsX1X2Y1Y2(1725, 1775, 575,  625,    levelBlockX, levelBlockY), targetPreset						));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1025, 1200, 500,  525,    levelBlockX, levelBlockY), lavaPreset						));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(425,  650,  600,  625,    levelBlockX, levelBlockY), preset							));
		pCurLevel->mvpPlatforms.push_back(new Gate(				CoordsX1X2Y1Y2(450,  475,  450,  600,    levelBlockX, levelBlockY), targetGatePreset					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(100,  475,  425,  450,    levelBlockX, levelBlockY), solidPreset						));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(450,  1800, 175,  200,    levelBlockX, levelBlockY), solidPreset						));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(125,  225,  600,  625,    levelBlockX, levelBlockY), lavaPreset						));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(300,  375,  900,  925,    levelBlockX, levelBlockY), lavaPreset						));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(125,  225,  1100, 1125,   levelBlockX, levelBlockY), lavaPreset						));
		pCurLevel->mvpPlatforms.push_back(new Gate(				CoordsX1X2Y1Y2(1600, 1625, 1050, 1225,   levelBlockX, levelBlockY), gatePreset						));

		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(  Vect2(	   525  + levelBlockX, 950  + levelBlockY)));
		pCurLevel->mvpAllCollectibles.push_back(new LotusCollectible(Vect2(1700 + levelBlockX, 1100 + levelBlockY)));
		pCurLevel->mvpAllCollectibles.push_back(new Collectible(Vect2(     300  + levelBlockX, 1100 + levelBlockY), keyPreset));

		//LEVEL BLOCK 4
		levelBlockX = 0;
		levelBlockY = 2050;

		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(300,  500,    485,   500,   levelBlockX, levelBlockY), spikePreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(500,  1400,   475,   500,   levelBlockX, levelBlockY), solidPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1600, 3000,   475,   500,   levelBlockX, levelBlockY), solidPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1375, 1400,   500,   600,   levelBlockX, levelBlockY), preset	 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1600, 1625,   500,   600,   levelBlockX, levelBlockY), preset	 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1400, 1600,   575,   600,   levelBlockX, levelBlockY), lavaPreset				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2000, 2025,   0,     375,   levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(2025, 2150,   350,   475,   levelBlockX, levelBlockY), cratePreset 			));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(1850, 1900,   425,   475,   levelBlockX, levelBlockY), cratePreset 			));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(1150, 1225,   400,   475,   levelBlockX, levelBlockY), cratePreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(275,  300,    300,   500,   levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,    950,    1000,  1025,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(400,  425,    500,   825,   levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Gate(				CoordsX1X2Y1Y2(400,  425,    825,   1000,  levelBlockX, levelBlockY), gatePreset 				));
		pCurLevel->mvpPlatforms.push_back(new Gate(				CoordsX1X2Y1Y2(500,  525,    825,   1000,  levelBlockX, levelBlockY), gatePreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(400,  525,    800,   825,   levelBlockX, levelBlockY), solidPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(525,  700,    800,   825,   levelBlockX, levelBlockY), preset	 				));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(500,  600,    700,   800,   levelBlockX, levelBlockY), cratePreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(950,  1050,   1000,  1025,  levelBlockX, levelBlockY), bouncyPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1050, 1375,   1000,  1025,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(825,  1250,   775,   800,   levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1450, 1700,   850,   875,   levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1700, 1725,   700,   875,   levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(1475, 1550,   775,   850,   levelBlockX, levelBlockY), cratePreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1300, 1325,   1025,  1325,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1325, 1800,   1300,  1325,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1800, 1825,   1025,  1325,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1800, 3000,   1000,  1025,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Target(			CoordsX1X2Y1Y2(1325, 1375,   1025,  1075,  levelBlockX, levelBlockY), targetPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2300, 2325,   500,   850,   levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Gate(				CoordsX1X2Y1Y2(2300, 2325,   850,   1000,  levelBlockX, levelBlockY), targetGatePreset		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2575, 2600,   500,   750,   levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2575, 2600,   875,   1000,  levelBlockX, levelBlockY), preset 					));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2975, 3000,   500,   1000,  levelBlockX, levelBlockY), preset 					));

		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(1500 + levelBlockX,   1250 + levelBlockY), ratPreset		 ));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(2100 + levelBlockX,   950 +  levelBlockY), fastRatPreset	 ));

		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(				 Vect2(1900 + levelBlockX, 375 + levelBlockY)));
		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(				 Vect2(600  + levelBlockX, 900 + levelBlockY)));
		pCurLevel->mvpAllCollectibles.push_back(new Collectible(			 Vect2(900  + levelBlockX, 200 + levelBlockY), keyPreset));
		pCurLevel->mvpAllCollectibles.push_back(new Collectible(			 Vect2(100  + levelBlockX, 400 + levelBlockY), keyPreset));
		pCurLevel->mvpAllCollectibles.push_back(new MiniGameLevelCollectible(Vect2(2575 + levelBlockX, 775 + levelBlockY), CMiniGameLevelPreset(EEntityCharacterTypes_E_FAST_RAT, LevelData(mgWorldNumber, mgLevelNumber, mgStageNumber))));
		pCurLevel->mvpAllCollectibles.push_back(new EndOfLevelCollectible(	 Vect2(2900 + levelBlockX, 800 + levelBlockY), endOfLevelPresetV));
	}

	// MG LEVEL 7
	if (build)
	{
		pMGCurWorld->mvpLevels.push_back(new MiniGameLevel(mgLevelNumber, LevelData(GO_TO_MAIN_WORLD, GO_TO_MAIN_WORLD)));
		pMGCurLevel = pMGCurWorld->mvpLevels[mgLevelNumber];

		// STAGE 0
		mgStageNumber = 0;
		pMGCurLevel->mvpStages.push_back(new MiniGameStage(mgStageNumber));
		pMGCurStage = pMGCurLevel->mvpStages[mgStageNumber];
		pCombatManager = &pMGCurStage->mCombatManager;
		pGrid = &pMGCurStage->mGrid;

		pGrid->createGrid(16, 16);
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(3, 2)], mgLotusPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(3, 5)], mgEzraPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(1, 8)], mgBouncyFrogPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(5, 1)], mgBouncyFrogPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(6, 7)], mgBouncyFrogPreset));

		pGrid->mvpTiles[pGrid->getIndex(2,  2)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(2,  5)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(4,  4)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(5,  6)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(7,  1)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(5,  3)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(4,  7)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(3,  8)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(1,  11)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(3,  14)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(5,  10)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(7,  11)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(3,  14)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(11, 11)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(10, 9)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(15, 13)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(10, 2)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(11, 7)]->setType(mgImpassiblePreset);
	}

	// LEVEL 13
	if (build)
	{
		mgLevelNumber = 8;
		mgStageNumber = 0;

		curLevelNumber = 13;
		playerStartingPosition = Vect2(300, 1100);
		worldData.mpWorlds[curWorldNumber]->mvpLevels.push_back(new Level(curLevelNumber, playerStartingPosition, levelInfo, LevelData(curWorldNumber, curLevelNumber + 1)));
		pCurLevel = worldData.mpWorlds[curWorldNumber]->mvpLevels[curLevelNumber];
		pCurLevel->mArtFileName = "EarthWorld/earthWorldLevel13Background.bmp";

		//LEVEL BLOCK 1
		levelBlockX = 0;
		levelBlockY = 825;

		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,    1500,   0,     25,    levelBlockX, levelBlockY), solidPreset ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1500, 1900,   0,     25,    levelBlockX, levelBlockY), lavaPreset 	));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1900, 2050,   0,     25,    levelBlockX, levelBlockY), preset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2050, 2100,   0,     25,    levelBlockX, levelBlockY), lavaPreset 	));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2200, 3100,   0,     25,    levelBlockX, levelBlockY), solidPreset ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,    25,     25,    800,   levelBlockX, levelBlockY), preset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(875,  900,    25,    650,   levelBlockX, levelBlockY), preset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,    950,    800,   825,   levelBlockX, levelBlockY), preset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(950,  1050,   810,   825,   levelBlockX, levelBlockY), spikePreset ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1050, 1100,   800,   825,   levelBlockX, levelBlockY), preset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1100, 1400,   800,   825,   levelBlockX, levelBlockY), bouncyPreset));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1400, 2900,   800,   825,   levelBlockX, levelBlockY), preset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(3050, 3075,   775,   850,   levelBlockX, levelBlockY), preset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(200,  700,    475,   500,   levelBlockX, levelBlockY), preset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(750,  875,    625,   650,   levelBlockX, levelBlockY), preset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(900,  1200,   575,   600,   levelBlockX, levelBlockY), preset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1175, 1475,   400,   425,   levelBlockX, levelBlockY), bouncyPreset));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1475, 1500,   -500,  425,   levelBlockX, levelBlockY), preset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2200, 2225,   -500,  300,   levelBlockX, levelBlockY), preset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(900,  1050,   300,   325,   levelBlockX, levelBlockY), solidPreset ));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(975,  1075,   200,   300,   levelBlockX, levelBlockY), cratePreset ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1800, 1825,   625,   800,   levelBlockX, levelBlockY), preset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1800, 2300,   600,   625,   levelBlockX, levelBlockY), preset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2600, 3075,   600,   625,   levelBlockX, levelBlockY), preset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2200, 2500,   450,   475,   levelBlockX, levelBlockY), preset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2675, 2700,   250,   600,   levelBlockX, levelBlockY), preset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2700, 2800,   450,   475,   levelBlockX, levelBlockY), preset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2850, 2950,   325,   350,   levelBlockX, levelBlockY), preset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(3075, 3100,   25,    1100,  levelBlockX, levelBlockY), preset 		));
		pCurLevel->mvpPlatforms.push_back(new Gate(				CoordsX1X2Y1Y2(2875, 2900,   625,   800,   levelBlockX, levelBlockY), gatePreset 	));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(2300, 2375,   725,   800,   levelBlockX, levelBlockY), cratePreset ));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(2200, 3100,   1100,  1125,  levelBlockX, levelBlockY), preset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1900, 2200,   1110,  1125,  levelBlockX, levelBlockY), lavaPreset 	));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(800,  1900,   1100,  1125,  levelBlockX, levelBlockY), preset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1575, 1600,   825,   990,   levelBlockX, levelBlockY), lavaPreset 	));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1375, 1400,   825,   990,   levelBlockX, levelBlockY), lavaPreset 	));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1175, 1200,   825,   990,   levelBlockX, levelBlockY), lavaPreset 	));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(600,  1200,   1275,  1300,  levelBlockX, levelBlockY), preset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(600,  625,    825,   1275,  levelBlockX, levelBlockY), preset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1175, 1200,   1125,  1275,  levelBlockX, levelBlockY), preset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1700, 2000,   425,   450,   levelBlockX, levelBlockY), preset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1500, 1700,   250,   275,   levelBlockX, levelBlockY), preset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1775, 1800,   150,   275,   levelBlockX, levelBlockY), lavaPreset	));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1800, 1900,   150,   175,   levelBlockX, levelBlockY), preset 		));

		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2( 500 + levelBlockX,  750 + levelBlockY), hidingRatPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(1000 + levelBlockX,  525 + levelBlockY), hidingRatPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(2000 + levelBlockX,  550 + levelBlockY), hidingRatPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(2400 + levelBlockX,  400 + levelBlockY), hidingRatPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(2800 + levelBlockX,  675 + levelBlockY), bouncyRatPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(2900 + levelBlockX, 1000 + levelBlockY), hidingRatPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(1700 + levelBlockX, 1000 + levelBlockY), hidingRatPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(900  + levelBlockX, 1000 + levelBlockY), hidingRatPreset));

		pCurLevel->mvpAllCollectibles.push_back(new Collectible(Vect2(3000 + levelBlockX,   350 + levelBlockY), keyPreset));
		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(Vect2(  2900 + levelBlockX,   400 + levelBlockY)));
		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(Vect2(  1600 + levelBlockX,   150 + levelBlockY)));
		pCurLevel->mvpAllCollectibles.push_back(new MiniGameLevelCollectible(Vect2(2650 + levelBlockX, 150 + levelBlockY), CMiniGameLevelPreset(EEntityCharacterTypes_E_FAST_RAT, LevelData(mgWorldNumber, mgLevelNumber, mgStageNumber))));
		pCurLevel->mvpAllCollectibles.push_back(new EndOfLevelCollectible(Vect2(1000 + levelBlockX, 1150 + levelBlockY), endOfLevelPresetV));


		//LEVEL BLOCK 2
		levelBlockX = 0;
		levelBlockY = 0;

		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1800,    1825,   750,     825,    levelBlockX, levelBlockY), lavaPreset 	));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1700,    1800,   800,     825,    levelBlockX, levelBlockY), preset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1500,    1700,   625,     650,    levelBlockX, levelBlockY), preset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1700,    1750,   630,     650,    levelBlockX, levelBlockY), lavaPreset 	));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1850,    1875,   575,     600,    levelBlockX, levelBlockY), lavaPreset 	));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1875,    2200,   575,     600,    levelBlockX, levelBlockY), preset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1475,    2225,   300,     325,    levelBlockX, levelBlockY), solidPreset 	));

		pCurLevel->mvpAllCollectibles.push_back(new LotusCollectible(Vect2(2000 + levelBlockX,		 475 + levelBlockY)));
	}

	// MG LEVEL 8
	if (build)
	{
		pMGCurWorld->mvpLevels.push_back(new MiniGameLevel(mgLevelNumber, LevelData(GO_TO_MAIN_WORLD, GO_TO_MAIN_WORLD)));
		pMGCurLevel = pMGCurWorld->mvpLevels[mgLevelNumber];

		// STAGE 0
		mgStageNumber = 0;
		pMGCurLevel->mvpStages.push_back(new MiniGameStage(mgStageNumber));
		pMGCurStage = pMGCurLevel->mvpStages[mgStageNumber];
		pCombatManager = &pMGCurStage->mCombatManager;
		pGrid = &pMGCurStage->mGrid;

		pGrid->createGrid(10, 10);
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(2, 3)], mgLotusPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(6, 5)], mgEzraPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(4, 1)], mgHidingRatPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(5, 9)], mgHidingRatPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(1, 9)], mgHidingRatPreset));

		pCombatManager->addCharacter(4, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(1, 2)], mgHidingRatPreset));
		pCombatManager->addCharacter(4, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(4, 9)], mgHidingRatPreset));

		pGrid->mvpTiles[pGrid->getIndex(0, 9)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(1, 8)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(2, 7)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(3, 6)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(4, 5)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(5, 4)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(6, 3)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(7, 2)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(8, 1)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(9, 0)]->setType(mgImpassiblePreset);

		// STAGE 1
		mgStageNumber = 1;
		pMGCurLevel->mvpStages.push_back(new MiniGameStage(mgStageNumber));
		pMGCurStage = pMGCurLevel->mvpStages[mgStageNumber];
		pCombatManager = &pMGCurStage->mCombatManager;
		pGrid = &pMGCurStage->mGrid;

		pGrid->createGrid(10, 10);
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(2, 5)], mgLotusPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(4, 5)], mgEzraPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(2, 1)], mgHidingRatPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(8, 8)], mgHidingRatPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(1, 7)], mgBouncyFrogPreset));

		pCombatManager->addCharacter(4, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(1, 9)], mgBouncyFrogPreset));

		pCombatManager->addCharacter(8, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(5, 0)], mgRatPreset));

		pGrid->mvpTiles[pGrid->getIndex(3, 9)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(3, 8)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(3, 7)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(3, 6)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(3, 5)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(3, 4)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(3, 3)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(3, 2)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(3, 1)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(3, 0)]->setType(mgImpassiblePreset);

		// STAGE 2
		mgStageNumber = 2;
		pMGCurLevel->mvpStages.push_back(new MiniGameStage(mgStageNumber));
		pMGCurStage = pMGCurLevel->mvpStages[mgStageNumber];
		pCombatManager = &pMGCurStage->mCombatManager;
		pGrid = &pMGCurStage->mGrid;

		pGrid->createGrid(12, 12);
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(3,  4)], mgLotusPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(7,  7)], mgEzraPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(1,  2)], mgHidingRatPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(1,  7)], mgFrogPreset));
		pCombatManager->addCharacter(0, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(11, 2)], mgFrogPreset));

		pCombatManager->addCharacter(4, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(7, 5)], mgHidingRatPreset));

		pCombatManager->addCharacter(8, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(7, 7)], mgRatPreset));
		pCombatManager->addCharacter(8, new CombatCharacter(*pGrid->mvpTiles[pGrid->getIndex(11, 2)], mgFrogPreset));

		pGrid->mvpTiles[pGrid->getIndex(7, 10)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(8, 10)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(9, 11)]->setType(mgImpassiblePreset);
		pGrid->mvpTiles[pGrid->getIndex(11, 7)]->setType(mgImpassiblePreset);
	}

	// LEVEL 14
	if (build) 
	{
		curLevelNumber = 14;
		playerStartingPosition = Vect2(1400, 800);
		worldData.mpWorlds[curWorldNumber]->mvpLevels.push_back(new Level(curLevelNumber, playerStartingPosition, levelInfo, LevelData(curWorldNumber + 1, 0)));
		pCurLevel = worldData.mpWorlds[curWorldNumber]->mvpLevels[curLevelNumber];
		pCurLevel->mArtFileName = "EarthWorld/earthWorldLevel14Background.bmp";


		//LEVEL BLOCK 1
		levelBlockX = 0;
		levelBlockY = 0;

		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,       3175,   0,      25,      levelBlockX, levelBlockY), solidPreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,       875,    1000,   1025,    levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(0,       25,     25,     1000,    levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(25,      525,    500,    525,     levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(25,      525,    500,    525,     levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(300,     390,    410,    500,     levelBlockX, levelBlockY), cratePreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(100,     450,    300,    325,     levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(375,     575,    175,    200,     levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(525,     550,    500,    850,     levelBlockX, levelBlockY), wallJumpablePreset 	));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(675,     700,    25,     425,     levelBlockX, levelBlockY), wallJumpablePreset 	));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(645,     700,    425,    450,     levelBlockX, levelBlockY), preset			 	));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(675,     700,    450,    700,     levelBlockX, levelBlockY), wallJumpablePreset 	));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(675,     700,    800,    1000,    levelBlockX, levelBlockY), wallJumpablePreset 	));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(825,     850,    500,    850,     levelBlockX, levelBlockY), wallJumpablePreset 	));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(700,     1300,   475,    500,     levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpAllNonStaticPlatforms.push_back(new Crate(CoordsX1X2Y1Y2(1300,    1375,   775,    850,     levelBlockX, levelBlockY), cratePreset 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1275,    1300,   300,    475,     levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1275,    1350,   275,    300,     levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1075,    1600,   1000,   1025,    levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(1200,    1400,   850,    875,     levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(25,      200,    750,    775,     levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(300,     525,    700,    725,     levelBlockX, levelBlockY), preset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(			CoordsX1X2Y1Y2(400,     425,    525,    625,     levelBlockX, levelBlockY), lavaPreset 			));


		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(300 + levelBlockX, 250 + levelBlockY), ratPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(400 + levelBlockX, 125 + levelBlockY), ratPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(800 + levelBlockX, 425 + levelBlockY), bouncyFrogPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(200 + levelBlockX, 950 + levelBlockY), hidingRatPreset	));

		pCurLevel->mvpAllCollectibles.push_back(new Collectible(Vect2( 450 + levelBlockX, 550 + levelBlockY), keyPreset));
		pCurLevel->mvpAllCollectibles.push_back(new Collectible(Vect2( 775 + levelBlockX, 100 + levelBlockY), keyPreset));
		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(Vect2(660  + levelBlockX,   725 + levelBlockY)));
		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(Vect2(1275 + levelBlockX,   175 + levelBlockY)));

		//LEVEL BLOCK 2
		levelBlockX = 1600;
		levelBlockY = 0;

		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(0,       25,     25,     800,     levelBlockX, levelBlockY), preset	 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(0,       200,    1000,   1025,    levelBlockX, levelBlockY), preset	 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(200,     300,    1000,   1025,    levelBlockX, levelBlockY), bouncyPreset	 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(300,     450,    1010,   1025,    levelBlockX, levelBlockY), spikePreset	 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(450,     1425,   1000,   1025,    levelBlockX, levelBlockY), preset	 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1460,    1575,   1000,   1025,    levelBlockX, levelBlockY), preset	 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(100,     125,    725,    800,     levelBlockX, levelBlockY), lavaPreset	 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(125,     225,    750,    775,     levelBlockX, levelBlockY), bouncyPreset	 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(260,     350,    750,    775,     levelBlockX, levelBlockY), lavaPreset	 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(75,      150,    500,    525,     levelBlockX, levelBlockY), lavaPreset	 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(250,     350,    550,    575,     levelBlockX, levelBlockY), bouncyPreset	 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(250,     450,    400,    425,     levelBlockX, levelBlockY), preset	 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(225,     250,    375,    475,     levelBlockX, levelBlockY), lavaPreset	 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(450,     475,    410,    525,     levelBlockX, levelBlockY), lavaPreset	 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(250,     450,    400,    425,     levelBlockX, levelBlockY), preset	 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(25,      200,    275,    300,     levelBlockX, levelBlockY), preset	 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(625,     700,    400,    425,     levelBlockX, levelBlockY), spikePreset	 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(425,     600,    625,    650,     levelBlockX, levelBlockY), spikePreset	 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(550,     700,    850,    875,     levelBlockX, levelBlockY), spikePreset	 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(700,     725,    25,     900,     levelBlockX, levelBlockY), preset	 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1000,    1025,   800,    1000,    levelBlockX, levelBlockY), wallJumpablePreset	));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1000,    1025,   600,    675,     levelBlockX, levelBlockY), preset			    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(725,     1200,   575,    600,     levelBlockX, levelBlockY), preset			    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1075,    1200,   350,    375,     levelBlockX, levelBlockY), preset			    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1200,    1225,   350,    600,     levelBlockX, levelBlockY), wallJumpablePreset	));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1400,    1425,   600,    900,     levelBlockX, levelBlockY), wallJumpablePreset	));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1550,    1575,   25,     400,     levelBlockX, levelBlockY), preset			    ));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1550,    1575,   400,    1000,    levelBlockX, levelBlockY), wallJumpablePreset	));

		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(1200 + levelBlockX, 950 + levelBlockY), frogPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(1000 + levelBlockX, 550 + levelBlockY), frogPreset));

		pCurLevel->mvpAllCollectibles.push_back(new Collectible(Vect2(100  + levelBlockX,  175 + levelBlockY), keyPreset));
		pCurLevel->mvpAllCollectibles.push_back(new Collectible(Vect2(800  + levelBlockX,  475 + levelBlockY), keyPreset));
		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(Vect2(  400  + levelBlockX,  300 + levelBlockY)));
		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(Vect2(  850  + levelBlockX,  900 + levelBlockY)));
		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(Vect2(  1100 + levelBlockX,  200 + levelBlockY)));

		//LEVEL BLOCK 3
		int levelBlockX = 0;
		int levelBlockY = 1025;

		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(0,       875,    800,       825,      levelBlockX, levelBlockY), preset		 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(0,       25,     25,        800,      levelBlockX, levelBlockY), preset		 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(0,       875,    0,         25,       levelBlockX, levelBlockY), solidPreset	 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(775,     800,    25,        700,      levelBlockX, levelBlockY), preset		 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(225,     250,    25,        200,      levelBlockX, levelBlockY), preset		 			));
		pCurLevel->mvpPlatforms.push_back(new Target(		  CoordsX1X2Y1Y2(50,      100,    200,       250,      levelBlockX, levelBlockY), targetPreset		 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(225,     250,    250,       300,      levelBlockX, levelBlockY), preset		 			));
		pCurLevel->mvpPlatforms.push_back(new Target(		  CoordsX1X2Y1Y2(50,      100,    300,       350,      levelBlockX, levelBlockY), targetPreset		 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(225,     250,    350,       400,      levelBlockX, levelBlockY), preset		 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(225,     250,    400,       600,      levelBlockX, levelBlockY), wallJumpablePreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(225,     240,    600,       700,      levelBlockX, levelBlockY), lavaPreset 				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(225,     250,    700,       800,      levelBlockX, levelBlockY), wallJumpablePreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(375,     400,    400,       450,      levelBlockX, levelBlockY), wallJumpablePreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(385,     400,    450,       550,      levelBlockX, levelBlockY), lavaPreset		 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(375,     400,    550,       800,      levelBlockX, levelBlockY), wallJumpablePreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(375,     600,    400,       425,      levelBlockX, levelBlockY), preset		 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(600,     625,    400,       550,      levelBlockX, levelBlockY), wallJumpablePreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(600,     615,    550,       650,      levelBlockX, levelBlockY), lavaPreset		 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(600,     625,    650,       800,      levelBlockX, levelBlockY), wallJumpablePreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(750,     775,    200,       400,      levelBlockX, levelBlockY), wallJumpablePreset 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(760,     775,    400,       500,      levelBlockX, levelBlockY), lavaPreset		 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(750,     775,    500,       700,      levelBlockX, levelBlockY), wallJumpablePreset 		));

		pCurLevel->mvpAllCollectibles.push_back(new Collectible(Vect2(300 + levelBlockX, 725 + levelBlockY), keyPreset));
		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(  Vect2(675 + levelBlockX, 725 + levelBlockY)));

		//LEVEL BLOCK 4
		levelBlockX = 875;
		levelBlockY = 1025;

		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(-200,   -175,    825,       1000,     levelBlockX, levelBlockY), preset		 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(100,     1700,   800,       825,      levelBlockX, levelBlockY), preset		 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(700,     1700,   775,       800,      levelBlockX, levelBlockY), spikePreset	 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(-200,    1800,   975,       1000,     levelBlockX, levelBlockY), preset		 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1800,    2000,   975,       1000,     levelBlockX, levelBlockY), bouncyPreset		 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(2000,    2100,   975,       1000,     levelBlockX, levelBlockY), preset		 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(2100,    2125,   400,       1000,     levelBlockX, levelBlockY), preset		 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(-25,     1375,   275,       300,      levelBlockX, levelBlockY), preset		 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(750,     900,    125,       150,      levelBlockX, levelBlockY), preset		 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(900,     925,    0,         150,      levelBlockX, levelBlockY), preset		 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(925,     1025,   0,         15,       levelBlockX, levelBlockY), solidPreset		 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1200,    1225,   65,        275,      levelBlockX, levelBlockY), preset		 			));
		pCurLevel->mvpPlatforms.push_back(new Target(		  CoordsX1X2Y1Y2(1300,    1325,   25,        50,       levelBlockX, levelBlockY), targetPreset		 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1350,    1375,   0,         275,      levelBlockX, levelBlockY), preset		 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(-75,     25,     450,       475,      levelBlockX, levelBlockY), preset		 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(-75,     75,     625,       650,      levelBlockX, levelBlockY), preset		 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(175,     475,    625,       650,      levelBlockX, levelBlockY), preset		 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(475,     575,    625,       650,      levelBlockX, levelBlockY), bouncyPreset		 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(575,     675,    625,       650,      levelBlockX, levelBlockY), preset		 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(675,     700,    425,       800,      levelBlockX, levelBlockY), preset		 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(700,     1000,   525,       550,      levelBlockX, levelBlockY), preset		 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1150,    1250,   650,       675,      levelBlockX, levelBlockY), bouncyPreset	 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1400,    2100,   525,       550,      levelBlockX, levelBlockY), preset		 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1500,    1525,   400,       475,      levelBlockX, levelBlockY), preset		 			));
		pCurLevel->mvpPlatforms.push_back(new Target(		  CoordsX1X2Y1Y2(1900,    1925,   475,       500,      levelBlockX, levelBlockY), targetPreset		 		));
		pCurLevel->mvpPlatforms.push_back(new Target(		  CoordsX1X2Y1Y2(1950,    1975,   475,       500,      levelBlockX, levelBlockY), targetPreset		 		));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1500,    1525,   500,       550,      levelBlockX, levelBlockY), preset		 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1500,    2300,   375,       400,      levelBlockX, levelBlockY), preset		 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1550,    1650,   175,       200,      levelBlockX, levelBlockY), preset		 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1900,    2000,   150,       175,      levelBlockX, levelBlockY), preset		 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(2050,    2275,   225,       250,      levelBlockX, levelBlockY), preset		 			));
		pCurLevel->mvpPlatforms.push_back(new Gate(			  CoordsX1X2Y1Y2(300,     325,    825,       975,      levelBlockX, levelBlockY), gatePreset				));
		pCurLevel->mvpPlatforms.push_back(new Gate(			  CoordsX1X2Y1Y2(400,     425,    825,       975,      levelBlockX, levelBlockY), targetGatePreset			));
		pCurLevel->mvpPlatforms.push_back(new Gate(			  CoordsX1X2Y1Y2(500,     525,    825,       975,      levelBlockX, levelBlockY), gatePreset				));
		pCurLevel->mvpPlatforms.push_back(new Gate(			  CoordsX1X2Y1Y2(600,     625,    825,       975,      levelBlockX, levelBlockY), targetGatePreset			));
		pCurLevel->mvpPlatforms.push_back(new Gate(			  CoordsX1X2Y1Y2(700,     725,    825,       975,      levelBlockX, levelBlockY), gatePreset				));
		pCurLevel->mvpPlatforms.push_back(new Gate(			  CoordsX1X2Y1Y2(800,     825,    825,       975,      levelBlockX, levelBlockY), targetGatePreset			));
		pCurLevel->mvpPlatforms.push_back(new Gate(			  CoordsX1X2Y1Y2(900,     925,    825,       975,      levelBlockX, levelBlockY), gatePreset				));
		pCurLevel->mvpPlatforms.push_back(new Gate(			  CoordsX1X2Y1Y2(1000,    1025,   825,       975,      levelBlockX, levelBlockY), targetGatePreset			));
		pCurLevel->mvpPlatforms.push_back(new Gate(			  CoordsX1X2Y1Y2(1100,    1125,   825,       975,      levelBlockX, levelBlockY), gatePreset				));
		pCurLevel->mvpPlatforms.push_back(new Gate(			  CoordsX1X2Y1Y2(1200,    1225,   825,       975,      levelBlockX, levelBlockY), targetGatePreset			));
		pCurLevel->mvpPlatforms.push_back(new Gate(			  CoordsX1X2Y1Y2(1300,    1325,   825,       975,      levelBlockX, levelBlockY), gatePreset				));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(1675,    1700,   550,       825,      levelBlockX, levelBlockY), preset		 			));
		pCurLevel->mvpPlatforms.push_back(new Platform(		  CoordsX1X2Y1Y2(2275,    2300,   0,         375,      levelBlockX, levelBlockY), preset		 			));

		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2( 800 + levelBlockX, 325 + levelBlockY), fastRatPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(1600 + levelBlockX, 325 + levelBlockY), bouncyRatPreset));
		pCurLevel->mvpAllEnemies.push_back(new Enemy(Vect2(2000 + levelBlockX, 325 + levelBlockY), fastRatPreset));

		pCurLevel->mvpAllCollectibles.push_back(new Collectible(		  Vect2(1600 + levelBlockX,  10 + levelBlockY), keyPreset));
		pCurLevel->mvpAllCollectibles.push_back(new SavePoint(			  Vect2(2200 + levelBlockX, 100 + levelBlockY)));
		pCurLevel->mvpAllCollectibles.push_back(new EndOfLevelCollectible(Vect2(1900 + levelBlockX, 750 + levelBlockY), endOfLevelPresetV));
	}

	pCurWorld = nullptr;
	pCurLevel = nullptr;
	pMGCurWorld = nullptr;
	pMGCurLevel = nullptr;
	pMGCurStage = nullptr;
	pCombatManager = nullptr;
	pGrid = nullptr;
}