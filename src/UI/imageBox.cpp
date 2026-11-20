#include "imageBox.h"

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