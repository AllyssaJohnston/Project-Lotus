#include "world.h"


Level::Level(const int levelNumber, const Vect2 playerStartingPosition, const LevelInfo levelInfo, const LevelData nextLevelData) : 
		mLevelNumber(levelNumber), mPlayerStartingPosition(playerStartingPosition), mNextLevelData(nextLevelData)
{
	mDoubleJumpAllowed				= levelInfo.mDoubleJumpAllowed;
	mThrowProjectileAllowed			= levelInfo.mThrowProjectileAllowed;
	mThrowDownwardProjectileAllowed = levelInfo.mThrowDownwardProjectileAllowed;
	mSlashAllowed					= levelInfo.mSlashAllowed;
	mMustKillAllEnemies		        = levelInfo.mMustKillAllEnemies;

	SDL_assert(mThrowDownwardProjectileAllowed && mThrowProjectileAllowed || !mThrowDownwardProjectileAllowed);	
}

Level::~Level()
{
	for (Platform* pPlatform : mvpPlatforms)
	{
		if (pPlatform)
		{
			delete pPlatform;
		}
	}
	mvpPlatforms.clear();

	mvpActiveNonStaticPlatforms.clear();
	for (Platform* pPlatform : mvpAllNonStaticPlatforms)
	{
		if (pPlatform)
		{
			delete pPlatform;
		}
	}
	mvpAllNonStaticPlatforms.clear();

	for (Platform* pPlatform : mvpAreaEffectPlatforms)
	{
		if (pPlatform)
		{
			delete pPlatform;
		}
	}
	mvpAreaEffectPlatforms.clear();

	mvpActiveEnemies.clear();
	for (Enemy* pEnemy : mvpAllEnemies)
	{
		if (pEnemy)
		{
			delete pEnemy;
		}
	}
	mvpAllEnemies.clear();

	mvpActiveCollectibles.clear();
	for (Collectible* pCollectible : mvpAllCollectibles)
	{
		pCollectible = nullptr;
	}
	mvpAllCollectibles.clear();

	for (CircleEffect* pBackgroundEffect : mvpBackgroundEffects)
	{
		pBackgroundEffect = nullptr;
	}
	mvpBackgroundEffects.clear();
}

void Level::resetStats()
{
	for (Platform* pPlatform : mvpPlatforms)
	{
		pPlatform->resetStats();
	}
	for (Platform* pPlatform : mvpAllNonStaticPlatforms)
	{
		pPlatform->resetStats();
	}
	for (Enemy* pEnemy : mvpAllEnemies)
	{
		pEnemy->resetStats();
	}
	for (Collectible* pCollectible : mvpAllCollectibles)
	{
		pCollectible->resetStats();
	}
	setUpActiveEntitiesVectors();
	resetDynamicQuadTree();
}

void Level::resetToCheckpoint()
{
	for (Platform* pPlatform : mvpPlatforms)
	{
		pPlatform->resetToCheckpoint();
	}
	for (Platform* pPlatform : mvpAllNonStaticPlatforms)
	{
		pPlatform->resetToCheckpoint();
	}
	for (Enemy* pEnemy : mvpAllEnemies)
	{
		pEnemy->resetToCheckpoint();
	}
	for (Collectible* pCollectible : mvpAllCollectibles)
	{
		pCollectible->resetToCheckpoint();
	}
	setUpActiveEntitiesVectors();

	resetDynamicQuadTree();
}

void Level::setUpActiveEntitiesVectors()
{
	mvpActiveNonStaticPlatforms.clear();
	for (Platform* pNonStatic : mvpAllNonStaticPlatforms)
	{
		if (pNonStatic->getAmAlive())
		{
			mvpActiveNonStaticPlatforms.push_back(pNonStatic);
		}
	}
	mvpActiveEnemies.clear();
	for (Enemy* pEnemy : mvpAllEnemies)
	{
		if (pEnemy->getAmAlive())
		{
			mvpActiveEnemies.push_back(pEnemy);
		}
	}
	mvpActiveCollectibles.clear();
	for (Collectible* pCollectible : mvpAllCollectibles)
	{
		if (!pCollectible->isAmPickedUp())
		{
			mvpActiveCollectibles.push_back(pCollectible);
		}
	}
}

void Level::resetDynamicQuadTree()
{
	for (Platform* pPlatform : mvpAllNonStaticPlatforms)
	{
		if (pPlatform->getAmAlive())
		{
			mDynamicEntities.AddItem(pPlatform);
		}
	}
	for (Enemy* pEnemy : mvpAllEnemies)
	{
		if (pEnemy->getAmAlive())
		{
			mDynamicEntities.AddItem(pEnemy);
		}
	}
	for (Collectible* pCollectible : mvpAllCollectibles)
	{
		if (!pCollectible->isAmPickedUp())
		{
			mDynamicEntities.AddItem(pCollectible);
		}
	}
}

