#include "UIBlock.h"

UIBlock::~UIBlock()
{
	for (UIElement* pElem : mvpSubElems)
	{
		if (pElem->mClassType == EUIClass_BLOCK)
		{
			((UIBlock*)pElem)->~UIBlock();
			delete pElem;
			pElem = nullptr;
		}
		else // BOX
		{
			pElem = nullptr;
		}
	}
	mvpSubElems.clear();
}

UIBlock::UIBlock(const Hitbox hitbox, const EUIPositionAlign positionAlignH, const EUIPositionAlign positionAlignV, const EDirection growthDirectionH, const EDirection growthDirectionV,
	const bool limitByRows, const int limit, const bool fillWidth, const bool fillHeight, const Edges margins, const int spacing, const SDL_Color backgroundColor, const std::string name)
	: mGrowthDirectionHorizontal(growthDirectionH), mGrowthDirectionVertical(growthDirectionV), mLimitByRows(limitByRows), mLimit(limit), mFillWidth(fillWidth), mFillHeight(fillHeight), mSpacing(spacing), 
	mBackgroundColor(backgroundColor), mName(name) { constructBlock(hitbox, positionAlignH, positionAlignV, margins); }

UIBlock::UIBlock(const int maxWidth, const int maxHeight, const EUIPositionAlign positionAlignH, const EUIPositionAlign positionAlignV,
	const EDirection growthDirectionH, const EDirection growthDirectionV, const bool limitByRows, const int limit, const bool fillWidth, const bool fillHeight, const Edges margins, const int spacing,
	const SDL_Color backgroundColor, const std::string name) : mGrowthDirectionHorizontal(growthDirectionH), mGrowthDirectionVertical(growthDirectionV),
	mLimitByRows(limitByRows), mLimit(limit), mFillWidth(fillWidth), mFillHeight(fillHeight), mSpacing(spacing), mBackgroundColor(backgroundColor), mName(name)
	{ constructBlock(Hitbox(0, maxWidth, 0, maxHeight), positionAlignH, positionAlignV, margins); }

UIBlock::UIBlock(const EUIPositionAlign positionAlignH, const EUIPositionAlign positionAlignV, const EDirection growthDirectionH, const EDirection growthDirectionV, const bool limitByRows, const int limit, 
	const Edges margins, const int spacing, const SDL_Color backgroundColor, const std::string name) : mGrowthDirectionHorizontal(growthDirectionH), mGrowthDirectionVertical(growthDirectionV), 
	mLimitByRows(limitByRows), mLimit(limit), mSpacing(spacing), mBackgroundColor(backgroundColor), mName(name)
{
	mMaxWidth = INT_MAX;
	mMaxHeight = INT_MAX;
	mFillWidth  = false;
	mFillHeight = false;
	int arbNum = 2000;
	constructBlock(Hitbox(0, arbNum, 0, arbNum), positionAlignH, positionAlignV, margins);
}


void UIBlock::constructBlock(const Hitbox hitbox, const EUIPositionAlign positionAlignH, const EUIPositionAlign positionAlignV, const Edges margins)
{
	mClassType = EUIClass_BLOCK;
	mHitbox		= hitbox;
	mCropBox	= hitbox;
	mMaxWidth	= hitbox.getWidth();
	mMaxHeight	= hitbox.getHeight();

	mPositionAlignH = positionAlignH;
	mPositionAlignV = positionAlignV;
	int startX = 0;
	int startY = 0;
	switch (mPositionAlignH)
	{
	case EUIPositionAlign_LEFT:
		startX = hitbox.getTopLeft().getX();
		break;
	case EUIPositionAlign_CENTER:
		startX = hitbox.getCenter().getX();
		break;
	case EUIPositionAlign_RIGHT:
		startX = hitbox.getBottomRight().getX();
		break;
	default:
		SDL_assert(false);
		break;
	}
	switch (mPositionAlignV)
	{
	case EUIPositionAlign_TOP:
		startY = hitbox.getTopLeft().getY();
		break;
	case EUIPositionAlign_CENTER:
		startY = hitbox.getCenter().getY();
		break;
	case EUIPositionAlign_BOTTOM:
		startY = hitbox.getBottomRight().getY();
		break;
	default:
		SDL_assert(false);
		break;
	}

	mAnchorPoint = Vect2(startX, startY);
	mMargins = margins;
}

