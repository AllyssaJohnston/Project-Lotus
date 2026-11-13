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

class AudioManager;

// TODO move tooltip into menu page
class MenuManager
{
public:
	std::vector <MenuPage*> mvpMenuPages = {};
	MenuPage* mpCurMenuPage = nullptr;
	
	
	MenuManager(ScreenObject& screen, FontSizeChart& fontSizeChart, AudioManager& audioManager);
	
	~MenuManager();

	void preTick();

	void setAllTextBoxTextures();

	void setUpBlocks();

	void setCurMenuPage(MenuPage* pNewMenuPage);

	void renderMenus();

	AudioManager& getAudio() const { return mAudioManager; }

private:
	AudioManager& mAudioManager;
	MenuPage* mpLastFrameMenuPage = nullptr;
	ScreenObject& mScreen;
	FontSizeChart& mFontSizeChart;
};