#pragma once

#include <vector>
#include "Entities/entity.h"
#include "hitbox.h"
#include "worldHelpers.h"
#include "entityQuadTree.h"
#include "levelEffects.h"
#include "Entities/collectible.h"
#include "Entities/platform.h"
#include "Entities/enemy.h"
#include "image.h"
#include "audioHelpers.h"

class Level
{
public:
	const int  mLevelNumber;
	Hitbox mHitbox{ Hitbox() };

	
	bool mDoubleJumpAllowed{				false };
	bool mThrowProjectileAllowed{			false };
	bool mThrowDownwardProjectileAllowed{	false };
	bool mSlashAllowed{						false };
	bool mMustKillAllEnemies{				false };

	const Vect2 mPlayerStartingPosition;

	std::vector <Platform*>				mvpPlatforms{};
	std::vector <Platform*>				mvpAllNonStaticPlatforms{};
	std::vector <Platform*>				mvpActiveNonStaticPlatforms{};
	std::vector <AreaEffectPlatform*>	mvpAreaEffectPlatforms{};
	std::vector <Enemy*>				mvpAllEnemies{};
	std::vector <Enemy*>				mvpActiveEnemies{};
	std::vector <Collectible*>			mvpAllCollectibles{};
	std::vector <Collectible*>			mvpActiveCollectibles{};
	std::vector <CircleEffect*>			mvpBackgroundEffects{};

	EntityQuadTree mStaticEntities{		EntityQuadTree() };  // static platforms, area effect platforms
	EntityQuadTree mDynamicEntities{	EntityQuadTree() }; // active nonstatic platforms, enemies, collectibles, projectiles, + player

	std::string  mArtFileName{ "" };
	Hitbox		 mArtFileHitbox{ Hitbox() };	// in worldspace
	ImageObject  mArtFileImage{ ImageObject() };

	AudioDetails mAudioDetails{ AudioDetails("", 0, true, 0.6f) };

	LevelData mNextLevelData;

	Level(const int levelNumber, const Vect2 playerStartingPosition, const LevelInfo levelInfo, const LevelData nextLevelData);

	~Level();

	void resetStats();

	void resetToCheckpoint();

	void setUpActiveEntitiesVectors();

	void resetDynamicQuadTree();

	void removeInactiveEntitiesFromActiveEntitiesVector();

	std::vector <Platform*> getAllPlatforms() const;

	std::vector <Platform*> getAllActivePlatforms() const;

	std::vector <Entity*> getAllActiveEntities() const;

	Hitbox& getHitbox();

	void setUp(SDL_Renderer* pRenderer);

	std::vector<LevelData> getNextPossibleMiniGameLevels() const;

private:
	void setUpArtFileTexture(SDL_Renderer* pRenderer);
};

struct LevelChunk
{
	Hitbox mHitbox;

	LevelChunk(const CoordsX1Y1WidthHeight& coords);
	LevelChunk();

	void updateCoords(const Vect2& newVect2);

	Hitbox& getHitbox();
};

class World
{
public:
	const int mWorldNumber;
	std::vector <Level*> mvpLevels{};

	World(const int worldNumber);

	~World();
};