void UIBlock::updateAnchor(const Vect2 nextAnchor) { mAnchorPoint = nextAnchor; }

Hitbox& UIBlock::getHitbox() { return mHitbox; }

Hitbox& UIBlock::getCropbox() { return mCropBox; }

void UIBlock::adjustBlocksWidthHeight()
{
	// update num rows
	mvRowHeights.clear();
	mvColWidths.clear();
	updateNumRowsCols();

	int firstActive = -1;
	int lastActive = -1;

	for (int i = 0; i < (int)mvpSubElems.size(); i++)
	{
		UIElement& elem = *mvpSubElems[i];
		int x = i / mNumCols;
		int y = i - (x * mNumCols);

		if (elem.mClassType == EUIClass_BLOCK)
		{
			((UIBlock&)elem).adjustBlocksWidthHeight();
		}

		int curWidth = 0;
		int curHeight = 0;
		if (elem.isActive())
		{
			if (firstActive == -1)
			{
				firstActive = i;
			}
			lastActive = i;

			curWidth = elem.getCropbox().getWidth();
			if (curWidth != 0)
			{
				curWidth += elem.mMargins.mLeft + elem.mMargins.mRight + mSpacing;
			}
			curHeight = elem.getCropbox().getHeight();
			if (curHeight != 0)
			{
				curHeight += elem.mMargins.mTop + elem.mMargins.mBottom + mSpacing;
			}
		}

		if (mvRowHeights.size() <= x)
		{
			mvRowHeights.push_back(curHeight);
		}
		else
		{
			mvRowHeights[x] = std::max(mvRowHeights[x], curHeight);
		}

		if (mvColWidths.size() <= y)
		{
			mvColWidths.push_back(curWidth);
		}
		else
		{
			mvColWidths[y] = std::max(mvColWidths[y], curWidth);
		}
	}

	int totalWidth = 0;
	for (int curWidth : mvColWidths)
	{
		totalWidth += curWidth;
	}
	int totalHeight = 0;
	for (int curHeight : mvRowHeights)
	{
		totalHeight += curHeight;
	}

	// restrict to within 0 to max
	totalWidth  = std::max(totalWidth, 0);
	totalHeight = std::max(totalHeight, 0);
	int cropWidth	= std::min(totalWidth, mMaxWidth);
	int cropHeight  = std::min(totalHeight, mMaxHeight);
	if (mFillWidth && firstActive != -1 && lastActive != -1)
	{
		// center items if not full
		int difWidth = mMaxWidth - cropWidth;
		mvColWidths[firstActive / mNumRows] += difWidth / 2;
		mvColWidths[lastActive / mNumRows] += difWidth / 2;
		// then set to full width
		totalWidth	= std::max(totalWidth, mMaxWidth);
		cropWidth	= mMaxWidth;
	}
	if (mFillHeight && firstActive != -1 && lastActive != -1)
	{
		// center items if not full
		int difHeight = mMaxHeight - cropHeight;
		mvRowHeights[firstActive / mNumCols] += difHeight / 2;
		mvRowHeights[lastActive / mNumCols]  += difHeight / 2;
		// then set to full width
		totalHeight = std::max(totalHeight, mMaxHeight);;
		cropHeight = mMaxHeight;
	}

	mCropBox.setWidth(cropWidth);
	mCropBox.setHeight(cropHeight);
	mHitbox.setWidth(totalWidth);
	mHitbox.setHeight(totalHeight);
}

