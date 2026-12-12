#pragma once
#include <SDL3/SDL.h>
#include <SDL3/SDL_ttf.h>
#include <chrono>
#include <string>
#include <vector>
#include "uiBox.h"
#include "textBox.h"
#include "imageBox.h"
#include "shapeBox.h"
#include "healthBox.h"
#include "UIBlock.h"
#include "helpers.h"
#include "menuHelpers.h"
#include "audioManager.h"

class MenuPage
{
private:
	std::chrono::time_point<std::chrono::steady_clock> mTooltipEnter = std::chrono::high_resolution_clock::now();
	TextBox* mpCurSelectedTextBox = nullptr;
	TextBox* mpLastFrameCurTextBox = nullptr;
	TextBox* mpCurTextBox = nullptr;
	UIScrollBlock* mpLastFrameCurScrollBlock = nullptr;
	UIScrollBlock* mpCurScrollBlock = nullptr;
	UIBlock* mpTooltip = nullptr;			// actual tooltip shown
	UIBlock* mpCurHoverTooltip = nullptr;	// tooltip hovering over
	UIBlock* mpLastTooltip = nullptr;
	AudioManager& mAudioManager;
	
	AudioDetails mSoundtrackAudioDetails{ AudioDetails("", 0, true, 0.2f) };
	const std::string mMenuMovePath = "menuHover.wav";
	const std::string mMenuSelectPath = "menuSelect.wav";
	const int mMenuMovePriority = 2;
	const float mMenuMoveVolume = 0.8f;
	const int mMenuSelectPriority = 4;
	const float mMenuSelectVolume = 1.0f;

public:
	std::vector <TextBox*>			mvpAllSelectableTextBoxes = {};
	std::vector <TextBox*>			mvpAllDisplayOnlyTextBoxes = {};
	std::vector <ImageBox*>			mvpImageBoxes = {};
	std::vector <ShapeBox*>			mvpShapeBoxes = {};
	std::vector <HealthBox*>		mvpHealthBoxes = {};
	std::vector <UIElement*>		mvpElems = {};
	std::vector <UIScrollBlock*>	mvpScrollBlocks = {};
	std::vector <UIBlock*>			mvpHoverBlocks = {};
	bool							mSetUp = false;

	MenuPage(AudioManager& audioManager);
	~MenuPage();

	void preTick();

	void addBox(TextBox* pTextBox, const bool selectable, UIBlock* pBlock);
	void addBox(TextBox* pTextBox, const bool selectable);
	void addBox(ImageBox* pTextBox, UIBlock* pBlock);
	void addBox(ImageBox* pTextBox);
	void addBox(ShapeBox* pTextBox, UIBlock* pBlock);
	void addBox(ShapeBox* pTextBox);
	void addBox(HealthBox* pTextBox, UIBlock* pBlock);
	void addBox(HealthBox* pTextBox);

	void addBlock(UIBlock* pBlock);

	void goToPreviousBox();
	void goToNextBox();

	void setSoundtrack(const std::string soundtrackName);

	AudioDetails getSoundtrack() const;

	void scroll(const float mouseScroll, std::chrono::nanoseconds duration);

	void setCurTextBox(TextBox* pTextBox);
	void setCurSelectedTextBox(TextBox* pTextBox);
	void setMouseTextbox(const Hitbox& mouseHitbox);
	void setSelectedMouseTextbox(const Hitbox& mouseHitbox);
	void setMouseScrollBlock(const Hitbox& mouseHitbox);
	void setDefaultSelectedBox();

	bool curScrollBlockChange();
	
	TextBox* getCurTextBox() const;
	TextBox* getCurSelectedTextBox() const;
	bool curTextBoxChange();

	void setToolTip(const int count, const Vect2& toolTipLoc);
	UIBlock* getToolTip();
	bool getToolTipChange() const;

	std::vector <TextBox*> getAllTextBoxes() const;
	std::vector <TextBox*> getCurTextBoxes() const;
	std::vector <UIElement*> getAllElems() const;

	void updateTextScaling(SDL_Renderer* pRenderer);

	void adjustBlocks();
	void deleteBlock(UIBlock* pBlock);

	void printPage(const ScreenObject& screen);
	void printSubElems(const std::vector<UIElement*>& vpElems, const Hitbox& parentCropBox, const ScreenObject& screen);

private:
	void playMenuSound(const char* path, int priority, float volume);

	int getCurTextBoxIndex() const;

	TextBox* returnMouseTextBox(const Hitbox& mouseHitbox);

	UIScrollBlock* returnMouseScrollBlock(const Hitbox& mouseHitbox);
};