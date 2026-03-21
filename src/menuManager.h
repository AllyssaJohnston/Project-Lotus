#pragma once
#include <SDL3/SDL.h>
#include <SDL3/SDL_ttf.h>
#include <string>
#include <vector>

#include "helpers.h"

#include "uiBox.h"
#include "UIBlock.h"

#include "screen.h"

#include "menuPage.h"
#include "menuHelpers.h"


class MenuManager
{
public:
	std::vector <MenuPage*> mpMenuPages;
	MenuPage* mpCurMenuPage			= nullptr;
	UIBlock* mpTooltip				= nullptr;
	
	MenuManager(ScreenObject& screen, SettingsManager& settingsManager, FontSizeChart& fontSizeChart);
	
	~MenuManager();

	void preTick();

	void setSelectedMouseTextbox(const Vect2& gameUnitsMousePos);

	void setMouseTextbox(const Vect2& gameUnitsMousePos);

	void setToolTip(int count, const Vect2& toolTipLoc);

	bool getToolTipChange() const;

	void setAllTextBoxTextures();

	void setUpBlocks();

	void setCurMenuPage(MenuPage* pNewMenuPage);

	void renderMenus();

private:
	std::chrono::time_point<std::chrono::steady_clock> mTooltipEnter;
	MenuPage* mpLastFrameMenuPage = nullptr;
	UIBlock* mpCurHoverTooltip = nullptr;
	UIBlock* mpLastTooltip = nullptr;
	ScreenObject& mScreen;
	FontSizeChart& mFontSizeChart;
	SettingsManager& mSettingsManager;

	TextBox* returnMouseTextBox(const Vect2& gameUnitsMousePos);

	void printBoxes();

	void printBlock(const UIBlock& block);

	void printTextBox(const TextBox& textBox);

	void printImageBox(const ImageBox& iamgeBox);

	void printShapeBox(const ShapeBox& shapeBox);

	void printHealthBox(const HealthBox& healthBox);
};

