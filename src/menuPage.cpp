#include "menuPage.h"

MenuPage::~MenuPage()
{
	mpCurSelectedTextBox = nullptr;
	mpLastFrameCurTextBox = nullptr;
	mpCurTextBox = nullptr;

	for (UIElement* pBox : mpElems)
	{
		if (pBox->mClassType == EUIClass_BLOCK)
		{
			delete pBox;
		}
	}
	mpElems.clear();

	for (TextBox* pBox : mpAllSelectableTextBoxes)
	{
		delete pBox;
	}
	mpAllSelectableTextBoxes.clear();

	for (TextBox* pBox : mpAllDisplayOnlyTextBoxes)
	{
		delete pBox;
	}
	mpAllDisplayOnlyTextBoxes.clear();

	for (ImageBox* pBox : mpImageBoxes)
	{
		delete pBox;
	}
	mpImageBoxes.clear();

	for (ShapeBox* pBox : mpShapeBoxes)
	{
		delete pBox;
	}
	mpShapeBoxes.clear();

	for (HealthBox* pBox : mpHealthBoxes)
	{
		delete pBox;
	}
	mpHealthBoxes.clear();

}

void MenuPage::preTick()
{
	mpLastFrameCurTextBox = mpCurTextBox;
}


void MenuPage::addBox(TextBox* pBox, bool selectable, UIBlock* pBlock)
{
	pBlock->mpSubElems.push_back(pBox);
	if (selectable)
	{
		mpAllSelectableTextBoxes.push_back(pBox);
	}
	else
	{
		mpAllDisplayOnlyTextBoxes.push_back(pBox);
	}
}

void MenuPage::addBox(TextBox* pBox, bool selectable)
{
	mpElems.push_back(pBox);
	if (selectable)
	{
		mpAllSelectableTextBoxes.push_back(pBox);
	}
	else
	{
		mpAllDisplayOnlyTextBoxes.push_back(pBox);
	}
}

void MenuPage::addBox(ImageBox* pBox, UIBlock* pBlock)
{
	pBlock->mpSubElems.push_back(pBox);
	mpImageBoxes.push_back(pBox);
}

void MenuPage::addBox(ImageBox* pBox)
{
	mpElems.push_back(pBox);
	mpImageBoxes.push_back(pBox);
}

void MenuPage::addBox(ShapeBox* pBox, UIBlock* pBlock)
{
	pBlock->mpSubElems.push_back(pBox);
	mpShapeBoxes.push_back(pBox);
}

void MenuPage::addBox(ShapeBox* pBox)
{
	mpElems.push_back(pBox);
	mpShapeBoxes.push_back(pBox);
}

void MenuPage::addBox(HealthBox* pBox, UIBlock* pBlock)
{
	pBlock->mpSubElems.push_back(pBox);
	mpHealthBoxes.push_back(pBox);
}

void MenuPage::addBox(HealthBox* pBox)
{
	mpElems.push_back(pBox);
	mpHealthBoxes.push_back(pBox);
}


void MenuPage::goToPreviousBox()
{
	// go backwards in the selectable text box list 
	// until you find one that is visible
	// if you go out of bounds, keep the current textbox as is
	int index = getCurTextBoxIndex() - 1;
	while (index >= 0 and index < mpAllSelectableTextBoxes.size())
	{
		if (mpAllSelectableTextBoxes[index]->mShow)
		{
			setCurTextBox(mpAllSelectableTextBoxes[index]);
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
	while (index >= 0 and index < mpAllSelectableTextBoxes.size())
	{
		if (mpAllSelectableTextBoxes[index]->mShow)
		{
			setCurTextBox(mpAllSelectableTextBoxes[index]);
			return;
		}
		index++;
	}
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

void MenuPage::setCurSelectedTextBox(TextBox* pTextBox) { mpCurSelectedTextBox = pTextBox; }


bool MenuPage::curTextBoxChange() { return mpLastFrameCurTextBox != mpCurTextBox; }


TextBox* MenuPage::getCurTextBox() const { return mpCurTextBox; }

TextBox* MenuPage::getCurSelectedTextBox() const { return mpCurSelectedTextBox; }

int MenuPage::getCurTextBoxIndex() const
{
	for (int count = 0; count < mpAllSelectableTextBoxes.size(); count++)
	{
		if (mpAllSelectableTextBoxes[count] == mpCurTextBox)
		{
			return count;
		}
	}
	return -1;
}

std::vector<SDL_Texture*> MenuPage::getCurTextBoxTextures() const { return mpCurTextBox->getTextBoxTexture(); }

std::vector <TextBox*> MenuPage::getAllTextBoxes() const
{
	std::vector <TextBox*> allTextBoxes;
	for (TextBox* pTextBox : mpAllSelectableTextBoxes)
	{
		allTextBoxes.push_back(pTextBox);
	}
	for (TextBox* pTextBox : mpAllDisplayOnlyTextBoxes)
	{
		allTextBoxes.push_back(pTextBox);
	}
	return allTextBoxes;
}

std::vector <TextBox*> MenuPage::getCurTextBoxes() const
{
	std::vector <TextBox*> allCurTextBoxes;
	for (TextBox* pCurTextBox : mpAllSelectableTextBoxes)
	{
		if (pCurTextBox->mShow)
		{
			allCurTextBoxes.push_back(pCurTextBox);
		}
	}

	for (TextBox* pCurTextBox : mpAllDisplayOnlyTextBoxes)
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
	for (UIElement* pElem : mpElems)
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



void MenuPage::setDefaultSelectedBox()
{
	for (TextBox* pCurTextBox : mpAllSelectableTextBoxes)
	{
		if (pCurTextBox->mShow)
		{
			setCurTextBox(pCurTextBox);
			return;
		}
	}
}


void MenuPage::updateTextScaling(FontSizeChart& fontSizeChart, const float textScaling, SDL_Renderer* pRenderer)
{
	for (TextBox* pTextBox : getAllTextBoxes())
	{
		pTextBox->updateTextScaling(textScaling, fontSizeChart, pRenderer);
	}
}

void MenuPage::adjustBlocks()
{
	for (UIElement* pElem : mpElems)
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
	delete pBlock;
	for (int i = (int)allBoxes.size() - 1; i > -1; i--)
	{
		UIBox* pBox = allBoxes[i];
		switch (pBox->mBoxType)
		{
		case EUIBoxClass_TEXTBOX:
			mpAllDisplayOnlyTextBoxes.erase(std::remove(mpAllDisplayOnlyTextBoxes.begin(), mpAllDisplayOnlyTextBoxes.end(), pBox), mpAllDisplayOnlyTextBoxes.end());
			mpAllSelectableTextBoxes.erase(std::remove(mpAllSelectableTextBoxes.begin(), mpAllSelectableTextBoxes.end(), pBox), mpAllSelectableTextBoxes.end());
			break;
		case EUIBoxClass_IMAGEBOX:
			mpImageBoxes.erase(std::remove(mpImageBoxes.begin(), mpImageBoxes.end(), pBox), mpImageBoxes.end());
			break;
		case EUIBoxClass_SHAPEBOX:
			mpShapeBoxes.erase(std::remove(mpShapeBoxes.begin(), mpShapeBoxes.end(), pBox), mpShapeBoxes.end());
			break;
		case EUIBoxClass_HEALTHBOX:
			mpHealthBoxes.erase(std::remove(mpHealthBoxes.begin(), mpHealthBoxes.end(), pBox), mpHealthBoxes.end());
			break;
		}

		delete pBox;
	}
}