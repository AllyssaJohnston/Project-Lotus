#include "settingsManager.h"

// keyboard mappings
std::vector <EKeyboardInput> SettingsManager::vLeftKeys = { EKeyboardInput_LEFT, EKeyboardInput_A };
std::vector <EKeyboardInput> SettingsManager::vUpKeys = { EKeyboardInput_UP, EKeyboardInput_W, EKeyboardInput_SPACE_BAR };
std::vector <EKeyboardInput> SettingsManager::vRightKeys = { EKeyboardInput_RIGHT, EKeyboardInput_D };

EKeyboardInput SettingsManager::resetLevel = EKeyboardInput_R;
EKeyboardInput SettingsManager::resetCheckpoint = EKeyboardInput_T;

EKeyboardInput SettingsManager::shootProjectileHorizontal = EKeyboardInput_J;
EKeyboardInput SettingsManager::shootProjectileVertical = EKeyboardInput_K;

EKeyboardInput SettingsManager::slash = EKeyboardInput_L;

// text scale
float SettingsManager::lastTextScale = 1.0f;
float SettingsManager::textScale = 1.0f;

// DEBUGGING Tools
bool SettingsManager::singleSteppingMode    = false;
bool SettingsManager::frameStepInputRequest = false;
bool SettingsManager::miniGameRushMode      = false;
bool SettingsManager::miniGamePlayerVisionMode = false;
bool SettingsManager::audioMute = false;