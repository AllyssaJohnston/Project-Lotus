#include "menuPage.h"

MenuPage::MenuPage(AudioManager& audioManager) : mAudioManager(audioManager)
{
	mAudioManager.preload(mMenuMovePath);
	mAudioManager.preload(mMenuSelectPath);
}

void MenuPage::playMenuSound(const char* path, int priority, float volume) { mAudioManager.play(path, priority, false, volume); }

MenuPage::~MenuPage()
{
	mpCurSelectedTextBox = nullptr;
	mpLastFrameCurTextBox = nullptr;
	mpCurTextBox = nullptr;
	mpLastFrameCurScrollBlock = nullptr;
	mpCurScrollBlock = nullptr;
	for (UIElement* pBox : mvpElems)
	{
		if (pBox->mClassType == EUIClass_BLOCK)
		{
			delete pBox;
		}
		// else will be deleted in textbox, imagebox, shapebox, healthbox lists below
	}

	mpTooltip = nullptr;
	mpCurHoverTooltip = nullptr;
	mpLastTooltip = nullptr;
	for (UIBlock* pBlock : mvpHoverBlocks)
	{
		delete pBlock;
	}
	mvpHoverBlocks.clear();
	mvpElems.clear();
	mvpScrollBlocks.clear(); // part of mvpElems or mvpHoverBlocks

	for (TextBox* pBox : mvpAllSelectableTextBoxes)
	{
		delete pBox;
	}
	mvpAllSelectableTextBoxes.clear();

	for (TextBox* pBox : mvpAllDisplayOnlyTextBoxes)
	{
		delete pBox;
	}
	mvpAllDisplayOnlyTextBoxes.clear();

	for (ImageBox* pBox : mvpImageBoxes)
	{
		delete pBox;
	}
	mvpImageBoxes.clear();

	for (ShapeBox* pBox : mvpShapeBoxes)
	{
		delete pBox;
	}
	mvpShapeBoxes.clear();

	for (HealthBox* pBox : mvpHealthBoxes)
	{
		delete pBox;
	}
	mvpHealthBoxes.clear();
}

void MenuPage::preTick() 
{ 
	mpLastFrameCurTextBox = mpCurTextBox; 
	mpLastFrameCurScrollBlock = mpCurScrollBlock;
}


void MenuPage::addBox(TextBox* pBox, bool selectable, UIBlock* pBlock)
{
	pBlock->mvpSubElems.push_back(pBox);
	if (selectable)
	{
		mvpAllSelectableTextBoxes.push_back(pBox);
	}
	else
	{
		mvpAllDisplayOnlyTextBoxes.push_back(pBox);
	}
}

void MenuPage::addBox(TextBox* pBox, bool selectable)
{
	mvpElems.push_back(pBox);
	if (selectable)
	{
		mvpAllSelectableTextBoxes.push_back(pBox);
	}
	else
	{
		mvpAllDisplayOnlyTextBoxes.push_back(pBox);
	}
}

void MenuPage::addBox(ImageBox* pBox, UIBlock* pBlock)
{
	pBlock->mvpSubElems.push_back(pBox);
	mvpImageBoxes.push_back(pBox);
}

void MenuPage::addBox(ImageBox* pBox)
{
	mvpElems.push_back(pBox);
	mvpImageBoxes.push_back(pBox);
}

void MenuPage::addBox(ShapeBox* pBox, UIBlock* pBlock)
{
	pBlock->mvpSubElems.push_back(pBox);
	mvpShapeBoxes.push_back(pBox);
}

void MenuPage::addBox(ShapeBox* pBox)
{
	mvpElems.push_back(pBox);
	mvpShapeBoxes.push_back(pBox);
}

void MenuPage::addBox(HealthBox* pBox, UIBlock* pBlock)
{
	pBlock->mvpSubElems.push_back(pBox);
	mvpHealthBoxes.push_back(pBox);
}

void MenuPage::addBox(HealthBox* pBox)
{
	mvpElems.push_back(pBox);
	mvpHealthBoxes.push_back(pBox);
}

void MenuPage::addBlock(UIBlock* pBlock)
{
	mvpElems.push_back(pBlock);
	if (pBlock->mScrollable)
	{
		mvpScrollBlocks.push_back((UIScrollBlock*)pBlock);
	}
}

