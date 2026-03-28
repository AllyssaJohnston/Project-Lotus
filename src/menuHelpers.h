#pragma once
#include <string>
#include "combatAttack.h"
#include "combatAttackHelpers.h"
#include "UIBlock.h"
#include "uiBox.h"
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
	EMenuPageType_MAX
};




void printBlock(const UIBlock& block, const ScreenObject& screen);

void printTextBox(const TextBox& textBox, const ScreenObject& screen);

void printImageBox(const ImageBox& iamgeBox, const ScreenObject& screen);

void printShapeBox(const ShapeBox& shapeBox, const ScreenObject& screen);

void printHealthBox(const HealthBox& healthBox, const ScreenObject& screen);