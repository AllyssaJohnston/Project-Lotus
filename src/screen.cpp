#include <SDL3/SDL.h>
#include "screen.h"

ScreenObject::ScreenObject()
{
	getBestScreenSize();

	if (SDL_Init(SDL_INIT_VIDEO) < 0)
	{
		fprintf(stderr, "could not initialize sdl3: %s\n", SDL_GetError());
	}

	mpWindow = SDL_CreateWindow("lotusAdventure_sdl3", mGameScreenWidth, mGameScreenHeight, 0);
	if (mpWindow == NULL)
	{
		fprintf(stderr, "could not create window: %s\n", SDL_GetError());
	}

	mpRenderer = SDL_CreateRenderer(mpWindow, NULL, SDL_RENDERER_ACCELERATED);
	if (mpRenderer == NULL) {
		fprintf(stderr, "could not create renderer: %s\n", SDL_GetError());
	}

	mpScreenSurface = SDL_CreateSurface(mGameScreenWidth, mGameScreenHeight,SDL_PIXELFORMAT_RGBA8888);
	if (mpScreenSurface == NULL) {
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

void ScreenObject::getBestScreenSize()
{
	RECT 	   desktopWindow;
	const HWND desktopWindowRef = GetDesktopWindow();
	GetWindowRect(desktopWindowRef, &desktopWindow);
	int dpi = GetDpiForWindow(desktopWindowRef);
	float windowsScaleSetting = dpi / 96.0f;
	mScreenWidth = desktopWindow.right;
	mScreenHeight = desktopWindow.bottom;

	float gameRatio = mScreenWidth / 16.0f;
	float gameWidth = (float)mScreenWidth;
	float gameHeight = gameRatio * 9.0f;

	while (gameHeight > mScreenHeight) // too tall, shrink width down until it fits
	{
		gameWidth -= 100.0f;
		gameRatio  = gameWidth / 16.0f;
		gameHeight = gameRatio * 9.0f;
	}

	mGameScreenWidth  = (int)(gameWidth * windowsScaleSetting);
	mGameScreenHeight = (int)(gameHeight * windowsScaleSetting);
	mGameScreenToGameLevelChunkRatio = (float)mGameScreenWidth / (float)mGameLevelChunkWidth;
}