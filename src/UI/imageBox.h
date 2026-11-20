#pragma once
#include "uiBox.h"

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