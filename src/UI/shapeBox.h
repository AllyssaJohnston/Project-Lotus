#pragma once
#include <SDL3/SDL.h>
#include "UIBox.h"

class ShapeBox : public UIBox
{
public:
	EShapeBoxClass  mShapeType = EShapeBoxClass_INVALID;
	SDL_Color	    mColor;

	ShapeBox(const ShapeBoxPreset preset, const UIPositionInfo positionInfo, const SDL_Color color);

	void updatePosFromBlockSpace(const Hitbox& blockSpace) override;

	void setUpTexture(SDL_Renderer* pRenderer) override { ; }
};