void Level::removeInactiveEntitiesFromActiveEntitiesVector()
{
	for (int count = (int)mvpActiveNonStaticPlatforms.size() - 1; count >= 0; count--)
	{
		if (!mvpActiveNonStaticPlatforms[count]->getAmAlive())
		{
			mDynamicEntities.RemoveItem(mvpActiveNonStaticPlatforms[count]);
			mvpActiveNonStaticPlatforms.erase(mvpActiveNonStaticPlatforms.begin() + count);
		}
	}
	for (int count = (int)mvpActiveEnemies.size() - 1; count >= 0; count--)
	{
		if (!mvpActiveEnemies[count]->getAmAlive())
		{
			mDynamicEntities.RemoveItem(mvpActiveEnemies[count]);
			mvpActiveEnemies.erase(mvpActiveEnemies.begin() + count);
		}
	}
	for (int count = (int)mvpActiveCollectibles.size() - 1; count >= 0; count--)
	{
		if (mvpActiveCollectibles[count]->isAmPickedUp())
		{
			mDynamicEntities.RemoveItem(mvpActiveCollectibles[count]);
			mvpActiveCollectibles.erase(mvpActiveCollectibles.begin() + count);
		}
	}
}

std::vector <Platform*> Level::getAllPlatforms() const
{
	std::vector <Platform*> vpPlatforms;
	for (Platform* pPlatform : mvpPlatforms)
	{
		vpPlatforms.push_back(pPlatform);
	}
	for (Platform* pPlatform : mvpAllNonStaticPlatforms)
	{
		vpPlatforms.push_back(pPlatform);
	}
	for (Platform* pPlatform : mvpAreaEffectPlatforms)
	{
		vpPlatforms.push_back(pPlatform);
	}
	return vpPlatforms;
}

std::vector <Platform*> Level::getAllActivePlatforms() const
{
	std::vector <Platform*> vpPlatforms;
	for (Platform* pPlatform : mvpPlatforms)
	{
		vpPlatforms.push_back(pPlatform);
	}
	for (Platform* pPlatform : mvpActiveNonStaticPlatforms)
	{
		vpPlatforms.push_back(pPlatform);
	}
	for (Platform* pPlatform : mvpAreaEffectPlatforms)
	{
		vpPlatforms.push_back(pPlatform);
	}
	return vpPlatforms;
}

// PLATFORMS + ENEMIES
std::vector <Entity*> Level::getAllActiveEntities() const
{
	std::vector <Entity*> vpEntities;
	for (Entity* pEnemy : mvpActiveEnemies)
	{
		vpEntities.push_back(pEnemy);
	}
	for (Platform* pPlatform : mvpPlatforms)
	{
		vpEntities.push_back(pPlatform);
	}
	for (Platform* pPlatform : mvpActiveNonStaticPlatforms)
	{
		vpEntities.push_back(pPlatform);
	}
	for (Platform* pPlatform : mvpAreaEffectPlatforms)
	{
		vpEntities.push_back(pPlatform);
	}

	return vpEntities;
}

Hitbox& Level::getHitbox() { return mHitbox; }

void Level::setUp(SDL_Renderer* pRenderer)
{
	int x1     = std::numeric_limits<int>::max();
	int y1     = std::numeric_limits<int>::max();
	int x2 = 0;
	int y2 = 0;
	for (Platform* pPlatform : getAllPlatforms())
	{
		x1 = std::min( x1, pPlatform->getMovementManager().getHitbox().getTopLeft().getX() );
		x2 = std::max( x2, pPlatform->getMovementManager().getHitbox().getBottomRight().getX() );
		y1 = std::min( y1, pPlatform->getMovementManager().getHitbox().getTopLeft().getY() );
		y2 = std::max( y2, pPlatform->getMovementManager().getHitbox().getBottomRight().getY() );
	}

	mArtFileHitbox = Hitbox(x1, x2, y1, y2);

	mStaticEntities.SetHitbox(	Hitbox(x1, x2, y1, y2));
	mDynamicEntities.SetHitbox(	Hitbox(x1, x2, y1, y2));

	// set up static quad tree
	for (Platform* pPlatform : mvpPlatforms)
	{
		mStaticEntities.AddItem(pPlatform);
	}

	setUpArtFileTexture(pRenderer);
	mHitbox = Hitbox(0, x2 + 50, 0, y2 + 50); // for collision
}

std::vector<LevelData> Level::getNextPossibleMiniGameLevels() const
{
	std::vector<LevelData> nextPossibleLevels;
	for (Collectible* pCollectible : mvpAllCollectibles)
	{
		if (pCollectible->getCharacterType() == EEntityCharacterTypes_C_MINI_GAME_LEVEL)
		{
			MiniGameLevelCollectible* pMiniGameLevelCollectible = (MiniGameLevelCollectible*)pCollectible;
			nextPossibleLevels.push_back(pMiniGameLevelCollectible->mNextLevelData);
			pMiniGameLevelCollectible = nullptr;
		}
	}
	return nextPossibleLevels;
}

void Level::setUpArtFileTexture(SDL_Renderer* pRenderer)
{
	if (mArtFileName != "")
	{
		mArtFileImage.setupImageObject(mArtFileName, mArtFileHitbox.getWidth(), mArtFileHitbox.getHeight(), EImageRendering_USE_WIDTH_AND_HEIGHT_INPUT);
		mArtFileImage.setUpTexture(pRenderer);
	}
}


LevelChunk::LevelChunk(const CoordsX1Y1WidthHeight& coords) { mHitbox = Hitbox(coords); }

LevelChunk::LevelChunk() { mHitbox = {}; }

void LevelChunk::updateCoords(const Vect2& newVect2) { mHitbox.setTopLeft(newVect2); }

Hitbox& LevelChunk::getHitbox() { return mHitbox; }


World::World(const int worldNumber) : mWorldNumber(worldNumber) {}

World::~World()
{
	for (Level* pLevel : mvpLevels)
	{
		delete pLevel;
	}
	mvpLevels.clear();
}