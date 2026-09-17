#include "uiHelpers.h"

void drawCircle(const SDL_Color& color, const Vect2& center, const int radius, const ScreenObject& screen)
{
	SDL_Renderer* pRenderer = screen.mpRenderer;

	float actualCenterX = center.getX() * screen.mGameScreenToGameLevelChunkRatio;
	float actualCenterY = center.getY() * screen.mGameScreenToGameLevelChunkRatio;
	float actualRadius = radius * screen.mGameScreenToGameLevelChunkRatio;

	for (int degrees = 0; degrees < 360; degrees++)
	{
		for (int curRadius = 0; curRadius < actualRadius; curRadius++)
		{
			float radians = (float)degToRad(degrees);
			float curX = actualCenterX + (cos(radians) * curRadius);
			float curY = actualCenterY + (sin(radians) * curRadius);
			float alpha = (actualRadius - curRadius) / actualRadius;
			SDL_SetRenderDrawColor(pRenderer, color.r, color.g, color.b, Uint8(alpha));
			SDL_RenderPoint(pRenderer, curX, curY);
		}
	}
}

void drawRect(const Hitbox& hitboxRect, const SDL_Color& color, const ScreenObject& screen)
{
	SDL_Renderer* pRenderer = screen.mpRenderer;
	SDL_SetRenderDrawColor(pRenderer, color.r, color.g, color.b, color.a);
	SDL_FRect rect = hitboxToScreenRect(hitboxRect, screen);
	SDL_RenderFillRect(pRenderer, &rect);
}

SDL_FRect hitboxToSourceRect(const Hitbox& hitbox, const Hitbox& cropHitbox, SDL_Surface* pSurface, const ScreenObject& screen)
{
	const Vect2 sourceOffset = cropHitbox.getTopLeft() - hitbox.getTopLeft();
	const float virtualToPrintRatio = (float)pSurface->w / (float)hitbox.getWidth() * screen.mGameScreenToGameLevelChunkRatio;

	// in print pixel size
	const float cropOffsetX = sourceOffset.getX() * virtualToPrintRatio;
	const float cropOffsetY = sourceOffset.getY() * virtualToPrintRatio;
	const float cropPrintWidth  = cropHitbox.getWidth()  * virtualToPrintRatio;
	const float cropPrintHeight = cropHitbox.getHeight() * virtualToPrintRatio;

	return SDL_FRect { cropOffsetX, cropOffsetY, cropPrintWidth, cropPrintHeight };
}

SDL_FRect hitboxToSourceRect(const Hitbox& hitbox, const Hitbox& cropHitbox, SDL_Texture* pTexture, const ScreenObject& screen)
{
	int textureWidth = 0;
	SDL_QueryTexture(pTexture, NULL, NULL, &textureWidth, NULL);
	const Vect2 sourceOffset = cropHitbox.getTopLeft() - hitbox.getTopLeft();
	const float virtualToPrintRatio = (float)textureWidth / (float)hitbox.getWidth() * screen.mGameScreenToGameLevelChunkRatio;

	// in print pixel size
	const float cropOffsetX = sourceOffset.getX() * virtualToPrintRatio;
	const float cropOffsetY = sourceOffset.getY() * virtualToPrintRatio;
	const float cropPrintWidth = cropHitbox.getWidth() * virtualToPrintRatio;
	const float cropPrintHeight = cropHitbox.getHeight() * virtualToPrintRatio;

	return SDL_FRect{ cropOffsetX, cropOffsetY, cropPrintWidth, cropPrintHeight };
}

SDL_FRect hitboxToScreenRect(const Hitbox& hitbox, const ScreenObject& screen)
{
	return SDL_FRect{	hitbox.getTopLeft().getX() * screen.mGameScreenToGameLevelChunkRatio,
						hitbox.getTopLeft().getY() * screen.mGameScreenToGameLevelChunkRatio,
						hitbox.getWidth() * screen.mGameScreenToGameLevelChunkRatio,
						hitbox.getHeight() * screen.mGameScreenToGameLevelChunkRatio };
}