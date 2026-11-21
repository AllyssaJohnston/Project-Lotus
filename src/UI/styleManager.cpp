#include "styleManager.h"

const std::string StyleManager::fontName = { "fonts/Roboto-Regular.ttf" };
const std::string StyleManager::headingFontName = { "fonts/Lotus-Bold.ttf" };
const SDL_Color StyleManager::lightPink     = {245, 108, 169, 1};
const SDL_Color StyleManager::pink			= {170, 10,  80,  1};
const SDL_Color StyleManager::lightYellow	= {255, 250, 200, 1};
const SDL_Color StyleManager::white			= {255, 255, 255, 1};
const SDL_Color StyleManager::oliveGreen	= {60,  110, 20,  1};
const SDL_Color StyleManager::sunYellow		= {240, 230, 60,  1};
const SDL_Color StyleManager::lightBlue		= {110, 243, 250, 1};
const SDL_Color StyleManager::red			= {255, 40,  30,  1};
const SDL_Color StyleManager::navy			= {20,  0,   110, 1};
const SDL_Color StyleManager::black			= {0,   0,   0,   1};
const SDL_Color StyleManager::gray			= {30,  40,  40,  1};
const SDL_Color StyleManager::slate			= {61,  84,  87,  1};
const SDL_Color StyleManager::darkSlate		= {35,  45,  46,  1};
const SDL_Color StyleManager::hintBlue      = {221, 255, 253, 1};
const SDL_Color StyleManager::gold			= {181, 160, 0,   1};
const SDL_Color StyleManager::green			= {0,	166, 44,  1};
const SDL_Color StyleManager::blue			= {0,	34,  184, 1};
const SDL_Color StyleManager::purple		= {112, 0,	 181, 1};
const SDL_Color StyleManager::darkGreen		= {3,   31,  2,   1};
const SDL_Color StyleManager::clear         = {0,   0,   0,   0};


StyleManager::~StyleManager() { }

SDL_Color blendColors(const SDL_Color* pColor1, const SDL_Color* pColor2, const float blendPercent)
{
	SDL_Color newColor;
	newColor.r = Uint8(pColor1->r * (1 - blendPercent)) + Uint8(pColor2->r * blendPercent);
	newColor.g = Uint8(pColor1->g * (1 - blendPercent)) + Uint8(pColor2->g * blendPercent);
	newColor.b = Uint8(pColor1->b * (1 - blendPercent)) + Uint8(pColor2->b * blendPercent);
	newColor.a = 1;
	return newColor;
}


SDL_Color worldTypeToColor(EWorldType worldType)
{
	switch (worldType)
	{
	case EWorldType_EARTH:		return StyleManager::green;
	case EWorldType_FIRE:		return StyleManager::red;
	case EWorldType_WATER:		return StyleManager::blue;
	case EWorldType_AIR:		return StyleManager::purple;
	default:					return StyleManager::black;
	}
}