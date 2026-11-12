#include <SDL3/SDL.h>
#include "screen.h"

void ScreenObject::fitWindowInsideViewable()
{
	if (mpWindow == NULL)
	{
		return;
	}

	SDL_DisplayID display = SDL_GetDisplayForWindow(mpWindow);
	SDL_Rect viewable = {};
	if (display == 0 || SDL_GetDisplayUsableBounds(display, &viewable) != 0 || viewable.w <= 0 || viewable.h <= 0)
	{
		if (display == 0 || SDL_GetDisplayBounds(display, &viewable) != 0 || viewable.w <= 0 || viewable.h <= 0)
		{
			return;
		}
	}

	int top = 0;
	int left = 0;
	int bottom = 0;
	int right = 0;
	SDL_GetWindowBordersSize(mpWindow, &top, &left, &bottom, &right);

	int clientWidth = viewable.w - left - right;
	int clientHeight = viewable.h - top - bottom;
	if (clientWidth < 1)
	{
		clientWidth = 1;
	}
	if (clientHeight < 1)
	{
		clientHeight = 1;
	}

	SDL_SetWindowSize(mpWindow, clientWidth, clientHeight);
	SDL_SetWindowPosition(mpWindow, viewable.x + left, viewable.y + top);

	mGameScreenWidth = clientWidth;
	mGameScreenHeight = clientHeight;
	mGameScreenToGameLevelChunkRatio = (float)mGameScreenWidth / (float)mGameLevelChunkWidth;
}

ScreenObject::ScreenObject()
{
	// Per-monitor v2: sizes below are physical pixels of the monitor the window opens on.
	SDL_SetHint("SDL_WINDOWS_DPI_AWARENESS", "permonitorv2");

	if (SDL_Init(SDL_INIT_VIDEO) < 0)
	{
		fprintf(stderr, "could not initialize sdl3: %s\n", SDL_GetError());
	}

	int windowX = SDL_WINDOWPOS_UNDEFINED;
	int windowY = SDL_WINDOWPOS_UNDEFINED;
	getBestScreenSize(windowX, windowY);

	mpWindow = SDL_CreateWindowWithPosition("lotusAdventure_sdl3", windowX, windowY, mGameScreenWidth, mGameScreenHeight, SDL_WINDOW_HIDDEN);
	if (mpWindow == NULL)
	{
		fprintf(stderr, "could not create window: %s\n", SDL_GetError());
	}

	fitWindowInsideViewable();
	if (mpWindow != NULL)
	{
		SDL_ShowWindow(mpWindow);
	}

	mpRenderer = SDL_CreateRenderer(mpWindow, NULL, SDL_RENDERER_ACCELERATED);
	if (mpRenderer == NULL) {
		fprintf(stderr, "could not create renderer: %s\n", SDL_GetError());
	}

	int pixelWidth = 0;
	int pixelHeight = 0;
	if (mpWindow != NULL && SDL_GetWindowSizeInPixels(mpWindow, &pixelWidth, &pixelHeight) == 0 && pixelWidth > 0 && pixelHeight > 0)
	{
		mGameScreenWidth = pixelWidth;
		mGameScreenHeight = pixelHeight;
		mGameScreenToGameLevelChunkRatio = (float)mGameScreenWidth / (float)mGameLevelChunkWidth;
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

void ScreenObject::getBestScreenSize(int& windowX, int& windowY)
{
	windowX = SDL_WINDOWPOS_UNDEFINED;
	windowY = SDL_WINDOWPOS_UNDEFINED;
	mScreenWidth = mGameLevelChunkWidth;
	mScreenHeight = mGameLevelChunkHeight;

	float mouseX = 0.0f;
	float mouseY = 0.0f;
	SDL_GetGlobalMouseState(&mouseX, &mouseY);
	const SDL_Point mousePoint = { (int)mouseX, (int)mouseY };
	SDL_DisplayID display = SDL_GetDisplayForPoint(&mousePoint);
	if (display == 0)
	{
		display = SDL_GetPrimaryDisplay();
	}

	const SDL_DisplayMode* mode = SDL_GetDesktopDisplayMode(display);
	if (mode != NULL && mode->w > 0 && mode->h > 0)
	{
		mScreenWidth = mode->w;
		mScreenHeight = mode->h;
	}

	SDL_Rect bounds = {};
	if (display != 0 && SDL_GetDisplayBounds(display, &bounds) == 0)
	{
		windowX = bounds.x;
		windowY = bounds.y;
		if (mode == NULL || mode->w <= 0 || mode->h <= 0)
		{
			mScreenWidth = bounds.w;
			mScreenHeight = bounds.h;
		}
	}

	float gameRatio = mScreenWidth / 16.0f;
	float gameWidth = (float)mScreenWidth;
	float gameHeight = gameRatio * 9.0f;
	while (gameHeight > mScreenHeight) // too tall, shrink width down until it fits
	{
		gameWidth -= 100.0f;
		gameRatio = gameWidth / 16.0f;
		gameHeight = gameRatio * 9.0f;
	}

	mGameScreenWidth = gameWidth;
	mGameScreenHeight = gameHeight;
	mGameScreenToGameLevelChunkRatio = (float)mGameScreenWidth / (float)mGameLevelChunkWidth;
}