void MenuPage::setSoundtrack(const std::string soundtrackName) { mSoundtrackAudioDetails.mPath = soundtrackName; }

AudioDetails MenuPage::getSoundtrack() const { return mSoundtrackAudioDetails; }

void MenuPage::goToPreviousBox()
{
	// go backwards in the selectable text box list 
	// until you find one that is visible
	// if you go out of bounds, keep the current textbox as is
	int index = getCurTextBoxIndex() - 1;
	while (index >= 0 and index < mvpAllSelectableTextBoxes.size())
	{
		if (mvpAllSelectableTextBoxes[index]->mShow)
		{
			TextBox* pNext = mvpAllSelectableTextBoxes[index];
			if (pNext != mpCurTextBox)
			{
				playMenuSound(mMenuMovePath.c_str(), mMenuMovePriority, mMenuMoveVolume);
			}
			setCurTextBox(pNext);
			return;
		}
		index--;
	}
}

void MenuPage::goToNextBox()
{
	// go forwards in the selectable text box list 
	// until you find one that is visible
	// if you go out of bounds, keep the current textbox as is
	int index = getCurTextBoxIndex() + 1;
	while (index >= 0 and index < mvpAllSelectableTextBoxes.size())
	{
		if (mvpAllSelectableTextBoxes[index]->mShow)
		{
			TextBox* pNext = mvpAllSelectableTextBoxes[index];
			if (pNext != mpCurTextBox)
			{
				playMenuSound(mMenuMovePath.c_str(), mMenuMovePriority, mMenuMoveVolume);
			}
			setCurTextBox(pNext);
			return;
		}
		index++;
	}
}

void MenuPage::scroll(const float mouseScroll, std::chrono::nanoseconds duration)
{
	if (mpCurScrollBlock == nullptr)
	{
		return;
	}
	mpCurScrollBlock->scroll(mouseScroll, duration);
}

void MenuPage::setCurTextBox(TextBox* pTextBox)
{
	if (mpCurTextBox != nullptr)
	{
		mpCurTextBox->changeIsHighlighted(false);
	}
	mpCurTextBox = pTextBox;
	if (mpCurTextBox != nullptr)
	{
		mpCurTextBox->changeIsHighlighted(true);
	}
}

void MenuPage::setCurSelectedTextBox(TextBox* pTextBox)
{
	mpCurSelectedTextBox = pTextBox;
	if (pTextBox != nullptr)
	{
		playMenuSound(mMenuSelectPath.c_str(), mMenuSelectPriority, mMenuSelectVolume);
	}
}

void MenuPage::setMouseTextbox(const Hitbox& mouseHitbox)
{
	TextBox* pTextBox = returnMouseTextBox(mouseHitbox);
	if (pTextBox != nullptr)
	{
		if (pTextBox != mpCurTextBox)
		{
			playMenuSound(mMenuMovePath.c_str(), mMenuMovePriority, mMenuMoveVolume);
		}
		setCurTextBox(pTextBox);
		setCurSelectedTextBox(nullptr);
	}
	pTextBox = nullptr;
}

void MenuPage::setSelectedMouseTextbox(const Hitbox& mouseHitbox)
{
	TextBox* pTextBox = returnMouseTextBox(mouseHitbox);
	if (pTextBox != nullptr && pTextBox == getCurTextBox())
	{
		setCurSelectedTextBox(pTextBox);
	}
	pTextBox = nullptr;
}

void MenuPage::setMouseScrollBlock(const Hitbox& mouseHitbox)
{
	if (mpCurScrollBlock != nullptr && mpCurScrollBlock->getCropbox().overlap(mouseHitbox))
	{
		return; // done
	}
	mpCurScrollBlock = returnMouseScrollBlock(mouseHitbox);
}

void MenuPage::setDefaultSelectedBox()
{
	for (TextBox* pCurTextBox : mvpAllSelectableTextBoxes)
	{
		if (pCurTextBox->mShow)
		{
			setCurTextBox(pCurTextBox);
			return;
		}
	}
}


