#pragma once
#include <SDL3/SDL.h>
#include <SDL3/SDL_ttf.h>
#include <string>
#include "helpers.h"

struct StyleManager
{
	const static std::string headingFontName;
	const static std::string fontName;
	const static SDL_Color lightPink;
	const static SDL_Color pink;
	const static SDL_Color lightYellow;
	const static SDL_Color sunYellow;
	const static SDL_Color lightBlue;
	const static SDL_Color white;
	const static SDL_Color oliveGreen;
	const static SDL_Color red;
	const static SDL_Color navy;
	const static SDL_Color black;
	const static SDL_Color gray;
	const static SDL_Color slate;
	const static SDL_Color darkSlate;
	const static SDL_Color hintBlue;
	const static SDL_Color gold;
	const static SDL_Color green;
	const static SDL_Color blue;
	const static SDL_Color purple;
	const static SDL_Color clear;
	const static SDL_Color darkGreen;

	// combat menus
	const static int panelX1			= 880;
	const static int panelY1			= 375;
	const static int panelWidth			= 700;
	const static int panelHeight		= 450;
	const static int panelHeadingHeight	= 100;
	const static int panelBodyHeight	= 350;

	const static int headingText	= 28;
	const static int optionText		= 28;
	const static int detailText		= 16;
	const static int bullet			= 20;

	StyleManager() { ; }

	~StyleManager();
};

SDL_Color blendColors(const SDL_Color* pColor1, const SDL_Color* pColor2, const float blendPercent);

SDL_Color worldTypeToColor(EWorldType worldType);