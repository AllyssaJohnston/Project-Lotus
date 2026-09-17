#include "uiBox.h"

UIBox::UIBox(const UIBoxData data) : mData(data) { mClassType = EUIClass_BOX; }

UIBox::~UIBox() { 
	mpCurHitbox = nullptr; 
	mpCropHitbox = nullptr;
}

Hitbox& UIBox::getHitbox() { return *mpCurHitbox; }

Hitbox& UIBox::getCropHitbox() { return *mpCropHitbox; };

bool UIBox::isActive() { return mShow; }


TextBox::TextBox(const TextBoxPreset preset, ETextBoxFunction textBoxFunction, UIPositionInfo positionInfo, const char* vFileName, TextBoxSizeInfo sizeInfo,
		TextBoxColorInfo colorInfo) : UIBox(preset.mData), mFunction(textBoxFunction), mMessage(preset.mMessage),
		mvFontFile(vFileName), mStandardFontSize(sizeInfo.mStandardFontSize), mHighlightedFontSize(sizeInfo.mHighlightedFontSize), 
		mOutlineWidth(sizeInfo.mOutlineWidth), mStandardTextBoxColor(colorInfo.mStandardTextBoxColor), 
		mHighlightedTextBoxColor(colorInfo.mHighlightedTextBoxColor), mDisabledTextBoxColor(colorInfo.mDisabledTextBoxColor), 
		mHighlightedDisabledTextBoxColor(colorInfo.mHighlightedDisabledTextBoxColor),
		mOutlineColor(colorInfo.mOutlineColor), mHighlightedOutlineColor(colorInfo.mHighlightedOutlineColor), 
		mDisabledOutlineColor(colorInfo.mDisabledOutlineColor), mOrgMaxWidth(positionInfo.mMaxWidth), mOrgMaxHeight(positionInfo.mMaxHeight)
{
	mBoxType = EUIBoxClass_TEXTBOX;
	mPositionAlignH	= positionInfo.mPositionAlignH;
	mPositionAlignV	= positionInfo.mPositionAlignV;
	
	
	// create hitbox
	int x = positionInfo.mPosition.getX();
	int y = positionInfo.mPosition.getY();
	mStandardHitbox			= Hitbox(x, positionInfo.mMaxWidth + x, y, positionInfo.mMaxHeight + y);
	mHighlightedHitbox		= Hitbox(x, positionInfo.mMaxWidth + x, y, positionInfo.mMaxHeight + y);
	mpCurHitbox				= &mStandardHitbox;
	mpCropHitbox			= &mStandardHitbox;
	mMaxWidth				= positionInfo.mMaxWidth;
	mMaxHeight				= positionInfo.mMaxHeight;
	mMargins				= positionInfo.mMargins;

	mStandardTextColor		 = { colorInfo.mStandardTextColor.r,		colorInfo.mStandardTextColor.g,		colorInfo.mStandardTextColor.b };
	mHighlightedTextColor	 = { colorInfo.mHighlightedTextColor.r,		colorInfo.mHighlightedTextColor.g,	colorInfo.mHighlightedTextColor.b };
	mDisabledTextColor		 = { colorInfo.mDisabledTextColor.r,		colorInfo.mDisabledTextColor.g,		colorInfo.mDisabledTextColor.b };
	
	mvTextLines.push_back(mMessage);
}

TextBox::~TextBox()
{
	mvFontFile = nullptr;

	deleteTextures();

	mvpCurTextures = nullptr;
	mpCurHitbox = nullptr;
	mpCropHitbox = nullptr;
	mvpCurLineHitboxes = nullptr;	
}

void TextBox::setUp(SDL_Renderer* pRenderer) 
{
	mMaxFontSizeGivenText = calcMaxFontSizeGivenText();
	if (DEBUG && mHighlightedFontSize > mMaxFontSizeGivenText && !mSetUp)
	{
		LoggingManager::get().Log(ELogType_WARN, ELogCategory_UI, "Font size too big: " + mMessage + "\n max size: " + std::to_string(mMaxFontSizeGivenText) + " requested size: " + std::to_string(mHighlightedFontSize));
	}
	if (mHighlightedFontSize > mMaxFontSizeGivenText)
	{
		mHighlightedFontSize = mMaxFontSizeGivenText;
		mStandardFontSize = std::min(mStandardFontSize, mMaxFontSizeGivenText);
	}

	updateTextLines(mMessage);
	setUpTexture(pRenderer);
	updateHitboxes();
	if (!mSetUp)
	{
		mOrgStandardFontSize = mStandardFontSize;
		mOrgHighlightedFontSize = mHighlightedFontSize;
		mSetUp = true;
	}
}

