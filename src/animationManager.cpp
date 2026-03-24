#include "animationManager.h"


Outfit::~Outfit()
{
	for (ImageObject* frame : mvpFrames)
	{
		delete frame;
	}
}


Animation::Animation(EAnimationType animationType, std::vector <Outfit*>& vpOutfits, int curFrameNumber, int frameRate, bool mustFinish)
{
	mAnimationType = animationType;
	mvpOutfits = vpOutfits;
	mCurFrameNumber = curFrameNumber;
	mFrameRate = frameRate;
	mCountDown = frameRate;
	mMustFinish = mustFinish;
}

Animation::~Animation()
{
	for (Outfit* outfit : mvpOutfits)
	{
		delete outfit;
	}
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



AnimationPreset::AnimationPreset(EAnimationType type, std::vector <std::vector <std::string>>& vvOutfitsWithFrameNames, int maxImageWidth, int maxImageHeight, int imageOffsetX, int imageOffsetY, int frameRate, bool mustFinish)
		{ setUpByRef(type, vvOutfitsWithFrameNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, frameRate, mustFinish); }

AnimationPreset::AnimationPreset(EAnimationType type, std::vector <std::vector <std::string>>& vvOutfitsWithFrameNames, int imageOffsetX, int imageOffsetY, int frameRate, bool mustFinish)
		{ setUpByRef(type, vvOutfitsWithFrameNames, INT_MAX, INT_MAX, imageOffsetX, imageOffsetY, frameRate, mustFinish); }

AnimationPreset::AnimationPreset(EAnimationType type, std::vector <std::string>& vFrameNames, int maxImageWidth, int maxImageHeight, int imageOffsetX, int imageOffsetY, int frameRate, bool mustFinish)
		{ setUpByVal(type, std::vector<std::vector<std::string>>{vFrameNames}, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, frameRate, mustFinish); }

AnimationPreset::AnimationPreset(EAnimationType type, std::vector <std::string>& vFrameNames, int imageOffsetX, int imageOffsetY, int frameRate, bool mustFinish)
		{ setUpByVal(type, std::vector<std::vector<std::string>>{vFrameNames}, INT_MAX, INT_MAX, imageOffsetX, imageOffsetY, frameRate, mustFinish); }

void AnimationPreset::setUpByRef(EAnimationType type, std::vector <std::vector <std::string>>& vvOutfitsWithFrameNames, int maxImageWidth, int maxImageHeight, int imageOffsetX, int imageOffsetY, int frameRate, bool mustFinish)
{
	mType = type;
	mvvOutfitsWithFrameNames = vvOutfitsWithFrameNames;
	mFrameRate = frameRate;
	mMustFinish = mustFinish;

	mMaxImageWidth = maxImageWidth;
	mMaxImageHeight = maxImageHeight;

	mImageOffsetX = imageOffsetX;
	mImageOffsetY = imageOffsetY;
}

void AnimationPreset::setUpByVal(EAnimationType type, std::vector <std::vector <std::string>> vvOutfitsWithFrameNames, int maxImageWidth, int maxImageHeight, int imageOffsetX, int imageOffsetY, int frameRate, bool mustFinish) 
	{ setUpByRef(type, vvOutfitsWithFrameNames, maxImageWidth, maxImageHeight, imageOffsetX, imageOffsetY, frameRate, mustFinish); }



AnimationManager::AnimationManager()
{
	mpCurAnimation = nullptr;
	mpCurImage = nullptr;
}

AnimationManager::~AnimationManager()
{
	for (Animation* animation : mvpAnimations)
	{
		delete animation;
	}
	mpCurAnimation = nullptr;
	mpCurImage = nullptr;
}

void AnimationManager::setupAnimationManager(const std::vector <AnimationPreset>& vAnimationPresets, EHowToDetermineWidthHeight howToDetermineWidthHeight)
{
	for (const AnimationPreset& preset : vAnimationPresets)
	{
		setUpAnimation(preset, howToDetermineWidthHeight);
	}
	mpCurAnimation = mvpAnimations[0];
	mpCurImage = mpCurAnimation->mvpOutfits[mCurOutfitIndex]->mvpFrames[0];
}

void AnimationManager::setupAnimationManager(const std::vector <AnimationPreset>& vAnimationPresets, int maxImageWidth, int maxImageHeight, EHowToDetermineWidthHeight howToDetermineWidthHeight)
{
	for (const AnimationPreset& preset : vAnimationPresets)
	{
		setUpAnimation(preset, maxImageWidth, maxImageHeight, howToDetermineWidthHeight);
	}
	mpCurAnimation = mvpAnimations[0];
	mpCurImage = mpCurAnimation->mvpOutfits[mCurOutfitIndex]->mvpFrames[0];
}

void AnimationManager::setUpAnimation(const AnimationPreset& animationPreset, EHowToDetermineWidthHeight howToDetermineWidthHeight)
		{ setUpAnimation(animationPreset, animationPreset.mMaxImageWidth, animationPreset.mMaxImageHeight, howToDetermineWidthHeight); }

void AnimationManager::setUpAnimation(const AnimationPreset& animationPreset, int maxImageWidth, int maxImageHeight, EHowToDetermineWidthHeight howToDetermineWidthHeight)
{
	std::vector <Outfit*> vpOutfits;
	float imageRatio = -1;
	SDL_Surface* pSurface = nullptr;

	switch (howToDetermineWidthHeight)
	{
	case EHowToDetermineWidthHeight_GET_BEST_IMAGE_RATIO:
		for (int countOutfit = 0; countOutfit < (int)animationPreset.mvvOutfitsWithFrameNames.size(); countOutfit++)
		{
			Outfit* pCurOutfit = new Outfit();
			for (int countFrame = 0; countFrame < (int)animationPreset.mvvOutfitsWithFrameNames[countOutfit].size(); countFrame++)
			{
				ImageObject* pCurImageObject;
				if (countFrame == 0)
				{
					pCurImageObject = new ImageObject(animationPreset.mvvOutfitsWithFrameNames[countOutfit][countFrame], maxImageWidth, maxImageHeight, howToDetermineWidthHeight);
					imageRatio = pCurImageObject->getImageRatioUsed();
				}
				else
				{
					pCurImageObject = new ImageObject(animationPreset.mvvOutfitsWithFrameNames[countOutfit][countFrame], imageRatio);
				}
				pCurImageObject->setImageOffset(animationPreset.mImageOffsetX, animationPreset.mImageOffsetY);
				pCurOutfit->mvpFrames.push_back(pCurImageObject);
				pCurImageObject = nullptr;
			}
			vpOutfits.push_back(pCurOutfit);
			pCurOutfit = nullptr;
		}
		break;

	case EHowToDetermineWidthHeight_SPLICE:
		EDirection spliceDirection;
		int numSplices;

		int idealImageWidth;
		int idealImageHeight;

		pSurface = AssetManager::getSurfaceFromFile("./ArtFiles/" + animationPreset.mvvOutfitsWithFrameNames[0][0]);
		imageRatio = getBestImageRatio(pSurface, maxImageWidth, maxImageHeight);

		// is entire image width greater than height
		if (maxImageWidth > maxImageHeight)
		{
			// splice horizontally
			int imageWidth = int(pSurface->w / imageRatio);
			numSplices = (int)floor((float)maxImageWidth / (float)imageWidth);
			spliceDirection = EDirection_RIGHT;
			int gap = maxImageWidth - (numSplices * imageWidth);
			idealImageWidth = imageWidth + (gap / numSplices);
			idealImageHeight = int(pSurface->h / imageRatio);

		}
		else
		{
			// splice vertically
			int imageHeight = int(pSurface->h / imageRatio);
			numSplices = (int)floor((float)maxImageHeight / (float)imageHeight);
			spliceDirection = EDirection_DOWN;
			int gap = maxImageHeight - (numSplices * imageHeight);
			idealImageHeight = imageHeight + (gap / numSplices);
			idealImageWidth = int(pSurface->w / imageRatio);
		}

		for (int countOutfit = 0; countOutfit < (int)animationPreset.mvvOutfitsWithFrameNames.size(); countOutfit++)
		{
			Outfit* pCurOutfit = new Outfit();
			for (int countFrame = 0; countFrame < (int)animationPreset.mvvOutfitsWithFrameNames[countOutfit].size(); countFrame++)
			{
				ImageObject* pCurImageObject = new ImageObject(animationPreset.mvvOutfitsWithFrameNames[countOutfit][countFrame], idealImageWidth, idealImageHeight, EHowToDetermineWidthHeight_USE_WIDTH_AND_HEIGHT_INPUT);
				pCurImageObject->mNumChunks = numSplices;
				pCurImageObject->mChunkDirection = spliceDirection;
				pCurImageObject->setImageOffset(animationPreset.mImageOffsetX, animationPreset.mImageOffsetY);
				pCurOutfit->mvpFrames.push_back(pCurImageObject);
				pCurImageObject = nullptr;
			}
			vpOutfits.push_back(pCurOutfit);
			pCurOutfit = nullptr;
		}
		break;

	default:
		for (int countOutfit = 0; countOutfit < (int)animationPreset.mvvOutfitsWithFrameNames.size(); countOutfit++)
		{
			Outfit* pCurOutfit = new Outfit();
			for (int countFrame = 0; countFrame < (int)animationPreset.mvvOutfitsWithFrameNames[countOutfit].size(); countFrame++)
			{
				ImageObject* curImageObject = new ImageObject(animationPreset.mvvOutfitsWithFrameNames[countOutfit][countFrame], maxImageWidth, maxImageHeight, howToDetermineWidthHeight);
				pCurOutfit->mvpFrames.push_back(curImageObject);
				curImageObject = nullptr;
			}
			vpOutfits.push_back(pCurOutfit);
			pCurOutfit = nullptr;
		}
		break;
	}
	int curFrameNumber = 0;
	mvpAnimations.push_back(new Animation(animationPreset.mType, vpOutfits, curFrameNumber, animationPreset.mFrameRate, animationPreset.mMustFinish));
	mpCurImage = vpOutfits[0]->mvpFrames[0];
}

void AnimationManager::setUpAllTextures(SDL_Renderer* pRenderer)
{
	for (Animation* pAnimation : mvpAnimations)
	{
		for (Outfit* pOutfit : pAnimation->mvpOutfits)
		{
			for (ImageObject* pImageObject : pOutfit->mvpFrames)
			{
				pImageObject->setTexture(AssetManager::getTextureFromSurface(pRenderer, pImageObject->getSurface()));
			}
		}
	}
}

void AnimationManager::updateAnimation(EAnimationType animationType)
{
	if (haveAnimation(animationType))
	{
		if (mpCurAnimation->mAnimationType != animationType and (!mpCurAnimation->mMustFinish or isCurAnimationFinished()))
		{
			changeAnimation(animationType);
		}
		if (mpCurAnimation->mCountDown == 0)
		{
			mpCurAnimation->setNextAnimationFrameNumber();
			mpCurImage = mpCurAnimation->mvpOutfits[mCurOutfitIndex]->mvpFrames[mpCurAnimation->getNextAnimationFrameNumber()];
			mpCurAnimation->resetCountDown();
		}
		else
		{
			mpCurAnimation->mCountDown -= 1;
		}
	}
}

bool AnimationManager::haveAnimation(EAnimationType animationType) const
{
	for (const Animation* const pAnimation : mvpAnimations)
	{
		if (pAnimation->mAnimationType == animationType)
		{
			return true;
		}
	}
	return false;
}

void AnimationManager::changeAnimation(EAnimationType animationType)
{
	restartCurAnimation();
	for (Animation* const pAnimation : mvpAnimations)
	{
		if (pAnimation->mAnimationType == animationType)
		{
			mpCurAnimation = pAnimation;
			mpCurImage = mpCurAnimation->mvpOutfits[mCurOutfitIndex]->mvpFrames[0];
		}
	}
}

void AnimationManager::changeOutfit(int outfitNum)
{
	if (outfitNum > -1 and outfitNum < (int)mpCurAnimation->mvpOutfits.size())
	{
		mCurOutfitIndex = outfitNum;
		mpCurImage = mpCurAnimation->mvpOutfits[mCurOutfitIndex]->mvpFrames[mpCurAnimation->mCurFrameNumber];
	}
	else
	{
		SDL_assert(false);
	}
}

void AnimationManager::restartCurAnimation()
{
	mpCurAnimation->mCurFrameNumber = 0;
	mpCurAnimation->resetCountDown();
	mpCurImage = mpCurAnimation->mvpOutfits[mCurOutfitIndex]->mvpFrames[0];
}

void AnimationManager::reset() { changeAnimation(mvpAnimations[0]->mAnimationType); }

bool AnimationManager::isCurAnimationFinished() const 
	{ return (mpCurAnimation->mCurFrameNumber == (int)mpCurAnimation->mvpOutfits[mCurOutfitIndex]->mvpFrames.size() - 1) and mpCurAnimation->mCountDown == 0; }

Animation* AnimationManager::getCurAnimation() const { return mpCurAnimation; }

std::vector<ImageObject*>& AnimationManager::getCurFrames() const { return mpCurAnimation->mvpOutfits[mCurOutfitIndex]->mvpFrames; }

ImageObject* AnimationManager::getCurImage() const { return mpCurImage; }