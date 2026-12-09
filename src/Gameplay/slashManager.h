#pragma once
#include <SDL3/SDL.h>
#include <cmath>
#include <corecrt_math_defines.h>
#include <chrono>
#include "helpers.h"
#include "hitbox.h"
#include "Movement/movementManager.h"
#include "Entities/entity.h"
#include "Entities/projectilePresets.h"
#include "uiHelpers.h"

int getEntityDistance(const Entity& entity, const Entity& otherEntity, const Hitbox& slashHitbox, const int degrees);

struct EntityDistance
{
	Entity& mEntity;
	int mDistance{ INT_MAX };

	EntityDistance(Entity& entity, const int distance);

	~EntityDistance() { ; }
};

class SlashManager
{
	int mSpaceFromPlayer{ 10 };
public:
	EDirection mCurSlashDirection{		EDirection_RIGHT };
	EDirection mCurPathDirection{		EDirection_DOWN };
	int mCurRotation{					0 };
	int mRotationInterval{				5 };
	int mRotationTickCountDown{			0 };
	int mRotationTickCountDownInterval{ 1 };
	bool mCurSlash{						false };
	std::chrono::time_point<std::chrono::steady_clock> mTimeOfLastSlash{};

	int mSlashLength{					80 };
	Vect2 mCenterOfRotation{			Vect2(0, 0) };
	Hitbox mHitbox{						Hitbox(Vect2(0,0), 10, 10) };
	AnimationManager mAnimationManager{ AnimationManager() };
	ImageObject mTipHitboxImage{		ImageObject() };
	ImageObject mHitboxImage{			ImageObject() };
	int mImageRotation{					180 };

	SlashManager();

	void startSlash(MovementManager& playerMovementManager);

	void updateCurCenterPoint(MovementManager& playerMovementManager);

	void tick(MovementManager& playerMovementManager);

	void setUpAllTextures(SDL_Renderer* pRenderer);
};