void TextBox::updateTextScaling(const float textScaling, SDL_Renderer* pRenderer)
{
	// attempt to increase text size by using font size chart
	// if fail, go to max possible text size that will fit
	std::map<int, SDL_Point>& fontChart = FontSizeChart::mFontChart[mvFontFile];
	SDL_assert(mOrgStandardFontSize >= FontSizeChart::mMinFontSize && mOrgStandardFontSize <= FontSizeChart::mMaxFontSize);
	int goalStandardFontSizeX = (int)(fontChart[mOrgStandardFontSize].x * textScaling);
	int goalStandardFontSizeY = (int)(fontChart[mOrgStandardFontSize].y * textScaling);
	SDL_assert(mOrgHighlightedFontSize >= FontSizeChart::mMinFontSize && mOrgHighlightedFontSize <= FontSizeChart::mMaxFontSize);
	int goalHighlightedFontSizeX = (int)(fontChart[mOrgHighlightedFontSize].x * textScaling);
	int goalHighlightedFontSizeY = (int)(fontChart[mOrgHighlightedFontSize].y * textScaling);

	for (std::map<int, SDL_Point>::iterator iter = fontChart.begin(); iter != fontChart.end() && iter->first < mMaxFontSizeGivenText; ++iter)
	{
		int curFontWidth = iter->second.x;
		int curFontHeight = iter->second.y;
		if (curFontWidth <= goalStandardFontSizeX && curFontHeight <= goalStandardFontSizeY)
		{
			mStandardFontSize = iter->first;
		}
		if (curFontWidth <= goalHighlightedFontSizeX && curFontHeight <= goalHighlightedFontSizeY)
		{
			mHighlightedFontSize = iter->first;
		}
		else
		{
			break;
		}
	}

	setUpTexture(pRenderer);
	updateHitboxes();
}

// update the message, update the hitboxes, and shrink size down to max if needed
void TextBox::updateMessage(SDL_Renderer* pRenderer, const std::string textMessage)
{
	mMessage = textMessage;
	setUp(pRenderer);
}

void TextBox::updateTextLines(const std::string text)
{
	int curFontSize = getIsHighlighted() ? mHighlightedFontSize : mStandardFontSize;
	SDL_assert(curFontSize >= FontSizeChart::mMinFontSize && curFontSize <= FontSizeChart::mMaxFontSize);
	int numCharsPerLine = mMaxWidth / FontSizeChart::mFontChart[mvFontFile][curFontSize].x;
	SDL_assert(numCharsPerLine > 0);
	mvTextLines = tokenizeByStringLength(text, numCharsPerLine);
}

void TextBox::setUpTexture(SDL_Renderer* pRenderer)
{
	deleteTextures();

	TTF_Font* pStandardFont = TTF_OpenFont(mvFontFile, mStandardFontSize);
	TTF_Font* pHighlightedFont = TTF_OpenFont(mvFontFile, mHighlightedFontSize);

	for (std::string curLine : mvTextLines)
	{
		curLine += " "; // spacing to fix alignment issues
		
		SDL_Surface* standardSurface = TTF_RenderUTF8_Blended(pStandardFont, curLine.c_str(), mStandardTextColor);
		mvpStandardTextures.push_back(SDL_CreateTextureFromSurface(pRenderer, standardSurface));
		SDL_DestroySurface(standardSurface);

		SDL_Surface* highlightedSurface = TTF_RenderUTF8_Blended(pHighlightedFont, curLine.c_str(), mHighlightedTextColor);
		mvpHighlightedTextures.push_back(SDL_CreateTextureFromSurface(pRenderer, highlightedSurface));
		SDL_DestroySurface(highlightedSurface);

		SDL_Surface* disabledSurface = TTF_RenderUTF8_Blended(pStandardFont, curLine.c_str(), mDisabledTextColor);
		mvpDisabledTextures.push_back(SDL_CreateTextureFromSurface(pRenderer, disabledSurface));
		SDL_DestroySurface(disabledSurface);
	}
	SDL_assert(mvTextLines.size() == mvpStandardTextures.size() && mvTextLines.size() == mvpDisabledTextures.size() && mvpHighlightedTextures.size() >= mvTextLines.size());
	mvpCurTextures = &getTexturesForState();

	TTF_CloseFont(pStandardFont);
	TTF_CloseFont(pHighlightedFont);
	pStandardFont = nullptr;
	pHighlightedFont = nullptr;
}


