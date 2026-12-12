#include "menuManager.h"


MenuManager::MenuManager(ScreenObject& screen, FontSizeChart& fontSizeChart, AudioManager& audioManager ) : mScreen(screen), mFontSizeChart(fontSizeChart), mAudioManager(audioManager) { ; }

MenuManager::~MenuManager()
{
	for (MenuPage* page : mvpMenuPages)
	{
		delete page;
	}
	mpCurMenuPage		= nullptr;
	mpLastFrameMenuPage = nullptr;
}

void MenuManager::preTick()
{
	mpLastFrameMenuPage = mpCurMenuPage;
	mpCurMenuPage->preTick();
}

void MenuManager::setAllTextBoxTextures()
{
	for (MenuPage* pPage : mvpMenuPages)
	{
		for (TextBox* pTextBox : pPage->getAllTextBoxes())
		{
			pTextBox->setUpTexture(mScreen.mpRenderer);
		}
	}
}

void MenuManager::setUpBlocks()
{
	for (MenuPage* pPage : mvpMenuPages)
	{
		for (UIElement* pElem : pPage->mvpElems)
		{
			if (pElem->mClassType == EUIClass_BLOCK)
			{
				((UIBlock*)pElem)->setMaxSize();
			}
		}
	}
}

void MenuManager::setCurMenuPage(MenuPage* pNewMenuPage)
{
	mpCurMenuPage->setCurSelectedTextBox(nullptr);
	mpCurMenuPage->setCurTextBox(nullptr);
	mpCurMenuPage = pNewMenuPage;
}

void MenuManager::renderMenus() { mpCurMenuPage->printPage(mScreen); }