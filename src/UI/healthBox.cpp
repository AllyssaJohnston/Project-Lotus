#include "healthBox.h"

HealthBox::HealthBox(const HealthBoxPreset preset, const UIPositionInfo positionInfo, const std::string& fontFileName, int textSize, const SDL_Color healthColor,
	const SDL_Color backgroundColor, const SDL_Color textColor) : UIBox(preset.mData),
	mBoundingBox(ShapeBox(ShapeBoxPreset(EShapeBoxClass_RECT), positionInfo, backgroundColor)),
	mHealthLeftBox(ShapeBox(ShapeBoxPreset(EShapeBoxClass_RECT), positionInfo, healthColor)),
	mHealthText(TextBox(StandardTextBoxPreset("temp"), ETextBoxFunction_NO_FUNCTION, positionInfo, fontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(textColor)))
{
	mPositionAlignH = positionInfo.mPositionAlignH;
	mPositionAlignV = positionInfo.mPositionAlignV;
	mBoxType = EUIBoxClass_HEALTHBOX;
	mpCurHitbox = mBoundingBox.mpCurHitbox;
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