void MenuPage::setToolTip(const int count, const Vect2& toolTipLoc)
{
	mpLastTooltip = mpTooltip;
	if (count == -1 || count >= mvpHoverBlocks.size())
	{
		// out of range of tooltips
		mTooltipEnter = std::chrono::high_resolution_clock::now(); // reset hover timer
		mpCurHoverTooltip = nullptr; // not hovering over a tooltip
		mpTooltip = nullptr; // not showing a tooltip
		return;
	}

	if (mpCurHoverTooltip == nullptr or mpCurHoverTooltip != mvpHoverBlocks[count])
	{
		// just started hovering over a new tooltip
		mpCurHoverTooltip = mvpHoverBlocks[count];
		mTooltipEnter = std::chrono::high_resolution_clock::now(); // reset hover timer
		mpTooltip = nullptr; // don't show a tooltip
		return;
	}

	TimeInfo timeInfo = TimeInfo(mTooltipEnter);
	if (timerDone(timeInfo.mDuration, .5f)) // More than 1/2 second has passed
	{
		// hovered enough, show the tooltip
		mpTooltip = mpCurHoverTooltip;
		mpTooltip->updateAnchor(toolTipLoc);
		mpCurScrollBlock = (UIScrollBlock*)(mpTooltip->mvpSubElems[1]);
	}
}

UIBlock* MenuPage::getToolTip() { return mpTooltip; }

bool MenuPage::getToolTipChange() const { return mpTooltip != mpLastTooltip; }


TextBox* MenuPage::getCurTextBox() const { return mpCurTextBox; }

TextBox* MenuPage::getCurSelectedTextBox() const { return mpCurSelectedTextBox; }

bool MenuPage::curTextBoxChange() { return mpLastFrameCurTextBox != mpCurTextBox; }


bool MenuPage::curScrollBlockChange()  { return mpLastFrameCurScrollBlock != mpCurScrollBlock || (mpCurScrollBlock != nullptr && mpCurScrollBlock->mScrolledThisFrame);  }


std::vector <TextBox*> MenuPage::getAllTextBoxes() const
{
	std::vector <TextBox*> allTextBoxes;
	for (TextBox* pTextBox : mvpAllSelectableTextBoxes)
	{
		allTextBoxes.push_back(pTextBox);
	}
	for (TextBox* pTextBox : mvpAllDisplayOnlyTextBoxes)
	{
		allTextBoxes.push_back(pTextBox);
	}
	return allTextBoxes;
}

std::vector <TextBox*> MenuPage::getCurTextBoxes() const
{
	std::vector <TextBox*> allCurTextBoxes;
	for (TextBox* pCurTextBox : mvpAllSelectableTextBoxes)
	{
		if (pCurTextBox->mShow)
		{
			allCurTextBoxes.push_back(pCurTextBox);
		}
	}

	for (TextBox* pCurTextBox : mvpAllDisplayOnlyTextBoxes)
	{
		if (pCurTextBox->mShow)
		{
			allCurTextBoxes.push_back(pCurTextBox);
		}
	}

	return allCurTextBoxes;
}

std::vector <UIElement*> MenuPage::getAllElems() const
{
	std::vector <UIElement*> list;
	for (UIElement* pElem : mvpElems)
	{
		if (pElem->mClassType == EUIClass_BLOCK)
		{
			((UIBlock*)pElem)->getAllElems(list);
		}
		else
		{
			list.push_back(pElem);
		}
	}
	return list;
}


void MenuPage::updateTextScaling(SDL_Renderer* pRenderer)
{
	for (TextBox* pTextBox : getAllTextBoxes())
	{
		pTextBox->updateTextScaling(SettingsManager::textScale, pRenderer);
	}
}


void MenuPage::adjustBlocks()
{
	for (UIElement* pElem : mvpElems)
	{
		if (pElem->mClassType == EUIClass_BLOCK)
		{
			((UIBlock*)pElem)->updateBlocks();
		}
	}
}

