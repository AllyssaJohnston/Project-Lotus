#pragma once
#include "EntityPresets.h"
#include "globals.h"

struct PPlatformPreset : public EntityPreset
{
	std::vector <AnimationPreset> mHorizontalAnimationPresets{};
	std::vector <AnimationPreset> mVerticalAnimationPresets{};
	HitboxEdges					  mHiddenHitboxEdges{ HitboxEdges() };
	EImageRendering				  mHowToDetermineWidthHeight{ EImageRendering_CHUNK_IMAGES };

	int mExtraWidth{  0 };
	int mExtraHeight{ 0 };

	PPlatformPreset();
};

struct PStandardPreset : public PPlatformPreset
{
	PStandardPreset(int worldNumber);

	void setUpAnimationPresets(EWorldType worldType);
};

struct PSolidPreset : public PPlatformPreset
{
	PSolidPreset(int worldNumber);

	void setUpAnimationPresets(EWorldType worldType);
};

struct PStickyPreset : public PPlatformPreset { PStickyPreset(); };

struct PIcyPreset : public PPlatformPreset { PIcyPreset(); };

struct PMagneticPreset: public PPlatformPreset { PMagneticPreset(); };

struct PCrumblingPreset : public PPlatformPreset
{
	HitboxEdges mHiddenHitboxEdges{ HitboxEdges() };

	PCrumblingPreset();
};

struct PSpikePreset : public PPlatformPreset { PSpikePreset(); };

struct PLavaPreset : public PPlatformPreset { PLavaPreset(); };

struct PElectricPreset : public PPlatformPreset { PElectricPreset(); };

struct PBouncyPreset : public PPlatformPreset { PBouncyPreset(); };

struct PWallJumpablePreset : public PPlatformPreset { PWallJumpablePreset(); };


struct PGatePreset : public PPlatformPreset 
{
	PGatePreset(int worldNumber);

	void setUpAnimationPresets(EWorldType worldType);
};

struct PTargetGatePreset : public PGatePreset 
{
	PTargetGatePreset(int worldNumber);

	void setUpAnimationPresets(EWorldType worldType);
};

struct PPressureOperatedGatePreset : public PGatePreset
{
	PPressureOperatedGatePreset();
};


struct PTargetPreset : public PPlatformPreset
{
	PTargetPreset(int worldNumber);

	void setUpAnimationPresets(EWorldType worldType);
};


struct PCratePreset : public PPlatformPreset { PCratePreset(); };

struct PMagneticCratePreset : public PCratePreset { PMagneticCratePreset(); };

struct PArmoredCratePreset : public PCratePreset { PArmoredCratePreset(); };


struct PPressurePlatePreset : public PPlatformPreset { PPressurePlatePreset(); };


struct PMovingPreset : public PPlatformPreset
{
	PMovingPreset(int worldNumber);

	void setUpAnimationPresets(EWorldType worldType);
};


struct PAreaEffectPlatformPreset : public PPlatformPreset
{
	std::vector <AnimationPreset> mvUpAnimationPresets{};
	std::vector <AnimationPreset> mvDownAnimationPresets{};
	std::vector <AnimationPreset> mvLeftAnimationPresets{};
	std::vector <AnimationPreset> mvRightAnimationPresets{};
	std::vector <AnimationPreset> mvAreaEffectUpAnimationPresets{};
	std::vector <AnimationPreset> mvAreaEffectDownAnimationPresets{};
	std::vector <AnimationPreset> mvAreaEffectLeftAnimationPresets{};
	std::vector <AnimationPreset> mvAreaEffectRightAnimationPresets{};
	int mAreaEffectMovement{ 0 };
	// Upward wind only. Pixels to rise from the touch. 0 uses the area-effect box height.
	int mLaunchHeight{ 0 };
	// Upward wind only. Frames the rise takes. 0 keeps the per-frame push.
	int mLaunchDurationFrames{ 0 };

	PAreaEffectPlatformPreset();
};

struct PWindGustPlatformPreset : public PAreaEffectPlatformPreset
{
	PWindGustPlatformPreset();

	void setUpAnimationPresets();
};