bool TextBox::getIsHighlighted() const { return mHighlighted; }

void TextBox::changeIsHighlighted(const bool highlighted)
{
	if (highlighted)
	{
		switch (mState)
		{
		case ETextBoxState_DISABLED:
			changeState(ETextBoxState_DISABLED_AND_HIGHLIGHTED);
			break;
		case ETextBoxState_NORMAL:
			changeState(ETextBoxState_HIGHLIGHTED);
			break;
		default:
			break;
		}
	}
	else
	{
		switch (mState)
		{
		case ETextBoxState_DISABLED_AND_HIGHLIGHTED:
			changeState(ETextBoxState_DISABLED);
			break;
		case ETextBoxState_HIGHLIGHTED:
			changeState(ETextBoxState_NORMAL);
			break;
		default:
			break;
		}
	}
}

void TextBox::changeIsDisabled(const bool disabled)
{
	if (disabled)
	{
		switch (mState)
		{
		case ETextBoxState_NORMAL:
			changeState(ETextBoxState_DISABLED);
			break;
		case ETextBoxState_HIGHLIGHTED:
			changeState(ETextBoxState_DISABLED_AND_HIGHLIGHTED);
			break;
		default:
			break;
		}
	}
	else
	{
		switch (mState)
		{
		case ETextBoxState_DISABLED:
			changeState(ETextBoxState_NORMAL);
			break;
		case ETextBoxState_DISABLED_AND_HIGHLIGHTED:
			changeState(ETextBoxState_HIGHLIGHTED);
			break;
		default:
			break;
		}
	}
}

SDL_Color TextBox::getTextBoxColor() const 
{
	switch (mState)
	{
	case ETextBoxState_HIGHLIGHTED:					return mHighlightedTextBoxColor;
	case ETextBoxState_NORMAL:						return mStandardTextBoxColor;
	case ETextBoxState_DISABLED:					return mDisabledTextBoxColor;
	case ETextBoxState_DISABLED_AND_HIGHLIGHTED:	return mHighlightedDisabledTextBoxColor;
	default:
		SDL_assert(false);
	}
	return mStandardTextBoxColor;
}

SDL_Color TextBox::getTextColor() const
{
	switch (mState)
	{
	case ETextBoxState_HIGHLIGHTED: return mHighlightedTextColor;
	case ETextBoxState_NORMAL:		return mStandardTextColor;
	case ETextBoxState_DISABLED:
	case ETextBoxState_DISABLED_AND_HIGHLIGHTED: 
		return mDisabledTextColor;
	default:
		SDL_assert(false);
	}
	return mStandardTextColor;
}

SDL_Color TextBox::getOutlineColor() const
{
	switch (mState)
	{
	case ETextBoxState_HIGHLIGHTED: return mHighlightedOutlineColor;
	case ETextBoxState_NORMAL:		return mOutlineColor;
	case ETextBoxState_DISABLED: 
	case ETextBoxState_DISABLED_AND_HIGHLIGHTED: 
		return mDisabledOutlineColor;
	default:
		SDL_assert(false);
	}
	return mOutlineColor;
}


void TextBox::updateHitboxes() 
{
	updateHitboxesInternal(false, mStandardHitbox, mvCurLineStandardHitboxes);
	updateHitboxesInternal(true, mHighlightedHitbox, mvCurLineHighlightedHitboxes);
	mvpCurLineHitboxes =  &getCurLineHitboxesForState();
	mpCurHitbox = &getCurHitboxForState();
	mpCropHitbox = mpCurHitbox; // TODO setup a proper crop box
}

