#include "shapeBox.h"

ShapeBox::ShapeBox(const ShapeBoxPreset preset, const UIPositionInfo positionInfo, const SDL_Color color) : UIBox(preset.mData), mShapeType(preset.mType), mColor(color)
{
	mBoxType = EUIBoxClass_SHAPEBOX;
	mPositionAlignH = positionInfo.mPositionAlignH;
	mPositionAlignV = positionInfo.mPositionAlignV;

	// create hitbox
	int x = positionInfo.mPosition.getX();
	int y = positionInfo.mPosition.getY();

	mpCurHitbox = new Hitbox(x, positionInfo.mMaxWidth + x, y, positionInfo.mMaxHeight + y);
	mMargins = positionInfo.mMargins;
}

void ShapeBox::updatePosFromBlockSpace(const Hitbox& blockSpace) { mpCurHitbox->setTopLeft(getUpdatedPosFromBlockSpace(blockSpace)); }