void MenuPage::deleteBlock(UIBlock* pBlock)
{
	std::vector<UIBox*> allBoxes = pBlock->getAllBoxes();
	if (pBlock->mScrollable)
	{
		for (int i = (int)mvpScrollBlocks.size() - 1; i > -1; i--)
		{
			UIScrollBlock* pBlock = mvpScrollBlocks[i];
			mvpScrollBlocks.erase(std::remove(mvpScrollBlocks.begin(), mvpScrollBlocks.end(), pBlock), mvpScrollBlocks.end());
		}
	}
	delete pBlock;
	for (int i = (int)allBoxes.size() - 1; i > -1; i--)
	{
		UIBox* pBox = allBoxes[i];
		switch (pBox->mBoxType)
		{
		case EUIBoxClass_TEXTBOX:
			mvpAllDisplayOnlyTextBoxes.erase(std::remove(mvpAllDisplayOnlyTextBoxes.begin(), mvpAllDisplayOnlyTextBoxes.end(), pBox), mvpAllDisplayOnlyTextBoxes.end());
			mvpAllSelectableTextBoxes.erase(std::remove(mvpAllSelectableTextBoxes.begin(), mvpAllSelectableTextBoxes.end(), pBox), mvpAllSelectableTextBoxes.end());
			break;
		case EUIBoxClass_IMAGEBOX:
			mvpImageBoxes.erase(std::remove(mvpImageBoxes.begin(), mvpImageBoxes.end(), pBox), mvpImageBoxes.end());
			break;
		case EUIBoxClass_SHAPEBOX:
			mvpShapeBoxes.erase(std::remove(mvpShapeBoxes.begin(), mvpShapeBoxes.end(), pBox), mvpShapeBoxes.end());
			break;
		case EUIBoxClass_HEALTHBOX:
			mvpHealthBoxes.erase(std::remove(mvpHealthBoxes.begin(), mvpHealthBoxes.end(), pBox), mvpHealthBoxes.end());
			break;
		}

		delete pBox;
	}

	mpCurHoverTooltip = nullptr;
	mpLastTooltip = nullptr;
	mpTooltip = nullptr;
	mpLastFrameCurScrollBlock = nullptr;
	mpCurScrollBlock = nullptr;
	mpCurTextBox = nullptr;
	mpCurSelectedTextBox = nullptr;
	mpLastFrameCurTextBox = nullptr;
}


void MenuPage::printPage(const ScreenObject& screen)
{
	if (mpTooltip != nullptr)
	{
		printSubElems(std::vector<UIElement*>{mpTooltip}, mpTooltip->mCropBox, screen);
	}
	// unparented items
	printSubElems(mvpElems, screen.mGameLevelHitbox, screen);
}

void MenuPage::printSubElems(const std::vector<UIElement*>& vpElems, const Hitbox& parentCropBox, const ScreenObject& screen)
{
	for (UIElement* pElem : vpElems)
	{
		Hitbox croppedBox;
		if (!pElem->isActive())
		{
			continue;
		}
		switch (pElem->mClassType)
		{
		case EUIClass_BLOCK:
			croppedBox = restrictToParentBox(pElem->getCropbox(), parentCropBox);
			printBlockBackground(*(UIBlock*)pElem, croppedBox, screen);
			printSubElems(((UIBlock*)pElem)->mvpSubElems, croppedBox, screen);
			break;
		case EUIClass_BOX:
			switch (((UIBox*)pElem)->mBoxType)
			{
			case EUIBoxClass_TEXTBOX:
				printTextBox(*(TextBox*)pElem, parentCropBox, screen);
				break;

			case EUIBoxClass_IMAGEBOX:
				printImageBox(*(ImageBox*)pElem, parentCropBox, screen);
				break;

			case EUIBoxClass_SHAPEBOX:
				printShapeBox(*(ShapeBox*)pElem, parentCropBox, screen);
				break;

			case EUIBoxClass_HEALTHBOX:
				printHealthBox(*(HealthBox*)pElem, parentCropBox, screen);
				break;
			}
			break;
		}
	}
}



int MenuPage::getCurTextBoxIndex() const
{
	for (int count = 0; count < mvpAllSelectableTextBoxes.size(); count++)
	{
		if (mvpAllSelectableTextBoxes[count] == mpCurTextBox)
		{
			return count;
		}
	}
	return -1;
}

TextBox* MenuPage::returnMouseTextBox(const Hitbox& mouseHitbox)
{
	for (TextBox* pTextBox : mvpAllSelectableTextBoxes)
	{
		if (pTextBox->mShow && pTextBox->getCropbox().overlap(mouseHitbox))
		{
			return pTextBox;
		}
	}
	return nullptr;
}

UIScrollBlock* MenuPage::returnMouseScrollBlock(const Hitbox& mouseHitbox)
{
	for (UIScrollBlock* pBlock : mvpScrollBlocks)
	{
		if (pBlock->isActive() && pBlock->getCropbox().overlap(mouseHitbox))
		{
			return pBlock;
		}
	}
	return mpCurScrollBlock;
}