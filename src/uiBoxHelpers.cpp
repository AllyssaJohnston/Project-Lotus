#include "uiBoxHelpers.h"


UIBoxData::UIBoxData(EUIBoxValueToDisplay gameStatToDisplay, int combatCharacterIndex, bool showDuringAllCharacters, int attackNum, ECombatAttackCategoryType attackCategory, 
	EUIBoxType type, std::vector <EMiniGameState>& vMiniGameStateWhenToShowList) : mGameStatToDisplay(gameStatToDisplay), mCombatCharacterIndex(combatCharacterIndex),
	mShowDuringAllCharacters(showDuringAllCharacters), mAttackNum(attackNum), mAttackCategory(attackCategory), mType(type), mvMiniGameStateWhenToShowList(vMiniGameStateWhenToShowList) { ; }



UIPositionInfo::UIPositionInfo(EUIPositionAlign positionAlignH, EUIPositionAlign positionAlignV, Hitbox hitbox, Edges margins)
	: mPositionAlignH(positionAlignH), mPositionAlignV(positionAlignV), mMaxWidth(hitbox.getWidth()), mMaxHeight(hitbox.getHeight()), mMargins(margins)
{ mPosition = hitbox.getTopLeft() + Vect2(margins.mLeft, margins.mTop) - Vect2(margins.mRight, margins.mBottom); }

UIPositionInfo::UIPositionInfo(EUIPositionAlign positionAlignH, EUIPositionAlign positionAlignV, int maxWidth, int maxHeight, Edges margins)
	: mPositionAlignH(positionAlignH), mPositionAlignV(positionAlignV), mMaxWidth(maxWidth), mMaxHeight(maxHeight), mMargins(margins)
	{ mPosition = Vect2(0, 0); }

UIPositionInfo::UIPositionInfo(int rotation, EUIPositionAlign positionAlignH, EUIPositionAlign positionAlignV, Hitbox hitbox, Edges margins)
	: mRotation(rotation), mPositionAlignH(positionAlignH), mPositionAlignV(positionAlignV), mMaxWidth(hitbox.getWidth()), mMaxHeight(hitbox.getHeight()), mMargins(margins)
	{ mPosition = hitbox.getTopLeft() + Vect2(margins.mLeft, margins.mTop) - Vect2(margins.mRight, margins.mBottom); }

UIPositionInfo::UIPositionInfo(int rotation, EUIPositionAlign positionAlignH, EUIPositionAlign positionAlignV, int maxWidth, int maxHeight, Edges margins)
	: mRotation(rotation), mPositionAlignH(positionAlignH), mPositionAlignV(positionAlignV), mMaxWidth(maxWidth), mMaxHeight(maxHeight), mMargins(margins) 
	{ mPosition = Vect2(0, 0); }


TextBoxSizeInfo::TextBoxSizeInfo(int standardSize, int highlightSize, int outlineWidth) : mStandardFontSize(standardSize), mHighlightedFontSize(highlightSize), mOutlineWidth(outlineWidth) { ; }

TextBoxSizeInfo::TextBoxSizeInfo(int standardSize, int highlightSize) :mStandardFontSize(standardSize), mHighlightedFontSize(highlightSize) { ; }

TextBoxSizeInfo::TextBoxSizeInfo(int standardSize) : mStandardFontSize(standardSize), mHighlightedFontSize(standardSize) { ; }


TextBoxColorInfo::TextBoxColorInfo(SDL_Color standardTextColor, SDL_Color highlightedTextColor, SDL_Color standardTextBoxColor, SDL_Color highlightedTextBoxColor, 
		SDL_Color outlineColor, SDL_Color highlightedOutlineColor)
		: mStandardTextColor(standardTextColor), mHighlightedTextColor(highlightedTextColor), mStandardTextBoxColor(standardTextBoxColor), mHighlightedTextBoxColor(highlightedTextBoxColor),
		mOutlineColor(outlineColor), mHighlightedOutlineColor(highlightedOutlineColor) 
{ 
	mDisabledOutlineColor = StyleManager::black;
	mDisabledTextBoxColor = StyleManager::slate;
	mHighlightedDisabledTextBoxColor = StyleManager::darkSlate;
	mDisabledTextColor = StyleManager::black;
}

TextBoxColorInfo::TextBoxColorInfo(SDL_Color standardTextColor, SDL_Color standardTextBoxColor) : mStandardTextColor(standardTextColor), mHighlightedTextColor(standardTextColor), 
	mStandardTextBoxColor(standardTextBoxColor), mHighlightedTextBoxColor(standardTextBoxColor) 
{ 
	mDisabledOutlineColor = StyleManager::clear;
	mDisabledTextBoxColor = StyleManager::clear;
	mHighlightedDisabledTextBoxColor = StyleManager::clear;
	mDisabledTextColor = StyleManager::clear;
}

TextBoxColorInfo::TextBoxColorInfo(SDL_Color standardTextColor) : mStandardTextColor(standardTextColor), mHighlightedTextColor(standardTextColor)
{
	mStandardTextBoxColor				= StyleManager::clear;
	mHighlightedTextBoxColor			= StyleManager::clear;
	mDisabledOutlineColor				= StyleManager::clear;
	mDisabledTextBoxColor				= StyleManager::clear;
	mHighlightedDisabledTextBoxColor	= StyleManager::clear;
	mDisabledTextColor					= StyleManager::clear;
}



void FontSizeChart::createFontChart(const char* fontName, SDL_Renderer* pRenderer)
{
	for (int i = mMinFontSize; i <= mMaxFontSize; i++)
	{
		TTF_Font* font = TTF_OpenFont(fontName, i);
		SDL_Surface* pSurface = TTF_RenderUTF8_Blended(font, "BB", { 0, 0, 0, 1 });
		TTF_CloseFont(font);
		SDL_Texture* pTexture = SDL_CreateTextureFromSurface(pRenderer, pSurface);
		SDL_DestroySurface(pSurface);
		SDL_Point size;
		SDL_QueryTexture(pTexture, NULL, NULL, &size.x, &size.y);
		size.x /= 2;
		SDL_DestroyTexture(pTexture);
		font = nullptr;
		pSurface = nullptr;
		pTexture = nullptr;
		mFontChart[fontName][i] = size;
	}
}

