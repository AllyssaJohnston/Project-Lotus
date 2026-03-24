#pragma once
#include <string>
#include <SDL3/SDL.h>
#include <vector>
#include <list>
#include <cmath>
#include "helpers.h"
#include "ImageHelpers.h"

class ImageObject
{
private:
	SDL_Surface* mpSurface = nullptr;
	SDL_Texture* mpTexture = nullptr;
	
public:
	EDirection   mChunkDirection = EDirection_INVALID;
	int          mNumChunks   = 1;
	int			 mIdealImageWidth = -1;
	int			 mIdealImageHeight = -1;
	float        mImageRatioUsed = -1.0f;
	int			 mImageOffsetX = 0;
	int          mImageOffsetY = 0;

	ImageObject() { ; }
	ImageObject(const std::string& fileName, const int maxWidth, const int maxHeight, const EHowToDetermineWidthHeight howToDetermineWidthHeight);
	ImageObject(const std::string& fileName, const float imageRatio);

	~ImageObject();

	void setupImageObject(const std::string& fileName, const int maxWidth, const int maxHeight, const EHowToDetermineWidthHeight howToDetermineWidthHeight);
	void setupImageObject(const std::string& fileName, const float imageRatio);

	SDL_Surface* getSurface() const;

	float getHalfIdealImageWidth() const;
	float getHalfIdealImageHeight() const;
	 
	float getImageRatioUsed() const;

	void setTexture(SDL_Texture* texture);
	void setUpTexture(SDL_Renderer* pRenderer);
	SDL_Texture* getTexture() const;

	void setImageOffset(int imageOffsetX, int imageOffsetY);
};


struct ImageAsset
{
	SDL_Surface* mpSurface = nullptr;
	SDL_Texture* mpTexture = nullptr;
	std::string mFileName;

	~ImageAsset();
};

class AssetManager
{
private:
	static std::list<ImageAsset> mlImageAssets;

public:

	static SDL_Surface* getSurfaceFromFile(const std::string& fileName);
	static SDL_Texture* getTextureFromSurface(SDL_Renderer* pRenderer, const SDL_Surface* pSurface);

	static void destroyAssets();
};