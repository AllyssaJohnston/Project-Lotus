#pragma once
#include <string>
#include "wtypes.h"
#include <SDL3/SDL.h>
#include "hitbox.h"

struct ScreenObject
{
	// ACTUAL DESKTOP SIZE IN PIXELS
	int mScreenWidth;
	int mScreenHeight;

	// GAME WINDOW SIZE IN PIXELS
	int mGameScreenWidth;
	int mGameScreenHeight;

	// GAME WINDOW SIZE IN GAME UNITS
	const int mGameLevelChunkWidth  = 1600;
	const int mGameLevelChunkHeight = 900;
	const Hitbox mGameLevelHitbox = Hitbox(0, mGameLevelChunkWidth, 0, mGameLevelChunkHeight);

	float mGameScreenToGameLevelChunkRatio;

	//with toolbar
	SDL_Window* mpWindow = NULL;
	// render space
	SDL_Surface* mpScreenSurface = NULL;
	SDL_Renderer* mpRenderer = NULL;

	ScreenObject();
	~ScreenObject();
	
	void fitWindowInsideViewable();

	void getBestScreenSize(int& windowX, int& windowY);
};