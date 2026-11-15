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

class TextBox : public UIBox
{
public:
	ETextBoxFunction	mFunction				= ETextBoxFunction_INVALID;
	std::string			mMessage				= "invalid";

	std::vector<SDL_Texture*>* mvpCurTextures	= nullptr;
	std::vector<Hitbox>* mvpCurLineHitboxes		= nullptr;

	int	mOutlineWidth = 0;

	bool mSetUp = false;

private:
	ETextBoxState mState = ETextBoxState_NORMAL;
	bool mHighlighted = false;

	const std::string mFontFileName;
	int			mStandardFontSize		= -1;
	int			mHighlightedFontSize	= -1;
	int			mOrgStandardFontSize	= -1;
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

class ImageBox : public UIBox
{
public:
	int mRotation = 0;
	ImageObject* mpCurImageObject = nullptr;
	std::vector<ImageObject> mvImageObjects = {};

	ImageBox(const ImageBoxPreset preset, const UIPositionInfo positionInfo, const std::string fileName);

	ImageBox(const ImageBoxPreset preset, const UIPositionInfo positionInfo, const std::vector<std::string> vfileNames);

	~ImageBox();

	void updatePosFromBlockSpace(const Hitbox& blockSpace) override;

	void setUpTexture(SDL_Renderer* pRenderer) override;

	void updateCurImage(const int index);

private:
	void setUpImageObjects(const UIPositionInfo& positionInfo, const std::vector<std::string>& vfileNames);
};

class ShapeBox : public UIBox
{
public:
	EShapeBoxClass  mShapeType = EShapeBoxClass_INVALID;
	SDL_Color	    mColor;

	ShapeBox(const ShapeBoxPreset preset, const UIPositionInfo positionInfo, const SDL_Color color);

	void updatePosFromBlockSpace(const Hitbox& blockSpace) override;

	void setUpTexture(SDL_Renderer* pRenderer) override { ; }
};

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