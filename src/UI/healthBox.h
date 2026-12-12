#pragma once
#include "uiBox.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_ttf.h>
#include "textBox.h"
#include "shapeBox.h"

class HealthBox : public UIBox
{
public:

	ShapeBox mBoundingBox;
	ShapeBox mHealthLeftBox;
	TextBox	 mHealthText;

	HealthBox(const HealthBoxPreset preset, const UIPositionInfo positionInfo, const std::string& fontFileName, int textSize, const SDL_Color healthColor, const SDL_Color backgroundColor, const SDL_Color textColor);

	void updatePosFromBlockSpace(const Hitbox& blockSpace) override;

	void updateMessage(SDL_Renderer* pRenderer, const std::string updatedMessage, float curRatio);

	void updateRatio(float curRatio);

	void setUpTexture(SDL_Renderer* pRenderer) override { ; }
};