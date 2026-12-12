#pragma once
#include <string>
#include "Attack/combatAttack.h"
#include "Attack/combatAttackHelpers.h"
#include "UIBlock.h"
#include "uiBox.h"
#include "textBox.h"
#include "imageBox.h"
#include "shapeBox.h"
#include "healthBox.h"
#include "gameStateHelpers.h"
#include "miniGameStateHelpers.h"
#include "settingsManager.h"
#include "worldData.h"
#include "screen.h"
#include "uiHelpers.h"

enum EMenuPageType
{
	EMenuPageType_INVALID = -1,
	EMenuPageType_MAIN_MENU,
	EMenuPageType_MAIN_GAME_MENU,
	EMenuPageType_MINI_GAME_MENU,
	EMenuPageType_LEVEL_SELECTION_MENU,
	EMenuPageType_KEYBOARD_MAPPING_MENU,
	EMenuPageType_TEST_MENU,
	EMenuPageType_MAX
};




void printBlockBackground(const UIBlock& block, const Hitbox& parentCropBox, const ScreenObject& screen);

void printTextBox(const TextBox& textBox, const Hitbox& parentCropBox, const ScreenObject& screen);

void printImageBox(const ImageBox& iamgeBox, const Hitbox& parentCropBox, const ScreenObject& screen);

void printShapeBox(const ShapeBox& shapeBox, const Hitbox& parentCropBox, const ScreenObject& screen);

void printHealthBox(const HealthBox& healthBox, const Hitbox& parentCropBox, const ScreenObject& screen);