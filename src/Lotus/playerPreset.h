#pragma once
#include "Entities/entityPresets.h"
#include "globals.h"

struct CPlayerPreset : public EntityPreset
{
	const int mSwordSlashWidth  { 50 };
	const int mSwordSlashHeight { 30 };

	CPlayerPreset();
};