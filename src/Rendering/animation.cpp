#include "animation.h"

Outfit::~Outfit()
{
	for (ImageObject* pFrame : mvpFrames)
	{
		delete pFrame;
	}
	mvpFrames.clear();
}


Animation::Animation(const EAnimationType animationType, std::vector <Outfit*>& vpOutfits, const int curFrameNumber, const int frameRate, const bool mustFinish)
	: mAnimationType(animationType), mCurFrameNumber(curFrameNumber), mFrameRate(frameRate), mMustFinish(mustFinish)
{
	mvpOutfits = vpOutfits;
	mCurFrameNumber = curFrameNumber;
	mCountDown = frameRate;
}

Animation::~Animation()
{
	for (Outfit* pOutfit : mvpOutfits)
	{
		delete pOutfit;
	}
	mvpOutfits.clear();
}

void Animation::resetCountDown() { mCountDown = mFrameRate; }

void Animation::setNextAnimationFrameNumber()
{
	if (mCurFrameNumber == -1 or mCurFrameNumber == mvpOutfits[0]->mvpFrames.size() - 1)
	{
		mCurFrameNumber = 0;
	}
	else
	{
		mCurFrameNumber += 1;
	}
}

int Animation::getNextAnimationFrameNumber() { return mCurFrameNumber; }



AnimationPreset::AnimationPreset(const EAnimationType type, const std::vector<std::vector<std::string>>& vvOutfitsWithFrameNames, const int maxImageWidth, const int maxImageHeight,
	const int imageOffsetX, const int imageOffsetY, const int frameRate, const bool mustFinish) : mType(type), mvvOutfitsWithFrameNames(vvOutfitsWithFrameNames), mFrameRate(frameRate),
	mMustFinish(mustFinish), mMaxImageWidth(maxImageWidth), mMaxImageHeight(maxImageHeight), mImageOffsetX(imageOffsetX), mImageOffsetY(imageOffsetY) {
	;
}

AnimationPreset::AnimationPreset(const EAnimationType type, const std::vector<std::vector<std::string>>& vvOutfitsWithFrameNames, const int imageOffsetX, const int imageOffsetY,
	const int frameRate, const bool mustFinish) : mType(type), mvvOutfitsWithFrameNames(vvOutfitsWithFrameNames), mFrameRate(frameRate), mMustFinish(mustFinish),
	mMaxImageWidth(INT_MAX), mMaxImageHeight(INT_MAX), mImageOffsetX(imageOffsetX), mImageOffsetY(imageOffsetY) {
	;
}

AnimationPreset::AnimationPreset(const EAnimationType type, const std::vector<std::string>& vFrameNames, const int maxImageWidth, const int maxImageHeight,
	const int imageOffsetX, const int imageOffsetY, const int frameRate, const bool mustFinish) : mType(type), mvvOutfitsWithFrameNames(std::vector<std::vector<std::string>>{vFrameNames}),
	mFrameRate(frameRate), mMustFinish(mustFinish), mMaxImageWidth(maxImageWidth), mMaxImageHeight(maxImageHeight), mImageOffsetX(imageOffsetX), mImageOffsetY(imageOffsetY) {
	;
}

AnimationPreset::AnimationPreset(const EAnimationType type, const std::vector<std::string>& vFrameNames, int imageOffsetX, int imageOffsetY, int frameRate, bool mustFinish)
	: mType(type), mvvOutfitsWithFrameNames(std::vector<std::vector<std::string>>{vFrameNames}), mFrameRate(frameRate), mMustFinish(mustFinish),
	mMaxImageWidth(INT_MAX), mMaxImageHeight(INT_MAX), mImageOffsetX(imageOffsetX), mImageOffsetY(imageOffsetY) {
	;
}

AnimationPreset::AnimationPreset(const std::vector <std::string>& vFrameNames) : mType(EAnimationType_STATIONARY), mvvOutfitsWithFrameNames(std::vector<std::vector<std::string>>{vFrameNames}),
mFrameRate(0), mMustFinish(false), mMaxImageWidth(INT_MAX), mMaxImageHeight(INT_MAX), mImageOffsetX(0), mImageOffsetY(0) {
	;
}