void UIBlock::moveElems()
{
	// left to right
	int i = getIndexOfFirstActiveElem();
	if (i == -1)
	{
		return;
	}
	UIElement* pLastElem = mvpSubElems[i];

	int lastRow;
	int lastCol;
	int curRow = i / mNumCols;
	int curCol = i - (curRow * mNumCols);

	// box margins are taken into account for colWidths and rowHeights
	int x1;
	int x2;
	int y1;
	int y2;
	if (mGrowthDirectionHorizontal == EDirection_RIGHT)
	{
		x1 = mHitbox.getTopLeft().getX();
		for (int c = 0; c < curCol; c++)
		{
			x1 += mvColWidths[c];
		}
		x2 = x1 + mvColWidths[curCol];
	}
	else
	{
		int totalWidth = 0;
		for (int c = curCol + 1; c < (int)mvColWidths.size(); c++)
		{
			totalWidth += mvColWidths[c];
		}
		x2 = mHitbox.getBottomRight().getX() - totalWidth;
		x1 = x2 - mvColWidths[curCol];
	}

	if (mGrowthDirectionVertical == EDirection_DOWN)
	{
		y1 = mHitbox.getTopLeft().getY();
		for (int r = 0; r < curRow; r++)
		{
			y1 += mvRowHeights[r];
		}
		y2 = y1 + mvRowHeights[curRow];
	}
	else
	{
		int totalHeight = 0;
		for (int r = curRow + 1; r < (int)mvRowHeights.size(); r++)
		{
			totalHeight += mvRowHeights[r];
		}
		y2 = mHitbox.getBottomRight().getY() - totalHeight;
		y1 = y2 - mvRowHeights[curRow];
	}
	Hitbox blockSpace{ x1 + pLastElem->mMargins.mLeft, x2 - pLastElem->mMargins.mRight, y1 + pLastElem->mMargins.mTop - mYOffset, y2 - pLastElem->mMargins.mBottom - mYOffset};

	pLastElem->updatePosFromBlockSpace(blockSpace);
	if (pLastElem->mClassType == EUIClass_BLOCK)
	{
		((UIBlock*)pLastElem)->moveElems();
	}

	for (int count = i + 1; count < mvpSubElems.size(); count++)
	{
		UIElement* pCurElem = mvpSubElems[count];
		if (!pCurElem->isActive())
		{
			continue;
		}

		lastRow = curRow;
		lastCol = curCol;
		curRow = count / mNumCols;
		curCol = count - (curRow * mNumCols);

		if (curCol == 0)
		{
			// next row
			// x is the leftmost it can be
			if (mGrowthDirectionHorizontal == EDirection_RIGHT)
			{
				x1 = mHitbox.getTopLeft().getX();
				x2 = x1 + mvColWidths[0];
			}
			else // left
			{
				int totalWidth = 0;
				for (int c = curCol + 1; c < (int)mvColWidths.size(); c++)
				{
					totalWidth += mvColWidths[c];
				}
				x2 = mHitbox.getBottomRight().getX() - totalWidth;
				x1 = x2 - mvColWidths[curCol];
			}

			// shift the new y pos
			if (mGrowthDirectionVertical == EDirection_DOWN)
			{
				y1 += mvRowHeights[lastRow];
				y2 = y1 + mvRowHeights[curRow];
			}
			else // up
			{
				y2 += mvRowHeights[curRow];
				y1 = y2 - mvRowHeights[curRow];
			}
		}
		else
		{
			// next col
			if (mGrowthDirectionHorizontal == EDirection_RIGHT)
			{
				x1 += mvColWidths[lastCol];
				x2 = x1 + mvColWidths[curCol];
			}
			else // left
			{
				x2 += mvColWidths[curCol];
				x1 = x2 - mvColWidths[curCol];
			}
		}
		Hitbox blockSpace{x1 + pCurElem->mMargins.mLeft, x2 - pCurElem->mMargins.mRight, y1 + pCurElem->mMargins.mTop - mYOffset, y2 - pCurElem->mMargins.mBottom - mYOffset};

		pCurElem->updatePosFromBlockSpace(blockSpace);
		if (pCurElem->mClassType == EUIClass_BLOCK)
		{
			((UIBlock*)pCurElem)->moveElems();
		}

		pLastElem = pCurElem;
	}
}