void TextBox::updateHitboxesInternal(const bool isHighlighted, Hitbox& hitbox, std::vector<Hitbox>& hitboxes )
{
	int maxWidth	= 0;
	int totalHeight = 0;

	int x = 0;
	int y = 0;

	hitboxes.clear();
	std::vector <SDL_Point> lineSizes;
	for (int count = 0; count < (int)mvTextLines.size(); count++)
	{
		SDL_Point size = getTextRenderSize(count, isHighlighted);
		maxWidth = std::max(maxWidth, size.x);
		if (size.x > mMaxWidth)
		{
			if (!mSetUp)
			{
				LoggingManager::get().Log(ELogType_WARN, ELogCategory_UI, "too wide " + mMessage);
			}
			maxWidth = mMaxWidth;
			size.x = mMaxWidth;
		}
		lineSizes.push_back(size);
		totalHeight += size.y;
	}

	if (totalHeight > mMaxHeight)
	{
		if (!mSetUp)
		{
			LoggingManager::get().Log(ELogType_WARN, ELogCategory_UI, "too tall " + mMessage);
		}
		totalHeight = mMaxHeight;
	}

	switch (mPositionAlignH)
	{
	case EUIPositionAlign_LEFT:
		x = hitbox.getTopLeft().getX();
		break;
	case EUIPositionAlign_CENTER:
		x = hitbox.getCenter().getX() - (maxWidth / 2);
		break;
	case EUIPositionAlign_RIGHT:
		x = hitbox.getBottomRight().getX() - maxWidth;
		break;
	}
	switch (mPositionAlignV)
	{
	case EUIPositionAlign_TOP:
		y = hitbox.getTopLeft().getY();
		break;
	case EUIPositionAlign_CENTER:
		y = hitbox.getCenter().getY() - (totalHeight / 2);
		break;
	case EUIPositionAlign_BOTTOM:
		y = hitbox.getBottomRight().getX() - totalHeight;
		break;
	}

	int curY = y;
	for (const SDL_Point& size : lineSizes)
	{
		int curX = x;
		switch (mPositionAlignH)
		{
		case EUIPositionAlign_LEFT:
			curX = x;
			break;
		case EUIPositionAlign_CENTER:
			curX = x + (maxWidth - size.x) / 2;
			break;
		case EUIPositionAlign_RIGHT:
			curX = x - size.x;
			break;
		}
		Hitbox curHitbox = Hitbox(curX, curX + size.x, curY, curY + size.y);
		curY += size.y;
		hitboxes.push_back(curHitbox);
	}
	hitbox = Hitbox(x, x + maxWidth, y, y + totalHeight);
}

void TextBox::updatePosFromBlockSpace(const Hitbox& blockSpace)
{
	Vect2 shiftTopLeft = getUpdatedPosFromBlockSpace(blockSpace) - mpCurHitbox->getTopLeft();
	mStandardHitbox.updateTopLeft(shiftTopLeft);
	mHighlightedHitbox.updateTopLeft(shiftTopLeft);

	for (int count = 0; count < mvCurLineStandardHitboxes.size(); count++)
	{
		mvCurLineStandardHitboxes[count].updateTopLeft(shiftTopLeft);
		mvCurLineHighlightedHitboxes[count].updateTopLeft(shiftTopLeft);
	}
}



SDL_Point TextBox::getTextRenderSize(const int line) const { return getTextRenderSize(line, mHighlighted); }

SDL_Point TextBox::getTextRenderSize(const int line, const bool isHighlighted) const
{
	SDL_Point size = SDL_Point();
	if (isHighlighted)
	{
		SDL_QueryTexture(mvpHighlightedTextures[line], NULL, NULL, &size.x, &size.y);
	}
	else
	{
		SDL_QueryTexture(mvpStandardTextures[line], NULL, NULL, &size.x, &size.y);
	}

	return size;
}

void TextBox::changeState(ETextBoxState state)
{
	switch (state)
	{
	case ETextBoxState_HIGHLIGHTED:
		mHighlighted = true;
		mvpCurTextures = &mvpHighlightedTextures;
		mvpCurLineHitboxes = &mvCurLineHighlightedHitboxes;
		mpCurHitbox = &mHighlightedHitbox;
		break;
	case ETextBoxState_DISABLED:
		mHighlighted = false;
		mvpCurTextures = &mvpDisabledTextures;
		mvpCurLineHitboxes = &mvCurLineStandardHitboxes;
		mpCurHitbox = &mStandardHitbox;
		break;
	case ETextBoxState_DISABLED_AND_HIGHLIGHTED:
		mHighlighted = true;
		mvpCurTextures = &mvpDisabledTextures;
		mvpCurLineHitboxes = &mvCurLineStandardHitboxes;
		mpCurHitbox = &mStandardHitbox;
		break;
	default:
		mHighlighted = false;
		mvpCurTextures = &mvpStandardTextures;
		mvpCurLineHitboxes = &mvCurLineStandardHitboxes;
		mpCurHitbox = &mStandardHitbox;
		break;
	}
	mState = state;
	mpCropHitbox = mpCurHitbox;
}

