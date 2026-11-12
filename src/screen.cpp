#include <SDL3/SDL.h>
#include "screen.h"

ScreenObject::ScreenObject()
{
	createWindow();
	if (mpWindow == NULL)
	{
		return;
	}

	setScreenSpace();
	getBestWindowSize();
	setWindowProps();

	SDL_ShowWindow(mpWindow);

	mpRenderer = SDL_CreateRenderer(mpWindow, NULL, SDL_RENDERER_ACCELERATED);
	if (mpRenderer == NULL) {
		fprintf(stderr, "could not create renderer: %s\n", SDL_GetError());
	}

	sanityCheck();

	mpScreenSurface = SDL_CreateSurface(mGameScreenWidth, mGameScreenHeight,SDL_PIXELFORMAT_RGBA8888);
	if (mpScreenSurface == NULL) 
	{
		fprintf(stderr, "could not create SURFACE: %s\n", SDL_GetError());
	}
}

ScreenObject::~ScreenObject()
{
	SDL_DestroySurface(mpScreenSurface);
	SDL_DestroyRenderer(mpRenderer);
	SDL_DestroyWindow(mpWindow);
	SDL_Quit();
}

void ScreenObject::createWindow()
{
	// Per-monitor v2: sizes below are physical pixels of the monitor the window opens on.
	SDL_SetHint("SDL_WINDOWS_DPI_AWARENESS", "permonitorv2");

	if (SDL_Init(SDL_INIT_VIDEO) < 0)
	{
		fprintf(stderr, "could not initialize sdl3: %s\n", SDL_GetError());
	}

	mpWindow = SDL_CreateWindowWithPosition("lotusAdventure_sdl3", 0, 0, mMinWindowWidth, mMinWindowHeight, SDL_WINDOW_HIDDEN);
	if (mpWindow == NULL)
	{
		fprintf(stderr, "could not create window: %s\n", SDL_GetError());
	}
}

void ScreenObject::setScreenSpace()
{
	// attempt to get the native screen the game is being launched from
	float mouseX = 0.0f;
	float mouseY = 0.0f;
	SDL_GetGlobalMouseState(&mouseX, &mouseY);
	const SDL_Point mousePoint = { (int)mouseX, (int)mouseY };
	SDL_DisplayID display = SDL_GetDisplayForPoint(&mousePoint);
	if (display == 0)
	{
		display = SDL_GetPrimaryDisplay();
	}

	// get the screen space of the display
	SDL_Rect viewable = {};
	if (display == 0 || SDL_GetDisplayUsableBounds(display, &viewable) != 0 || viewable.w <= 0 || viewable.h <= 0)
	{
		return;
	}

	// remove borders from the available window space
	int top = 0;
	int left = 0;
	int bottom = 0;
	int right = 0;
	SDL_GetWindowBordersSize(mpWindow, &top, &left, &bottom, &right);

	// set the screen width and height that can be played with
	mScreenWidth = std::max(viewable.w - left - right, mMinWindowWidth);
	mScreenHeight = std::max(viewable.h - top - bottom, mMinWindowHeight);
	mGameScreenTop = viewable.y + top;
	mGameScreenLeft = viewable.x + left;
}

void ScreenObject::getBestWindowSize()
{
	// determine the best window size, given the actual screen space, that maintains the 16x9 ratio
	float gameRatio = mScreenWidth / 16.0f;
	float gameWidth = (float)mScreenWidth;
	float gameHeight = gameRatio * 9.0f;
	while (gameHeight > mScreenHeight) // too tall, shrink width down until it fits
	{
		gameWidth -= 100.0f;
		gameRatio = gameWidth / 16.0f;
		gameHeight = gameRatio * 9.0f;
	}

	// pixel size of the window to create
	mGameScreenWidth = (int)gameWidth;
	mGameScreenHeight = (int)gameHeight;
	mGameScreenToGameLevelChunkRatio = (float)mGameScreenWidth / (float)mGameLevelChunkWidth;
}

void ScreenObject::setWindowProps()
{
	int sizeReturn = SDL_SetWindowSize(mpWindow, mGameScreenWidth, mGameScreenHeight); 
	SDL_assert(sizeReturn == 0);
	int posReturn = SDL_SetWindowPosition(mpWindow, mGameScreenLeft, mGameScreenTop);
	SDL_assert(posReturn == 0);
}

void ScreenObject::sanityCheck()
{
	int pixelWidth = 0;
	int pixelHeight = 0;
	if (mpWindow != NULL && SDL_GetWindowSizeInPixels(mpWindow, &pixelWidth, &pixelHeight) == 0 && pixelWidth > 0 && pixelHeight > 0)
	{
		SDL_assert(pixelWidth == mGameScreenWidth && pixelHeight == mGameScreenHeight);
		mGameScreenWidth = pixelWidth;
		mGameScreenHeight = pixelHeight;
		mGameScreenToGameLevelChunkRatio = (float)mGameScreenWidth / (float)mGameLevelChunkWidth;
	}
}