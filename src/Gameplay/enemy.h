#pragma once
#include <SDL3/SDL.h>
#include <stdio.h>
#include <iostream>
#include <string>
#include <chrono>

#include "entity.h"
#include "enemyPresets.h"

class Enemy : public Entity
{
protected:
	EAnimationType mNextAnimationToPlay{ EAnimationType_INVALID };
	EEnemyType     mEnemyType{			 EEnemyType_STANDARD };

	int  mProjectileCountDown{					0 };
	int  mProjectileInterval{					0 };
	bool mShouldShootProjectile{				false };
	int  mShotProjectileInvincibilityCountDown{ 0 };
	int  mShotProjectileInvincibilityInterval{	5 };
	bool mInvincibleToOwnProjectile{			false };
	
public:
	
	Enemy(const Vect2& positionInput, const EEnemyPreset& preset);

	~Enemy();

	void setUpEnemyBaseStats(const Vect2& positionInput, const EEnemyPreset& preset);

	void preTick() override;

	void tick() override;

	void postTick() override;


	void updateAnimationManager() override;

	void setNextAnimationToPlay(const EAnimationType nextAnimation);


	void updateProjectileCountDown();

	void resetProjectileCountDown();

	void shootProjectile();

	bool shouldShootProjectile() const;


	void updateInvincibilityCountDown();

	bool shouldTakeDamageFromProjectile(const std::string& projectileHostName);


	void resetStats() override;

	void resetToCheckpoint() override;

	void setUpAllTextures(SDL_Renderer* pRenderer);
};

class MultiStagedEnemy : public Enemy
{
protected:
	std::vector <ECharacterModes> mvStages{};
	int mCurStage{			 0 };
	int mCheckpointCurStage{ 0 };

public:
	MultiStagedEnemy(const Vect2& positionInput, const EEnemyPreset& pPreset);

	~MultiStagedEnemy();


	void nextState();


	void updateDamage() override;

	void died() override;
	

	void setCheckpointStats() override;

	void resetStats() override;

	void resetToCheckpoint() override;
};