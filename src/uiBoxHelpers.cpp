#include "uiBoxHelpers.h"

std::map<const std::string, std::map<int, SDL_Point>> FontSizeChart::mFontChart;

UIBoxData::UIBoxData(EUIBoxValueToDisplay gameStatToDisplay, int combatCharacterIndex, bool showDuringAllCharacters, int attackNum, ECombatActionCategoryType attackCategory, 
	EUIBoxType type, std::vector <EMiniGameState>& vMiniGameStateWhenToShowList, LevelData levelData) : mGameStatToDisplay(gameStatToDisplay), mCombatCharacterIndex(combatCharacterIndex),
	mShowDuringAllCharacters(showDuringAllCharacters), mActionNum(attackNum), mActionCategory(attackCategory), mType(type), mvMiniGameStateWhenToShowList(vMiniGameStateWhenToShowList), mLevelData(levelData) { ; }



UIPositionInfo::UIPositionInfo(const EUIPositionAlign positionAlignH, const EUIPositionAlign positionAlignV, const Hitbox hitbox, const Edges margins)
	: mPositionAlignH(positionAlignH), mPositionAlignV(positionAlignV), mMaxWidth(hitbox.getWidth()), mMaxHeight(hitbox.getHeight()), mMargins(margins)
{ mPosition = hitbox.getTopLeft() + Vect2(margins.mLeft, margins.mTop) - Vect2(margins.mRight, margins.mBottom); }

UIPositionInfo::UIPositionInfo(const EUIPositionAlign positionAlignH, const EUIPositionAlign positionAlignV, const int maxWidth, const int maxHeight, const Edges margins)
	: mPositionAlignH(positionAlignH), mPositionAlignV(positionAlignV), mMaxWidth(maxWidth), mMaxHeight(maxHeight), mMargins(margins)
	{ mPosition = Vect2(0, 0); }

UIPositionInfo::UIPositionInfo(const int rotation, const EUIPositionAlign positionAlignH, const EUIPositionAlign positionAlignV, const Hitbox hitbox, const Edges margins)
	: mRotation(rotation), mPositionAlignH(positionAlignH), mPositionAlignV(positionAlignV), mMaxWidth(hitbox.getWidth()), mMaxHeight(hitbox.getHeight()), mMargins(margins)
	{ mPosition = hitbox.getTopLeft() + Vect2(margins.mLeft, margins.mTop) - Vect2(margins.mRight, margins.mBottom); }

UIPositionInfo::UIPositionInfo(const int rotation, const EUIPositionAlign positionAlignH, const EUIPositionAlign positionAlignV, const int maxWidth, const int maxHeight, const  Edges margins)
	: mRotation(rotation), mPositionAlignH(positionAlignH), mPositionAlignV(positionAlignV), mMaxWidth(maxWidth), mMaxHeight(maxHeight), mMargins(margins) 
	{ mPosition = Vect2(0, 0); }


TextBoxSizeInfo::TextBoxSizeInfo(const int standardSize, const int highlightSize, const int outlineWidth) : mStandardFontSize(standardSize), mHighlightedFontSize(highlightSize), 
		mOutlineWidth(outlineWidth) { ; }

TextBoxSizeInfo::TextBoxSizeInfo(const int standardSize, const int highlightSize) :mStandardFontSize(standardSize), mHighlightedFontSize(highlightSize) { ; }

TextBoxSizeInfo::TextBoxSizeInfo(const int standardSize) : mStandardFontSize(standardSize), mHighlightedFontSize(standardSize) { ; }


TextBoxColorInfo::TextBoxColorInfo(const SDL_Color standardTextColor, const SDL_Color highlightedTextColor, const SDL_Color standardTextBoxColor, const SDL_Color highlightedTextBoxColor,
		const SDL_Color outlineColor, const SDL_Color highlightedOutlineColor)
		: mStandardTextColor(standardTextColor), mHighlightedTextColor(highlightedTextColor), mStandardTextBoxColor(standardTextBoxColor), mHighlightedTextBoxColor(highlightedTextBoxColor),
		mOutlineColor(outlineColor), mHighlightedOutlineColor(highlightedOutlineColor) {; }

TextBoxColorInfo::TextBoxColorInfo(SDL_Color standardTextColor, SDL_Color standardTextBoxColor) : mStandardTextColor(standardTextColor), mHighlightedTextColor(standardTextColor), 
	mStandardTextBoxColor(standardTextBoxColor), mHighlightedTextBoxColor(standardTextBoxColor), mDisabledOutlineColor(StyleManager::clear), mDisabledTextBoxColor(StyleManager::clear),
	mHighlightedDisabledTextBoxColor(StyleManager::clear), mDisabledTextColor(StyleManager::clear) { ; }

TextBoxColorInfo::TextBoxColorInfo(SDL_Color standardTextColor) : mStandardTextColor(standardTextColor), mHighlightedTextColor(standardTextColor), mStandardTextBoxColor(StyleManager::clear),
		mHighlightedTextBoxColor(StyleManager::clear), mDisabledOutlineColor(StyleManager::clear), mDisabledTextBoxColor(StyleManager::clear), 
		mHighlightedDisabledTextBoxColor(StyleManager::clear), mDisabledTextColor(StyleManager::clear) { ; }



void FontSizeChart::createFontChart(const std::string& fontName, SDL_Renderer* pRenderer)
{
	for (int i = mMinFontSize; i <= mMaxFontSize; i++)
	{
		TTF_Font* font = TTF_OpenFont(fontName.c_str(), i);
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
		mFontChart[fontName.c_str()][i] = size;
	}
}