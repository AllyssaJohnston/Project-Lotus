#pragma once
#include "menuHelpers.h"



void printBlock(const UIBlock& block, const ScreenObject& screen)
{
	if (block.mBackgroundColor.a != 0)
	{
		drawRect(block.mHitbox, block.mBackgroundColor, screen);
	}
}

void printTextBox(const TextBox& textBox, const ScreenObject& screen)
{	
	const Hitbox& hitbox = *textBox.mpCropHitbox;
	
	// outline box
	const SDL_Color& curOutlineColor = textBox.getOutlineColor();
	if (textBox.mOutlineWidth != 0 && curOutlineColor.a != 0)
	{
		drawRect(hitbox, curOutlineColor, screen);
	}

	// background box
	const SDL_Color& curTextBoxColor = textBox.getTextBoxColor();
	if (curTextBoxColor.a != 0)
	{
		if (textBox.mOutlineWidth == 0)
		{
			drawRect(hitbox, curTextBoxColor, screen);
		}
		else
		{
			drawRect(Hitbox(Vect2(hitbox.getTopLeft().getX() + textBox.mOutlineWidth, hitbox.getTopLeft().getY() + textBox.mOutlineWidth), hitbox.getWidth() - 2 * textBox.mOutlineWidth, hitbox.getHeight() - 2 * textBox.mOutlineWidth), curTextBoxColor, screen);
		}
	}

	// TODO, crop text to show just the region in the crop box
	// text
	for (int i = 0; i < (*(textBox.mvpCurTextures)).size(); i++)
	{
		const Hitbox& curLineBox = (*(textBox.mvpCurLineHitboxes))[i];
		SDL_FRect destinationText = hitboxToScreenRect(curLineBox, screen);
		SDL_RenderTexture(screen.mpRenderer, (*(textBox.mvpCurTextures))[i], NULL, &destinationText);
	}
}

void printImageBox(const ImageBox& imageBox, const ScreenObject& screen)
{
	SDL_FRect rect = hitboxToScreenRect(*imageBox.mpCurHitbox, screen);
	const int rotation = imageBox.mRotation;

	SDL_RenderTextureRotated(screen.mpRenderer, imageBox.mpCurImageObject->getTexture(), NULL, &rect, rotation, NULL, SDL_FLIP_NONE);
}

void printShapeBox(const ShapeBox& shapeBox, const ScreenObject& screen)
{
	if (shapeBox.mColor.a != 0)
	{
		const Hitbox& hitbox = *shapeBox.mpCurHitbox;
		switch (shapeBox.mShapeType)
		{
		case EShapeBoxClass_CIRCLE: drawCircle(shapeBox.mColor, hitbox.getCenter(), hitbox.getWidth() / 2, screen); break;
		case EShapeBoxClass_RECT:   drawRect(hitbox, shapeBox.mColor, screen);										break;
		default: SDL_assert(false); break;
		}
	}
}

void printHealthBox(const HealthBox& healthBox, const ScreenObject& screen)
{
	printShapeBox(healthBox.mBoundingBox, screen);
	printShapeBox(healthBox.mHealthLeftBox, screen);
	printTextBox(healthBox.mHealthText, screen);
}