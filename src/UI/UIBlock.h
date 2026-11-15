#pragma once
#include "uiBox.h"
#include "uiElement.h"

class UIBlock : public UIElement
{
public:
	const std::string		mName;
	std::vector<UIElement*>	mvpSubElems = {};	// more blocks or ui boxes
	Hitbox					mHitbox;			// for entire block
	Hitbox					mCropBox;			// region of UIBlock that will be printed to the screen
	
	const SDL_Color			mBackgroundColor;

	bool					mScrollable = false;
	
protected:
	const bool mLimitByRows;
	const int  mLimit	= -1;
	int  mNumRows		= -1;
	int  mNumCols		= -1;

	std::vector<int> mvRowHeights = {};
	std::vector<int> mvColWidths = {};

	const int  mSpacing = 0;

	bool   mFillWidth = false;
	bool   mFillHeight = false;

	Vect2  mAnchorPoint;
	int mYOffset = 0; // from top

	const EDirection mGrowthDirectionHorizontal = EDirection_INVALID;
	const EDirection mGrowthDirectionVertical = EDirection_INVALID;

public:
	// HEAD BLOCK
	UIBlock(const Hitbox hitbox, const EUIPositionAlign positionAlignH, const EUIPositionAlign positionAlignV, const EDirection growthDirectionH, const EDirection growthDirectionV,
		const bool limitByRows, const int limit, const bool fillWidth, const bool fillHeight, const Edges margins, const int spacing, const SDL_Color backgroundColor, const std::string name);

	// SUB BLOCKS
	UIBlock(const int maxWidth, const int maxHeight, const EUIPositionAlign positionAlignH, const EUIPositionAlign positionAlignV, const EDirection growthDirectionH, const EDirection growthDirectionV,
		const bool limitByRows, const int limit, const bool fillWidth, const bool fillHeight, const Edges margins, const int spacing, const SDL_Color backgroundColor, const std::string name);

	// SUB BLOCKS (no max width or height, ok with parent block with max width and height)
	UIBlock(const EUIPositionAlign positionAlignH, const EUIPositionAlign positionAlignV, const EDirection growthDirectionH, const EDirection growthDirectionV,
		const bool limitByRows, const int limit, const Edges margins, const int spacing, const SDL_Color backgroundColor, const std::string name);


	~UIBlock();

	void updateAnchor(const Vect2 nextAnchor);

	Hitbox& getHitbox() override;

	Hitbox& getCropbox() override;

	// set up this block's hitbox and cropbox based on child elems
	virtual void adjustBlocksWidthHeight();

	// move all child elems in virtual space
	void moveElems();

	void updateBlocks();

	void setMaxSize();

	bool isActive() override;

	void setUpTexture(SDL_Renderer* pRenderer) override;

	std::vector<UIBox*> getAllBoxes();

	std::vector<UIElement*> getAllElems();

	void getAllElems(std::vector<UIElement*>& vpList);

protected:
	void constructBlock(const Hitbox hitbox, const EUIPositionAlign positionAlignH, const EUIPositionAlign positionAlignV, const Edges margins);

	void updatePosFromBlockSpace(const Hitbox& blockSpace) override;

	void getAllBoxesInternal(std::vector<UIBox*>& vpList);

	void getAllElemsInternal(std::vector<UIElement*>& vpList);

	int getIndexOfFirstActiveElem();

	int getIndexOfLastActiveElem();

	void updateNumRowsCols();
};

class UIScrollBlock : public UIBlock
{
	EDirection mScrollAnchor = EDirection_UP; // reset position to top
	float mScrollMultiplier = .015f;
	float mScrollLerp = .15f;

public:
	bool mScrolledThisFrame = false;

	// HEAD BLOCK
	UIScrollBlock(const Hitbox hitbox, const EUIPositionAlign positionAlignH, const EUIPositionAlign positionAlignV, const EDirection growthDirectionH, const EDirection growthDirectionV, const EDirection scrollAnchor,
		const bool limitByRows, const int limit, const bool fillWidth, const bool fillHeight, const Edges margins, const int spacing, const SDL_Color backgroundColor, const std::string name);

	// SUB BLOCKS
	UIScrollBlock(const int maxWidth, const int maxHeight, const EUIPositionAlign positionAlignH, const EUIPositionAlign positionAlignV, const EDirection growthDirectionH, const EDirection growthDirectionV, const EDirection scrollAnchor,
		const bool limitByRows, const int limit, const bool fillWidth, const bool fillHeight, const Edges margins, const int spacing, const SDL_Color backgroundColor, const std::string name);

	// SUB BLOCKS (no max width or height, ok with parent block with max width and height)
	UIScrollBlock(const EUIPositionAlign positionAlignH, const EUIPositionAlign positionAlignV, const EDirection growthDirectionH, const EDirection growthDirectionV, const EDirection scrollAnchor,
		const bool limitByRows, const int limit, const Edges margins, const int spacing, const SDL_Color backgroundColor, const std::string name);

	void adjustBlocksWidthHeight() override;

	void scroll(const float scrollInput, std::chrono::nanoseconds duration);
};