// only called on the head blocks in menu page
void UIBlock::updateBlocks()
{
	// figure out all block widths and heights
	adjustBlocksWidthHeight();

	int x = mAnchorPoint.getX();
	int y = mAnchorPoint.getY();

	if (mPositionAlignH == EUIPositionAlign_CENTER)
	{
		x -= mCropBox.getWidth() / 2;
	}
	if (mPositionAlignV == EUIPositionAlign_CENTER)
	{
		y -= mCropBox.getHeight() / 2;
	}

	switch (mGrowthDirectionHorizontal)
	{
	case EDirection_RIGHT:
		x += mMargins.mLeft;
		break;
	case EDirection_LEFT:
		x -= mCropBox.getWidth() + mMargins.mRight;
		break;
	default:
		SDL_assert(false);
		break;
	}

	switch (mGrowthDirectionVertical)
	{
	case EDirection_DOWN:
		y += mMargins.mTop;
		break;
	case EDirection_UP:
		y -= mCropBox.getHeight() + mMargins.mBottom;
		break;
	default:
		SDL_assert(false);
		break;
	}

	mCropBox.setTopLeft(Vect2(x, y)); // in a non-scroll box, have cropbox follow hitbox pos
	mHitbox.setTopLeft(Vect2(x, y));

	// figure out block locations
	moveElems();
}


void UIBlock::setMaxSize()
{
	for (UIElement* pElem : mvpSubElems)
	{
		if (pElem->mClassType == EUIClass_BLOCK)
		{
			((UIBlock*)pElem)->setMaxSize();
		}
		if (pElem->isActive())
		{
			if (pElem->getCropbox().getWidth() > mCropBox.getWidth())
			{
				pElem->getCropbox().setWidth(mCropBox.getWidth()); // pure crop
			}

			if (pElem->getCropbox().getHeight() > mCropBox.getHeight())
			{
				pElem->getCropbox().setHeight(mCropBox.getHeight()); // pure crop
			}
		}
		
	}
}

bool UIBlock::isActive() { return mHitbox.getWidth() > 0 || mHitbox.getHeight() > 0; }

void UIBlock::updatePosFromBlockSpace(const Hitbox& blockSpace) 
{ 
	Vect2 topLeft = getUpdatedPosFromBlockSpace(blockSpace);
	mHitbox.setTopLeft(topLeft);
	mCropBox.setTopLeft(topLeft);
}

void UIBlock::setUpTexture(SDL_Renderer* pRenderer)
{
	for (UIElement* pElem : mvpSubElems)
	{
		pElem->setUpTexture(pRenderer);
	}
}

std::vector<UIBox*> UIBlock::getAllBoxes()
{
	std::vector<UIBox*> list;
	getAllBoxesInternal(list);
	return list;
}

std::vector<UIElement*> UIBlock::getAllElems()
{
	std::vector<UIElement*> list;
	getAllElemsInternal(list);
	return list;
}

void UIBlock::getAllElems(std::vector<UIElement*>& vpList) { getAllElemsInternal(vpList); }

void UIBlock::getAllBoxesInternal(std::vector<UIBox*>& vpList) 
{
	for (UIElement* pElem : mvpSubElems)
	{
		if (pElem->mClassType == EUIClass_BLOCK)
		{
			((UIBlock*)pElem)->getAllBoxesInternal(vpList);
		}
		else // BOX
		{
			vpList.push_back((UIBox*)pElem);
		}
	}
}

void UIBlock::getAllElemsInternal(std::vector<UIElement*>& vpList)
{
	vpList.push_back(this);
	for (UIElement* pElem : mvpSubElems)
	{
		if (pElem->mClassType == EUIClass_BLOCK)
		{
			((UIBlock*)pElem)->getAllElemsInternal(vpList);
		}
		else // BOX
		{
			vpList.push_back((UIBox*)pElem);
		}
	}
}

int UIBlock::getIndexOfFirstActiveElem()
{
	for (int i = 0; i < (int)mvpSubElems.size(); i++) 
	{
		if (mvpSubElems[i]->isActive())
		{
			return i;
		}
	}
	return -1;
}

int UIBlock::getIndexOfLastActiveElem()
{
	for (int i = (int)mvpSubElems.size() - 1; i > - 1; i--)
	{
		if (mvpSubElems[i]->isActive())
		{
			return i;
		}
	}
	return -1;
}

