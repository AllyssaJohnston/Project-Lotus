#pragma once
#include "entityQuadTree.h"

EntityQuadTree::EntityQuadTree(const Hitbox& givenHitbox, std::vector<Entity*>& vpParentEntities)
{
	mHitbox = givenHitbox;
	for (Entity* pEntity : vpParentEntities)
	{
		AddItem(pEntity);
	}
	if (mvpEntities.size() > mNumPrefferedItems && mvpEntities.size() != vpParentEntities.size())
	{
		createChildrenQuads();
	}
}

EntityQuadTree::~EntityQuadTree()
{
	if (mHasChildrenQuads)
	{
		mpQuadTopLeft->~EntityQuadTree();
		mpQuadTopRight->~EntityQuadTree();
		mpQuadBottomLeft->~EntityQuadTree();
		mpQuadBottomRight->~EntityQuadTree();
	}
	else
	{
		mvpEntities.clear(); // don't delete them
		mpQuadTopLeft		= nullptr;
		mpQuadTopRight		= nullptr;
		mpQuadBottomLeft	= nullptr;
		mpQuadBottomRight	= nullptr;
	}
}

Hitbox EntityQuadTree::getHitbox() const { return mHitbox; }

void EntityQuadTree::SetHitbox(const Hitbox& hitbox) { mHitbox = hitbox; }

void EntityQuadTree::AddItem(Entity& entityToAdd)
{
	if (mHasChildrenQuads)
	{
		mpQuadTopLeft->AddItem(entityToAdd);
		mpQuadTopRight->AddItem(entityToAdd);
		mpQuadBottomLeft->AddItem(entityToAdd);
		mpQuadBottomRight->AddItem(entityToAdd);
		return;
	}

	if (mHitbox.overlap(entityToAdd.getMovementManager().getHitbox()))
	{
		addToListIfUnique(mvpEntities, &entityToAdd);
	}
	if (entityToAdd.getSubClassType() == EEntitySubClassTypes_AREA_EFFECT)
	{
		const AreaEffectPlatform& areaEffectPlatform = (AreaEffectPlatform&)(entityToAdd);
		if (mHitbox.overlap(areaEffectPlatform.mAreaEffectHitbox))
		{
			addToListIfUnique(mvpEntities, &entityToAdd);
		}
	}

	if (mvpEntities.size() > mNumPrefferedItems)
	{
		createChildrenQuads();
	}
}

void EntityQuadTree::AddItem(Entity* pEntityToAdd)
{
	if (mHasChildrenQuads)
	{
		mpQuadTopLeft->AddItem(pEntityToAdd);
		mpQuadTopRight->AddItem(pEntityToAdd);
		mpQuadBottomLeft->AddItem(pEntityToAdd);
		mpQuadBottomRight->AddItem(pEntityToAdd);
		return;
	}

	if (mHitbox.overlap(pEntityToAdd->getMovementManager().getHitbox()))
	{
		addToListIfUnique(mvpEntities, pEntityToAdd);
	}
	if (pEntityToAdd->getSubClassType() == EEntitySubClassTypes_AREA_EFFECT)
	{
		const AreaEffectPlatform& areaEffectPlatform = (AreaEffectPlatform&)pEntityToAdd;
		if (mHitbox.overlap(areaEffectPlatform.mAreaEffectHitbox))
		{
			addToListIfUnique(mvpEntities, pEntityToAdd);
		}
	}

	if (mvpEntities.size() > mNumPrefferedItems)
	{
		createChildrenQuads();
	}
}


void EntityQuadTree::RemoveItem(const Entity& entityToRemove)
{
	if (mHasChildrenQuads)
	{
		mpQuadTopLeft->RemoveItem(entityToRemove);
		mpQuadTopRight->RemoveItem(entityToRemove);
		mpQuadBottomLeft->RemoveItem(entityToRemove);
		mpQuadBottomRight->RemoveItem(entityToRemove);
	}
	else
	{
		std::vector<Entity*>::iterator iter = std::find(mvpEntities.begin(), mvpEntities.end(), &entityToRemove);
		if (iter != mvpEntities.end())
		{
			mvpEntities.erase(iter);
		}
		
	}
}

