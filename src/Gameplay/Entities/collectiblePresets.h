#pragma once
#include "entityPresets.h"
#include "worldHelpers.h"


struct CCollectiblePreset : public EntityPreset { CCollectiblePreset(); };

struct CKeyPreset : public CCollectiblePreset { CKeyPreset(); };

struct CSavePointPreset : public CCollectiblePreset { CSavePointPreset(); };
static CSavePointPreset gStaticSavePointPreset;

struct CLotusCollectiblePreset : public CCollectiblePreset { CLotusCollectiblePreset(); };
static CLotusCollectiblePreset gStaticLotusCollectiblePreset;

struct CEndOfLevelPreset : public CCollectiblePreset { CEndOfLevelPreset(const bool vertical); };

struct CMiniGameLevelPreset : public CCollectiblePreset
{
	const LevelData nextLevelData;
	CMiniGameLevelPreset(const EEntityCharacterTypes enemyType, const LevelData givenNextLevelData);

	void setUpAnimationPresets(const EEntityCharacterTypes enemyType);
};