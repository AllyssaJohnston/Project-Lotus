#include "enemy.h"


Enemy::Enemy(const Vect2 & positionInput, const EEnemyPreset & preset) { setUpEnemyBaseStats(positionInput, preset); }

Enemy::~Enemy() { Entity::~Entity(); }

void Enemy::setUpEnemyBaseStats(const Vect2& positionInput, const EEnemyPreset& preset)
{
	setUpBaseStats(preset);
	mAnimationManager.setupAnimationManager(preset.mvAnimationPresets, EImageRendering_GET_BEST_IMAGE_RATIO);
	mMovementManager.setupMovementManager(positionInput, preset);

	if (DEBUG && !DEMO)
	{
		mHitboxImage.setupImageObject("blue.bmp", preset.mWidth, preset.mHeight, EImageRendering_USE_WIDTH_AND_HEIGHT_INPUT);
	}

	mProjectileInterval  = preset.mProjectileInterval;
	mProjectileCountDown = mProjectileInterval;
}

void Enemy::preTick()
{
	Entity::preTick();
	mMovementManager.preTick();
	updateProjectileCountDown();
}

void Enemy::tick()
{
	Entity::tick();
	mMovementManager.tick();
}

void Enemy::postTick()
{
	Entity::postTick();
	updateAnimationManager();
	mMovementManager.postTick(true);
	mMovementManager.setCurFacingDirection(mMovementManager.getCurDirection());
}


void Enemy::updateAnimationManager()
{
	if (mNextAnimationToPlay != EAnimationType_INVALID)
	{
		mAnimationManager.updateAnimation(mNextAnimationToPlay);
		mNextAnimationToPlay = EAnimationType_INVALID;
	}
	else if (mMovementManager.getCurMode() == ECharacterModes_STATIC)
	{
		mAnimationManager.updateAnimation(EAnimationType_STATIONARY);
	}
	else if (mMovementManager.getMovementCode() == EEntityMovements_FLY)
	{
		mAnimationManager.updateAnimation(EAnimationType_FLY);
	}
	else if (mMovementManager.inJump())
	{
		mAnimationManager.updateAnimation(EAnimationType_JUMP);
	}
	else if (!mMovementManager.isOnGround())
	{
		mAnimationManager.updateAnimation(EAnimationType_FALL);
	}
	else if (mAnimationManager.getCurAnimation()->mMustFinish and mAnimationManager.isCurAnimationFinished() == false)
	{
		mAnimationManager.updateAnimation(mAnimationManager.getCurAnimation()->mAnimationType);
	}
	else if (mMovementManager.getMovementCode() == EEntityMovements_NONE or mMovementManager.getCurMode() == ECharacterModes_STATIC)
	{
		mAnimationManager.updateAnimation(EAnimationType_STATIONARY);
	}
	else
	{
		mAnimationManager.updateAnimation(EAnimationType_RUN);
	}
}

void Enemy::setNextAnimationToPlay(const EAnimationType nextAnimation) { mNextAnimationToPlay = nextAnimation; }


void Enemy::updateProjectileCountDown()
{
	mProjectileCountDown -= 1;
	if (mProjectileCountDown <= 0 and mProjectileInterval > 0)
	{
		mShouldShootProjectile = true;
	}
}

void Enemy::resetProjectileCountDown()
{
	mProjectileCountDown   = mProjectileInterval;
	mShouldShootProjectile = false;
}

void Enemy::shootProjectile()
{
	resetProjectileCountDown();
	setNextAnimationToPlay(EAnimationType_SHOOTING_PROJECTILE);
	mShotProjectileInvincibilityCountDown = mShotProjectileInvincibilityInterval;
	mInvincibleToOwnProjectile = true;
}

bool Enemy::shouldShootProjectile() const { return mShouldShootProjectile; }

void Enemy::updateInvincibilityCountDown()
{
	mShotProjectileInvincibilityCountDown -= 1;
	mInvincibleToOwnProjectile = mShotProjectileInvincibilityCountDown > 0;
}

bool Enemy::shouldTakeDamageFromProjectile(const std::string& projectileHostName) { return !(projectileHostName == mName and mInvincibleToOwnProjectile); }

void Enemy::resetStats()
{
	Entity::resetStats();
	mAnimationManager.reset();
	resetProjectileCountDown();
}

void Enemy::resetToCheckpoint()
{
	Entity::resetToCheckpoint();
	mAnimationManager.reset();
	resetProjectileCountDown();
}

void Enemy::setUpAllTextures(SDL_Renderer* pRenderer)
{
	mAnimationManager.setUpAllTextures(pRenderer);
	if (DEBUG)
	{
		mHitboxImage.setUpTexture(pRenderer);
	}
}



MultiStagedEnemy::MultiStagedEnemy(const Vect2& positionInput, const EEnemyPreset& preset) : Enemy(positionInput, preset), mvStages(preset.mvStages)
{
	setUpEnemyBaseStats(positionInput, preset);
	mEnemyType = EEnemyType_MULTISTAGED;
}

MultiStagedEnemy::~MultiStagedEnemy() { Enemy::~Enemy(); }


void MultiStagedEnemy::nextState() 
{
	mCurStage += 1;
	if (mCurStage >= (int)mvStages.size())
	{
		mAmAlive = false;
		mCurStage = (int)mvStages.size() - 1;
	}
	else
	{
		mMovementManager.setNextCharacterMode(mvStages[mCurStage]);
	}
}


void MultiStagedEnemy::updateDamage()
{
	if (mTookDamageThisFrame)
	{
		mFramesTakingDamage += 1;
	}
	else
	{
		mFramesTakingDamage = 0;
	}
	if (mFramesTakingDamage >= mFramesTakingDamageBeforeDeath)
	{
		nextState();
	}
}

void MultiStagedEnemy::died() { nextState(); }


void MultiStagedEnemy::setCheckpointStats() 
{
	Enemy::setCheckpointStats();
	mCheckpointCurStage = mCurStage;
	mCheckpointAmAlive = mAmAlive;
	mMovementManager.setCheckpointStats();
}

void MultiStagedEnemy::resetStats()
{
	Enemy::resetStats();
	mCurStage = 0;
}

void MultiStagedEnemy::resetToCheckpoint()
{
	Enemy::resetToCheckpoint();
	mCurStage = mCheckpointCurStage;
}