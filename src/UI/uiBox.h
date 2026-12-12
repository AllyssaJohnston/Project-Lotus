#pragma once
#include <SDL3/SDL.h>
#include <SDL3/SDL_ttf.h>
#include <string>
#include <vector>
#include <map>
#include <iostream>
#include "globals.h"
#include "hitbox.h"
#include "uiBoxPresets.h"
#include "image.h"
#include "UIElement.h"
#include "uiboxHelpers.h"
#include "loggingManager.h"

class UIBox : public UIElement
{
public:
	const UIBoxData	mData;
	bool			mShow		= true;
	Hitbox*			mpCurHitbox	= nullptr;
	EUIBoxClass		mBoxType	= EUIBoxClass_INVALID;

	UIBox(const UIBoxData data);
	virtual ~UIBox();

	virtual Hitbox& getHitbox() override;

	virtual Hitbox& getCropbox() override;

	bool isActive() override;
};