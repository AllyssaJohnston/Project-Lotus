#pragma once
#include "uiBox.h"
#include "uiElement.h"

class UIBlock : public UIElement
{
public:
	std::string				mName;
	std::vector<UIElement*>	mpSubElems; // more blocks or ui boxes
	Hitbox					mHitbox;	// for entire block
	
	SDL_Color				mBackgroundColor;
	
private:
	bool mLimitByRows;
	int  mLimit			= -1;
	int  mNumRows		= -1;
	int  mNumCols		= -1;

	std::vector<int> mRowHeights;
	std::vector<int> mColWidths;

	int  mSpacing = 0;

	bool   mFillWidth = false;
	bool   mFillHeight = false;

	Vect2  mAnchorPoint;

	EDirection mGrowthDirectionHorizontal = EDirection_INVALID;
	EDirection mGrowthDirectionVertical = EDirection_INVALID;

public:
	// HEAD BLOCK
	UIBlock(Hitbox hitbox, EUIPositionAlign positionAlignH, EUIPositionAlign positionAlignV, EDirection growthDirectionH, EDirection growthDirectionV,
		bool limitByRows, int limit, bool fillWidth, bool fillHeight, Edges margins, int spacing, SDL_Color backgroundColor, std::string name);

	// SUB BLOCKS
	UIBlock(int maxWidth, int maxHeight, EUIPositionAlign positionAlignH, EUIPositionAlign positionAlignV, EDirection growthDirectionH, EDirection growthDirectionV,
		bool limitByRows, int limit, bool fillWidth, bool fillHeight, Edges margins, int spacing, SDL_Color backgroundColor, std::string name);

	// SUB BLOCKS (no max width or height, ok with parent block with max width and height)
	UIBlock(EUIPositionAlign positionAlignH, EUIPositionAlign positionAlignV, EDirection growthDirectionH, EDirection growthDirectionV,
		bool limitByRows, int limit, Edges margins, int spacing, SDL_Color backgroundColor, std::string name);


	~UIBlock();

	void updateAnchor(Vect2 nextAnchor);

	Hitbox& getHitbox() override;

	void adjustBlocksWidthHeight();

	void moveElems();

	void updateBlocks();

	void setMaxSize();

	bool isActive() override;

	void setTexture(SDL_Renderer* pRenderer) override;

	std::vector<UIBox*> getAllBoxes();

	std::vector<UIElement*> getAllElems();

	void getAllElems(std::vector<UIElement*>& list);

private:
	void constructBlock(Hitbox hitbox, EUIPositionAlign positionAlignH, EUIPositionAlign positionAlignV, Edges margins);

	void updatePosFromBlockSpace(const Hitbox& blockSpace) override;

	void getAllBoxesInternal(std::vector<UIBox*>& list);

	void getAllElemsInternal(std::vector<UIElement*>& list);

	int getIndexOfFirstActiveElem();

	int getIndexOfLastActiveElem();

	void updateNumRowsCols();
};