#include "image.h"

std::list<ImageAsset> AssetManager::mlImageAssets;

ImageObject::ImageObject(const std::string& fileName, const int maxWidth, const int maxHeight, const EHowToDetermineWidthHeight howToDetermineWidthHeight)
		{ setupImageObject(fileName, maxWidth, maxHeight, howToDetermineWidthHeight); }

ImageObject::ImageObject(const std::string& fileName, const float imageRatio) { setupImageObject(fileName, imageRatio); }

ImageObject::~ImageObject() // asset manager is in charge of deleting the surfaces
{
	mpSurface = nullptr;
	mpTexture = nullptr;
}

void ImageObject::setupImageObject(const std::string& fileName, const int maxWidth, const int maxHeight, const EHowToDetermineWidthHeight howToDetermineWidthHeight)
{
	std::string filePath =  "./ArtFiles/" + fileName;
	mpSurface = AssetManager::getSurfaceFromFile(filePath);
	SDL_assert(mpSurface);

	if (howToDetermineWidthHeight == EHowToDetermineWidthHeight_GET_BEST_IMAGE_RATIO) 
	{
		mImageRatioUsed  = getBestImageRatio(mpSurface, maxWidth, maxHeight);

		mIdealImageWidth  = int(mpSurface->w / mImageRatioUsed);
		mIdealImageHeight = int(mpSurface->h / mImageRatioUsed);
	}
	else if (howToDetermineWidthHeight == EHowToDetermineWidthHeight_USE_WIDTH_AND_HEIGHT_INPUT)
	{
		mImageRatioUsed = -1.0;
		mIdealImageWidth  = maxWidth;
		mIdealImageHeight = maxHeight;
	}
	else if (EHowToDetermineWidthHeight_CHUNK_IMAGES)
	{
		//chunk
		float imageRatio = (maxWidth > maxHeight) ? float(mpSurface->h) / float(maxHeight) : float(mpSurface->w) / float(maxWidth);
		mIdealImageWidth  = int(mpSurface->w / imageRatio);
		mIdealImageHeight = int(mpSurface->h / imageRatio);

		if (maxHeight > maxWidth)
		{
			mNumChunks = (int)std::ceil(float(maxHeight) / float(mIdealImageHeight));
			mChunkDirection = EDirection_DOWN;
		}
		else
		{
			mNumChunks = (int)std::ceil(float(maxWidth) / float(mIdealImageWidth));
			mChunkDirection = EDirection_RIGHT;
		}
	}
	else
	{
		SDL_assert(false);
	}
}

void ImageObject::setupImageObject(const std::string& fileName, const float imageRatio)
{
	std::string filePath =  "./ArtFiles/" + fileName;
	mpSurface = AssetManager::getSurfaceFromFile(filePath);
	SDL_assert(mpSurface);
	if (mpSurface)
	{
		mIdealImageWidth	= int(mpSurface->w / imageRatio);
		mIdealImageHeight	= int(mpSurface->h / imageRatio);
	}
}

SDL_Surface* ImageObject::getSurface() const { return mpSurface; }

float ImageObject::getHalfIdealImageWidth() const { return float(mIdealImageWidth) / 2; }

float ImageObject::getHalfIdealImageHeight() const { return float(mIdealImageHeight) / 2; }

float ImageObject::getImageRatioUsed() const { return mImageRatioUsed; }

void ImageObject::setTexture(SDL_Texture* pTexture) { mpTexture = pTexture; }

void ImageObject::setUpTexture(SDL_Renderer* pRenderer) { setTexture(AssetManager::getTextureFromSurface(pRenderer, mpSurface)); }

SDL_Texture* ImageObject::getTexture() const { return mpTexture; }

void ImageObject::setImageOffset(int imageOffsetX, int imageOffsetY)
{
	mImageOffsetX = imageOffsetX;
	mImageOffsetY = imageOffsetY;
}


ImageAsset::~ImageAsset()
{
	mpSurface = nullptr;
	mpTexture = nullptr;
}



SDL_Surface* AssetManager::getSurfaceFromFile(const std::string& fileName)
{
	for (ImageAsset& asset : mlImageAssets)
	{
		if (fileName == asset.mFileName)
		{	
			return asset.mpSurface;
		}
	}

	SDL_Surface* pSurface = SDL_LoadBMP(fileName.c_str());
	if (pSurface == NULL)
	{
		const char* theError = SDL_GetError();
		SDL_assert(pSurface);
	}
	ImageAsset imageAsset = { pSurface, nullptr, fileName };
	mlImageAssets.push_front(imageAsset);
	return pSurface;
}

SDL_Texture* AssetManager::getTextureFromSurface(SDL_Renderer* pRenderer, const SDL_Surface* pSurface)
{
	for (ImageAsset& asset : mlImageAssets)
	{
		if (pSurface == asset.mpSurface)
		{
			//Check see if it has a texture yet
			if (asset.mpTexture == nullptr)
			{
				asset.mpTexture = SDL_CreateTextureFromSurface(pRenderer, asset.mpSurface);
				if (asset.mpTexture == nullptr)
				{
					const char* theError = SDL_GetError();
					SDL_assert(asset.mpTexture);
				}
			}
			return asset.mpTexture;
		}
	}
	return nullptr;
}

void AssetManager::destroyAssets()
{
	for (ImageAsset& iter : mlImageAssets)
	{
		SDL_DestroySurface(iter.mpSurface);
		SDL_DestroyTexture(iter.mpTexture);
	}
}