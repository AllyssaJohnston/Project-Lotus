#pragma once
#include "menuHelpers.h"

void printBlockBackground(const UIBlock& block, const Hitbox& parentCropBox, const ScreenObject& screen)
{
	if (parentCropBox.getWidth() == 0 || parentCropBox.getHeight() == 0)
	{
		return;
	}
	if (block.mBackgroundColor.a != 0)
	{
		drawRect(parentCropBox, block.mBackgroundColor, screen);
	}
}

void printTextBox(const TextBox& textBox, const Hitbox& parentCropBox, const ScreenObject& screen)
{	
	const Hitbox& hitbox = *textBox.mpCurHitbox;
	const Hitbox croppedDestBox = restrictToParentBox(hitbox, parentCropBox);
	if (croppedDestBox.getWidth() == 0 || croppedDestBox.getHeight() == 0)
	{
		return;
	}

	// outline box
	const SDL_Color& curOutlineColor = textBox.getOutlineColor();
	if (textBox.mOutlineWidth != 0 && curOutlineColor.a != 0)
	{
		drawRect(croppedDestBox, curOutlineColor, screen);
	}

	// background box
	const SDL_Color& curTextBoxColor = textBox.getTextBoxColor();
	if (curTextBoxColor.a != 0)
	{
		if (textBox.mOutlineWidth == 0)
		{
			drawRect(croppedDestBox, curTextBoxColor, screen);
		}
		else
		{
			drawRect(Hitbox(Vect2(croppedDestBox.getTopLeft().getX() + textBox.mOutlineWidth, croppedDestBox.getTopLeft().getY() + textBox.mOutlineWidth), croppedDestBox.getWidth() - 2 * textBox.mOutlineWidth, croppedDestBox.getHeight() - 2 * textBox.mOutlineWidth), curTextBoxColor, screen);
		}
	}

	// text
	for (int i = 0; i < (int)(*(textBox.mvpCurTextures)).size(); i++)
	{
		const Hitbox& curLineBox = (*(textBox.mvpCurLineHitboxes))[i];
		const Hitbox croppedDestLineBox = restrictToParentBox(curLineBox, parentCropBox);
		if (croppedDestLineBox.getWidth() == 0 || croppedDestLineBox.getHeight() == 0)
		{
			continue;
		}
		const SDL_FRect destinationText = hitboxToScreenRect(croppedDestLineBox, screen);
		if (curLineBox == croppedDestLineBox)
		{
			SDL_RenderTexture(screen.mpRenderer, (*(textBox.mvpCurTextures))[i], NULL,			&destinationText);
		}
		else
		{
			const SDL_FRect sourceText = hitboxToSourceRect(curLineBox, croppedDestLineBox, (*(textBox.mvpCurTextures))[i], screen);
			SDL_RenderTexture(screen.mpRenderer, (*(textBox.mvpCurTextures))[i], &sourceText,	&destinationText);
		}
	}
}

void printImageBox(const ImageBox& imageBox, const Hitbox& parentCropBox, const ScreenObject& screen)
{
	const Hitbox croppedDestBox = restrictToParentBox(*imageBox.mpCurHitbox, parentCropBox);
	if (croppedDestBox.getWidth() == 0 || croppedDestBox.getHeight() == 0)
	{
		return;
	}
	const SDL_FRect destRect = hitboxToScreenRect(croppedDestBox, screen);
	const int rotation = imageBox.mRotation;
	if (*imageBox.mpCurHitbox == croppedDestBox)
	{
		SDL_RenderTextureRotated(screen.mpRenderer, imageBox.mpCurImageObject->getTexture(), NULL,			&destRect, rotation, NULL, SDL_FLIP_NONE);
	}
	else
	{
		const SDL_FRect sourceRect = hitboxToSourceRect(*imageBox.mpCurHitbox, croppedDestBox, imageBox.mpCurImageObject->getSurface(), screen);
		SDL_RenderTextureRotated(screen.mpRenderer, imageBox.mpCurImageObject->getTexture(), &sourceRect,	&destRect, rotation, NULL, SDL_FLIP_NONE);
	}
}

void printShapeBox(const ShapeBox& shapeBox, const Hitbox& parentCropBox, const ScreenObject& screen)
{
	if (shapeBox.mColor.a != 0)
	{
		const Hitbox& hitbox = *shapeBox.mpCurHitbox;
		const Hitbox croppedBox = restrictToParentBox(hitbox, parentCropBox);
		if (croppedBox.getWidth() == 0 || croppedBox.getHeight() == 0)
		{
			return;
		}
		switch (shapeBox.mShapeType)
		{
		case EShapeBoxClass_CIRCLE: drawCircle(shapeBox.mColor, hitbox.getCenter(), hitbox.getWidth() / 2, screen); break;
		case EShapeBoxClass_RECT:   drawRect(hitbox, shapeBox.mColor, screen);										break;
		default: SDL_assert(false); break;
		}
	}
}

void printHealthBox(const HealthBox& healthBox, const Hitbox& parentCropBox, const ScreenObject& screen)
{
	printShapeBox(healthBox.mBoundingBox, parentCropBox, screen);
	printShapeBox(healthBox.mBoundingBox, parentCropBox, screen);
	printShapeBox(healthBox.mHealthLeftBox, parentCropBox, screen);
	printTextBox(healthBox.mHealthText, parentCropBox, screen);
}