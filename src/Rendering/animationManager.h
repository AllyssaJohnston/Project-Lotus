#pragma once
#include <string>
#include <SDL3/SDL.h>
#include <vector>
#include "helpers.h"
#include "animation.h"
#include "ImageHelpers.h"
#include "Image.h"


class AnimationManager
{
private:
	std::vector <Animation*>	mvpAnimations;
	Animation*					mpCurAnimation;
	int							mCurOutfitIndex = 0;
	ImageObject*				mpCurImage;

public:
	AnimationManager();
	~AnimationManager();

	void setupAnimationManager(const std::vector <AnimationPreset>& vAnimationPresets, const EImageRendering howToDetermineWidthHeight);
	void setupAnimationManager(const std::vector <AnimationPreset>& vAnimationPresets, const int maxImageWidth, const int maxImageHeight, const EImageRendering howToDetermineWidthHeight);

	void setUpAnimation(const AnimationPreset& animationPreset, const EImageRendering howToDetermineWidthHeight);
	void setUpAnimation(const AnimationPreset& animationPreset, const int maxImageWidth, const int maxImageHeight, const EImageRendering howToDetermineWidthHeight);

	void setUpAllTextures(SDL_Renderer* pRenderer);

	void updateAnimation(const EAnimationType animationType);

	void changeAnimation(const EAnimationType animationType);

	void changeOutfit(const int outfitNum);

	bool haveAnimation(const EAnimationType animationType) const;

	void restartCurAnimation();

	void reset();

	bool isCurAnimationFinished() const;

	Animation* getCurAnimation() const;

	std::vector<ImageObject*>& getCurFrames() const;

	ImageObject* getCurImage() const;
};