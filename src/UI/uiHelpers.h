#pragma once
#include <SDL3/SDL.h>
#include <cmath>
#include <corecrt_math_defines.h>
#include "hitbox.h"
#include "screen.h"

#define degToRad(angleDegrees) ((float)(angleDegrees) * M_PI / 180.0f)
#define radToDeg(angleRadians) ((float)(angleRadians) * 180.0f / M_PI)

SDL_FRect hitboxToSourceRect(const Hitbox& hitbox, const Hitbox& cropHitbox, SDL_Surface* pSurface, const ScreenObject& screen);

SDL_FRect hitboxToSourceRect(const Hitbox& hitbox, const Hitbox& cropHitbox, SDL_Texture* pTexture, const ScreenObject& screen);

SDL_FRect hitboxToScreenRect(const Hitbox& hitbox, const ScreenObject& screen);

void drawCircle(const SDL_Color& color, const Vect2& center, const int radius, const ScreenObject& screen);

void drawRect(const Hitbox& hitboxRect, const SDL_Color& color, const ScreenObject& screen);
