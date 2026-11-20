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
#include "UIElement.h"
#include "uiBox.h"
#include "uiboxHelpers.h"
#include "loggingManager.h"


class TextBox : public UIBox
{
public:
	ETextBoxFunction	mFunction = ETextBoxFunction_INVALID;
	std::string			mMessage = "invalid";

	std::vector<SDL_Texture*>* mvpCurTextures = nullptr;
	std::vector<Hitbox>* mvpCurLineHitboxes = nullptr;

	int	mOutlineWidth = 0;

	bool mSetUp = false;

private:
	ETextBoxState mState = ETextBoxState_NORMAL;
	bool mHighlighted = false;

	const std::string mFontFileName;
	int			mStandardFontSize = -1;
	int			mHighlightedFontSize = -1;
	int			mOrgStandardFontSize = -1;
	int			mOrgHighlightedFontSize = -1;
	int			mMaxFontSizeGivenText = FontSizeChart::mMinFontSize;

	std::vector <std::string> mvTextLines = {};

	const int mOrgMaxWidth;
	const int mOrgMaxHeight;

	Hitbox mStandardHitbox = Hitbox();
	Hitbox mHighlightedHitbox = Hitbox();
	std::vector<Hitbox> mvCurLineStandardHitboxes = {};
	std::vector<Hitbox> mvCurLineHighlightedHitboxes = {};

	std::vector<SDL_Texture*> mvpStandardTextures = {};
	std::vector<SDL_Texture*> mvpHighlightedTextures = {};
	std::vector<SDL_Texture*> mvpDisabledTextures = {};

	SDL_Color mStandardTextColor;
	SDL_Color mHighlightedTextColor;
	SDL_Color mDisabledTextColor;

	SDL_Color mStandardTextBoxColor;
	SDL_Color mHighlightedTextBoxColor;
	SDL_Color mDisabledTextBoxColor;
	SDL_Color mHighlightedDisabledTextBoxColor;

	SDL_Color mOutlineColor;
	SDL_Color mHighlightedOutlineColor;
	SDL_Color mDisabledOutlineColor;

public:
	TextBox(const TextBoxPreset preset, ETextBoxFunction textBoxFunction, const UIPositionInfo positionInfo,
		const std::string& fileName, const TextBoxSizeInfo sizeInfo, const TextBoxColorInfo colorInfo);

	~TextBox();

	void setUp(SDL_Renderer* pRenderer);

	void updateTextScaling(const float textScaling, SDL_Renderer* pRenderer);

	void updateMessage(SDL_Renderer* pRenderer, const std::string textMessage);

	void setUpTexture(SDL_Renderer* pRenderer) override;


	bool getIsHighlighted() const;

	void changeIsHighlighted(const bool highlighted);

	void changeIsDisabled(const bool disabled);


	SDL_Color getTextBoxColor() const;

	SDL_Color getTextColor() const;

	SDL_Color getOutlineColor() const;

	void updateHitboxes();

	void updatePosFromBlockSpace(const Hitbox& blockSpace) override;

private:
	SDL_Point getTextRenderSize(const int line) const;
	SDL_Point getTextRenderSize(const int line, const bool isHighlighted) const;

	void changeState(ETextBoxState state);

	int calcMaxFontSizeGivenText() const;

	Hitbox& getCurHitboxForState();

	std::vector<Hitbox>& getCurLineHitboxesForState();

	std::vector<SDL_Texture*>& getTexturesForState();

	void updateTextLines(const std::string text);

	void updateHitboxesInternal(const bool isHighlighted, Hitbox& hitbox, std::vector<Hitbox>& vHitboxes);

	void deleteTextures();
};
