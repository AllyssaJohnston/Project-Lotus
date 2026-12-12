#pragma once
#include <string>
#include <vector>
#include "image.h"

enum EAnimationType
{
	EAnimationType_INVALID = -1,
	EAnimationType_NONE,
	EAnimationType_SINGLE,
	EAnimationType_STATIONARY,
	EAnimationType_RUN,
	EAnimationType_JUMP,
	EAnimationType_FALL,
	EAnimationType_FLY,
	EAnimationType_GRABBING,
	EAnimationType_SHOOTING_PROJECTILE,
	EAnimationType_PLAY,
	EAnimationType_WALL_GRIP,
	EAnimationType_MAX
};

struct Outfit
{
	std::vector <ImageObject*> mvpFrames;

	~Outfit();
};

struct Animation
{
	const EAnimationType			mAnimationType = EAnimationType_INVALID;
	std::vector <Outfit*>			mvpOutfits;
	int								mCurFrameNumber = 0;
	const int						mFrameRate = 0;
	int								mCountDown = 0;
	const bool						mMustFinish = false;

	Animation(const EAnimationType animationType, std::vector <Outfit*>& vpOutfits, const int curFrameNumber, const int frameRate, const bool mustFinish);

	~Animation();

	void resetCountDown();

	void setNextAnimationFrameNumber();

	int getNextAnimationFrameNumber();
};

struct AnimationPreset
{
	EAnimationType mType;
	std::vector <std::vector <std::string>> mvvOutfitsWithFrameNames;

	int  mFrameRate;
	bool mMustFinish;

	int mMaxImageWidth;
	int mMaxImageHeight;

	int mImageOffsetX;
	int mImageOffsetY;

	AnimationPreset(const EAnimationType type, const std::vector <std::vector <std::string>>& vvOutfitsWithFrameNames, const int maxImageWidth, const int maxImageHeight, const int imageOffsetX, const int imageOffsetY, const int frameRate, const bool mustFinish);
	AnimationPreset(const EAnimationType type, const std::vector <std::vector <std::string>>& vvOutfitsWithFrameNames, const int imageOffsetX, const int imageOffsetY, const int frameRate, const bool mustFinish);

	AnimationPreset(const EAnimationType type, const std::vector <std::string>& vFrameNames, const int maxImageWidth, const int maxImageHeight, const int imageOffsetX, const int imageOffsetY, const int frameRate, const bool mustFinish);
	AnimationPreset(const EAnimationType type, const std::vector <std::string>& vFrameNames, const int imageOffsetX, const int imageOffsetY, const int frameRate, const bool mustFinish);

	AnimationPreset(const std::vector <std::string>& vFrameNames);
};