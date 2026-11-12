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
	int mGameScreenLeft;
	int mGameScreenTop;

	// GAME WINDOW SIZE IN GAME UNITS
	const int mMinWindowWidth = 200;
	const int mMinWindowHeight = 200;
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
	
private:
	// create the window at min size and topleft
	void createWindow();

	// figure out what the size of the display the game is to be played on is
	// and set mScreenWidth and mScreenHeight accordingly
	// don't count taskbar and subtract room for the window border bar
	void setScreenSpace();

	// figure out what size to make the game window based on avail screen space
	// keep the game window in 16:9 ratio
	void getBestWindowSize();

	// set the window size and position to mGameScreen props
	void setWindowProps();

	// check window size is mGameScreen props and if not,
	// update accordingly
	void sanityCheck();
};