void UIBlock::updateNumRowsCols()
{
	if (mLimitByRows)
	{
		mNumRows = mLimit;
		mNumCols = (int)ceil((float)mvpSubElems.size() / (float)mNumRows);
	}
	else
	{
		mNumCols = mLimit;
		mNumRows = (int)ceil((float)mvpSubElems.size() / (float)mNumCols);
	}
}


UIScrollBlock::UIScrollBlock(const Hitbox hitbox, const EUIPositionAlign positionAlignH, const EUIPositionAlign positionAlignV, const EDirection growthDirectionH, const EDirection growthDirectionV, const EDirection scrollAnchor,
	const bool limitByRows, const int limit, const bool fillWidth, const bool fillHeight, const Edges margins, const int spacing, const SDL_Color backgroundColor, const std::string name)
	: UIBlock(hitbox, positionAlignH, positionAlignV, growthDirectionH, growthDirectionV, limitByRows, limit, fillWidth, fillHeight, margins, spacing, backgroundColor, name) 
{
	mScrollAnchor = scrollAnchor;
	mScrollable = true;
}

UIScrollBlock::UIScrollBlock(const int maxWidth, const int maxHeight, const EUIPositionAlign positionAlignH, const EUIPositionAlign positionAlignV, const EDirection growthDirectionH, const EDirection growthDirectionV, const EDirection scrollAnchor,
	const bool limitByRows, const int limit, const bool fillWidth, const bool fillHeight, const Edges margins, const int spacing, const SDL_Color backgroundColor, const std::string name)
	: UIBlock(maxWidth, maxHeight, positionAlignH, positionAlignV, growthDirectionH, growthDirectionV, limitByRows, limit, fillWidth, fillHeight, margins, spacing, backgroundColor, name)
{
	mScrollAnchor = scrollAnchor;
	mScrollable = true;
}

// SUB BLOCKS (no max width or height, ok with parent block with max width and height)
UIScrollBlock::UIScrollBlock(const EUIPositionAlign positionAlignH, const EUIPositionAlign positionAlignV, const EDirection growthDirectionH, const EDirection growthDirectionV, const EDirection scrollAnchor,
	const bool limitByRows, const int limit, const Edges margins, const int spacing, const SDL_Color backgroundColor, const std::string name)
	: UIBlock(positionAlignH, positionAlignV, growthDirectionH, growthDirectionV, limitByRows, limit, margins, spacing, backgroundColor, name)
{
	mScrollAnchor = scrollAnchor;
	mScrollable = true;
}


void UIScrollBlock::adjustBlocksWidthHeight()
{
	int oldHitboxHeight = mHitbox.getHeight();
	int oldCropWidth = mCropBox.getWidth();
	int oldCropHeight = mCropBox.getHeight();
	UIBlock::adjustBlocksWidthHeight();
	// reset the scroll offset if the crop box changes
	if (mCropBox.getWidth() != oldCropWidth || mCropBox.getHeight() != oldCropHeight || oldHitboxHeight > mHitbox.getHeight())
	{
		mYOffset = mScrollAnchor == EDirection_UP ? 0 : mHitbox.getHeight() - mCropBox.getHeight();
	}
	if (oldHitboxHeight != mHitbox.getHeight() && mScrollAnchor == EDirection_DOWN)
	{
		mYOffset = mHitbox.getHeight() - mCropBox.getHeight();
	}
}

void UIScrollBlock::scroll(const float scrollInput, std::chrono::nanoseconds duration)
{
	if (abs(scrollInput) <= FLT_EPSILON)
	{
		return;
	}
	int sign = scrollInput > 0 ? 1 : -1;
	int roundedScrollAmount = abs((int)(scrollInput * mScrollMultiplier * duration.count()));
	roundedScrollAmount = std::max(std::min(roundedScrollAmount, 50), 1);

	if (duration.count() > 0)
	{
		int x = 0;
	}

	int scrollAmount = roundedScrollAmount * sign;
	mYOffset += scrollAmount;
	mYOffset = std::min(std::max(0, mYOffset), mHitbox.getHeight() - mCropBox.getHeight());
	mScrolledThisFrame = true;
}