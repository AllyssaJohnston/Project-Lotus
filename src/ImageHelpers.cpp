#include "ImageHelpers.h"

float getBestImageRatio(SDL_Surface* pSurface, const int maxWidth, const int maxHeight)
{
	float imageRatioByWidth  = float(pSurface->w) / maxWidth;
	float imageRatioByHeight = float(pSurface->h) / maxHeight;

	float imageHeightByWidthRatio = pSurface->h / imageRatioByWidth;
	if (imageHeightByWidthRatio > int((float)maxHeight * 1.05f)) 
	{
		return imageRatioByHeight;
	}
	else
	{
		return imageRatioByWidth;
	}
}