void EntityQuadTree::RemoveItem(const Entity* const pEntityToRemove)
{
	if (mHasChildrenQuads)
	{
		mpQuadTopLeft->RemoveItem(pEntityToRemove);
		mpQuadTopRight->RemoveItem(pEntityToRemove);
		mpQuadBottomLeft->RemoveItem(pEntityToRemove);
		mpQuadBottomRight->RemoveItem(pEntityToRemove);
	}
	else
	{
		std::vector<Entity*>::iterator iter = std::find(mvpEntities.begin(), mvpEntities.end(), pEntityToRemove);
		if (iter != mvpEntities.end())
		{
			mvpEntities.erase(iter);
		}
	}
}

void EntityQuadTree::getEntitiesInHitbox(std::vector<Entity*>& pList, const Hitbox& givenHitbox) const
{
	if (mHasChildrenQuads)
	{
		mpQuadTopLeft->getEntitiesInHitbox(pList, givenHitbox);
		mpQuadTopRight->getEntitiesInHitbox(pList, givenHitbox);
		mpQuadBottomLeft->getEntitiesInHitbox(pList, givenHitbox);
		mpQuadBottomRight->getEntitiesInHitbox(pList, givenHitbox);
	}
	else
	{
		for (Entity* pEntityToCheck : mvpEntities)
		{
			if (pEntityToCheck->getMovementManager().getHitbox().overlap(givenHitbox))
			{
				addToListIfUnique(pList, pEntityToCheck);
			}
			if (pEntityToCheck->getSubClassType() == EEntitySubClassTypes_AREA_EFFECT)
			{
				const AreaEffectPlatform& areaEffectPlatform = (AreaEffectPlatform&)pEntityToCheck;
				if (mHitbox.overlap(areaEffectPlatform.mAreaEffectHitbox))
				{
					addToListIfUnique(pList, pEntityToCheck);
				}
			}
		}
	}
}

void EntityQuadTree::getEntitiesInHitbox(std::vector<Entity*>& pList, const Hitbox& givenHitbox, EEntityClassTypes classType) const
{
	if (mHasChildrenQuads)
	{
		mpQuadTopLeft->getEntitiesInHitbox(pList, givenHitbox, classType);
		mpQuadTopRight->getEntitiesInHitbox(pList, givenHitbox, classType);
		mpQuadBottomLeft->getEntitiesInHitbox(pList, givenHitbox, classType);
		mpQuadBottomRight->getEntitiesInHitbox(pList, givenHitbox, classType);
	}
	else
	{
		for (Entity* pEntityToCheck : mvpEntities)
		{
			if (pEntityToCheck->getClassType() == classType)
			{
				if (pEntityToCheck->getMovementManager().getHitbox().overlap(givenHitbox))
				{
					addToListIfUnique(pList, pEntityToCheck);
				}
				if (classType == EEntitySubClassTypes_AREA_EFFECT && pEntityToCheck->getSubClassType() == EEntitySubClassTypes_AREA_EFFECT)
				{
					const AreaEffectPlatform& areaEffectPlatform = (AreaEffectPlatform&)pEntityToCheck;
					if (mHitbox.overlap(areaEffectPlatform.mAreaEffectHitbox))
					{
						addToListIfUnique(pList, pEntityToCheck);
					}
				}
			}
		}
	}
}

void EntityQuadTree::createChildrenQuads()
{
	mHasChildrenQuads = true;

	int quadWidth = mHitbox.getWidth() / 2;
	int quadHeight = mHitbox.getHeight() / 2;
	int x1 = mHitbox.getTopLeft().getX();
	int xMid = mHitbox.getTopLeft().getX() + quadWidth;
	int y1 = mHitbox.getTopLeft().getY();
	int yMid = mHitbox.getTopLeft().getY() + quadHeight;


	mpQuadTopLeft		= new EntityQuadTree(Hitbox(CoordsX1Y1WidthHeight(x1,   y1,		quadWidth, quadHeight)), mvpEntities);
	mpQuadTopRight		= new EntityQuadTree(Hitbox(CoordsX1Y1WidthHeight(xMid, y1,		quadWidth, quadHeight)), mvpEntities);
	mpQuadBottomLeft	= new EntityQuadTree(Hitbox(CoordsX1Y1WidthHeight(x1,	yMid,	quadWidth, quadHeight)), mvpEntities);
	mpQuadBottomRight	= new EntityQuadTree(Hitbox(CoordsX1Y1WidthHeight(xMid, yMid,	quadWidth, quadHeight)), mvpEntities);
	mvpEntities.clear();
}