int TextBox::calcMaxFontSizeGivenText() const
{
	int totalChars = (int)mMessage.length();
	int maxFontSizeGivenText = FontSizeChart::mMinFontSize;
	const std::map<int, SDL_Point>& fontChart = FontSizeChart::mFontChart[mvFontFile];
	for (std::map<int, SDL_Point>::const_iterator iter = fontChart.begin(); iter != fontChart.end(); ++iter)
	{
		int curFontWidth = iter->second.x;
		int curFontHeight = iter->second.y;

		int numCharsPerLine = mMaxWidth / curFontWidth;
		int numLinesNeeded = (int)ceil((float)totalChars / (float)numCharsPerLine);
		if ((numLinesNeeded * curFontHeight) <= mMaxHeight)
		{
			// good font size
			maxFontSizeGivenText = iter->first;
		}
		else
		{
			// too big, leave as is
			return maxFontSizeGivenText;
		}
	}
	return maxFontSizeGivenText;
}

Hitbox& TextBox::getCurHitboxForState() 
{
	switch (mState)
	{
	case ETextBoxState_HIGHLIGHTED: return mHighlightedHitbox;
	case ETextBoxState_DISABLED:
	case ETextBoxState_DISABLED_AND_HIGHLIGHTED:
	default: 
		return mStandardHitbox;
	}
}

std::vector<Hitbox>& TextBox::getCurLineHitboxesForState()
{
	switch (mState)
	{
	case ETextBoxState_HIGHLIGHTED: return mvCurLineHighlightedHitboxes;
	case ETextBoxState_DISABLED: 
	case ETextBoxState_DISABLED_AND_HIGHLIGHTED:
	default: 
		return mvCurLineStandardHitboxes;
	}
}

std::vector<SDL_Texture*>& TextBox::getTexturesForState()
{
	switch (mState)
	{
	case ETextBoxState_HIGHLIGHTED: return mvpHighlightedTextures;
	case ETextBoxState_DISABLED:	return mvpDisabledTextures;
	case ETextBoxState_DISABLED_AND_HIGHLIGHTED: return mvpDisabledTextures;
	default: return mvpStandardTextures;
	}
}

void TextBox::deleteTextures()
{
	for (SDL_Texture* pTexture : mvpStandardTextures)
	{
		SDL_DestroyTexture(pTexture);
	}
	mvpStandardTextures.clear();

	for (SDL_Texture* pTexture : mvpHighlightedTextures)
	{
		SDL_DestroyTexture(pTexture);
	}
	mvpHighlightedTextures.clear();

	for (SDL_Texture* pTexture : mvpDisabledTextures)
	{
		SDL_DestroyTexture(pTexture);
	}
	mvpDisabledTextures.clear();
}



ImageBox::ImageBox(const ImageBoxPreset preset, const UIPositionInfo positionInfo, const std::string fileName) : ImageBox(preset, positionInfo, std::vector<std::string>{fileName}) {}

ImageBox::ImageBox(const ImageBoxPreset preset, const UIPositionInfo positionInfo, const std::vector<std::string> vFileNames) : UIBox(preset.mData)
{
	mBoxType = EUIBoxClass_IMAGEBOX;
	setUpImageObjects(positionInfo, vFileNames);
	mPositionAlignH = positionInfo.mPositionAlignH;
	mPositionAlignV = positionInfo.mPositionAlignV;

	// create hitbox
	int x = positionInfo.mPosition.getX();
	int y = positionInfo.mPosition.getY();

	mpCurHitbox = new Hitbox(x, mpCurImageObject->mIdealImageWidth + x, y, mpCurImageObject->mIdealImageHeight + y);
	mpCropHitbox = mpCurHitbox; // TODO setup a proper crop box
	mMargins = positionInfo.mMargins;

	mRotation = positionInfo.mRotation;
}

ImageBox::~ImageBox() { mpCurImageObject = nullptr; }

void ImageBox::updatePosFromBlockSpace(const Hitbox& blockSpace) { mpCurHitbox->setTopLeft(getUpdatedPosFromBlockSpace(blockSpace)); }

void ImageBox::setUpTexture(SDL_Renderer* pRenderer)
{ 
	for (ImageObject& imageObject : mvImageObjects)
	{
		imageObject.setUpTexture(pRenderer);
	}
}

void ImageBox::updateCurImage(const int index)
{
	if (mpCurImageObject != &mvImageObjects[index])
	{
		mpCurImageObject = &mvImageObjects[index];
		mpCurHitbox->setWidth(mpCurImageObject->mIdealImageWidth);
		mpCurHitbox->setHeight(mpCurImageObject->mIdealImageHeight);
	}
}

void ImageBox::setUpImageObjects(const UIPositionInfo& positionInfo, const std::vector<std::string>& vFileNames)
{
	for (const std::string& fileName : vFileNames)
	{
		mvImageObjects.push_back(ImageObject(fileName, positionInfo.mMaxWidth, positionInfo.mMaxHeight, EImageRendering_GET_BEST_IMAGE_RATIO));
	}
	mpCurImageObject = &mvImageObjects[0];
}




ShapeBox::ShapeBox(const ShapeBoxPreset preset, const UIPositionInfo positionInfo, const SDL_Color color) : UIBox(preset.mData), mShapeType(preset.mType), mColor(color)
{
	mBoxType = EUIBoxClass_SHAPEBOX;
	mPositionAlignH = positionInfo.mPositionAlignH;
	mPositionAlignV = positionInfo.mPositionAlignV;

	// create hitbox
	int x = positionInfo.mPosition.getX();
	int y = positionInfo.mPosition.getY();

	mpCurHitbox = new Hitbox(x, positionInfo.mMaxWidth + x, y, positionInfo.mMaxHeight + y);
	mpCropHitbox = mpCurHitbox; // TODO setup a proper crop box
	mMargins = positionInfo.mMargins;
}

void ShapeBox::updatePosFromBlockSpace(const Hitbox& blockSpace) { mpCurHitbox->setTopLeft(getUpdatedPosFromBlockSpace(blockSpace)); }



HealthBox::HealthBox(const HealthBoxPreset preset, const UIPositionInfo positionInfo, const char* font, int textSize, const SDL_Color healthColor, 
		const SDL_Color backgroundColor, const SDL_Color textColor) : UIBox(preset.mData), 
		mBoundingBox(ShapeBox(ShapeBoxPreset(EShapeBoxClass_RECT), positionInfo, backgroundColor)), 
		mHealthLeftBox(ShapeBox(ShapeBoxPreset(EShapeBoxClass_RECT), positionInfo, healthColor)),
		mHealthText(TextBox(StandardTextBoxPreset("temp"), ETextBoxFunction_NO_FUNCTION, positionInfo, font, TextBoxSizeInfo(textSize), TextBoxColorInfo(textColor)))
{ 
	mPositionAlignH = positionInfo.mPositionAlignH;
	mPositionAlignV = positionInfo.mPositionAlignV;
	mBoxType = EUIBoxClass_HEALTHBOX;
	mpCurHitbox = mBoundingBox.mpCurHitbox;
	mpCropHitbox = mpCurHitbox; // TODO setup a proper crop box
	mMargins = positionInfo.mMargins;
	mMaxWidth = positionInfo.mMaxWidth;
	mMaxHeight = positionInfo.mMaxHeight;
}

void HealthBox::updatePosFromBlockSpace(const Hitbox& blockSpace)
{
	Vect2 shiftTopLeft = getUpdatedPosFromBlockSpace(blockSpace) - mBoundingBox.getHitbox().getTopLeft();

	mBoundingBox.getHitbox().updateTopLeft(shiftTopLeft);
	mHealthLeftBox.getHitbox().updateTopLeft(shiftTopLeft);
	mHealthText.updatePosFromBlockSpace(blockSpace);
}

void HealthBox::updateRatio(float curRatio) { mHealthLeftBox.mpCurHitbox->setWidth((int)std::max(mMaxWidth * curRatio, 1.0f)); }

void HealthBox::updateMessage(SDL_Renderer* pRenderer, const std::string updatedMessage, float curRatio)
{
	bool haveSetUp = mHealthText.mSetUp;
	mHealthText.updateMessage(pRenderer, updatedMessage);
	updateRatio(curRatio);
	if (!haveSetUp)
	{
		mHealthLeftBox.mpCurHitbox->setHeight(mHealthText.mpCurHitbox->getHeight());
		mBoundingBox.mpCurHitbox->setHeight(mHealthText.mpCurHitbox->getHeight());
	}
	mBoundingBox.mShow = mShow;
	mHealthLeftBox.mShow = mShow;
	mHealthText.mShow = mShow;
}