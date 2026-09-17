#pragma once
#include "miniGameWorldData.h"
#include "menuManager.h"
#include "uiBoxPresets.h"

void createMenus(MenuManager& menuManager, const ScreenObject& screen, WorldData& worldData, MiniGameWorldData& miniWorldData);

void createMainMenu(MenuManager& menuManager, const ScreenObject& screen);

void createMainGameMenu(MenuManager& menuManager, const ScreenObject& screen);

void createMiniGameMenu(MenuManager& menuManager, const ScreenObject& screen, MiniGameWorldData& worldData);

void createMiniGameCharacterStatsMenu(MenuManager& menuManager, const ScreenObject& screen, MiniGameWorldData& worldData);

void createMiniGameCharacterSelectionMenu(MenuManager& menuManager, const ScreenObject& screen, MiniGameWorldData& worldData);

void createMiniGameCharacterAttackPanel(MenuManager& menuManager, const ScreenObject& screen, MiniGameWorldData& worldData);

void createBlockDiagram(const Action& attack, const int characterIndex, const int attackNum, MenuPage* pPage, UIBlock* pBlock, const std::vector<EMiniGameState>& whenToShow, MenuManager& menuManager, const bool playerBlock);

void createBlockDiagram(int num, int out, const ECombatActionGridPattern type, ECombatActionCategoryType category, const int characterIndex, const int attackNum, MenuPage* pPage, UIBlock* pBlock, const std::vector<EMiniGameState>& whenToShow, MenuManager& menuManager, const bool playerBlock);

void createCharacterHover(MenuManager& menuManager, const ScreenObject& screen, MiniGameWorldData& worldData);

void createLevelSelectionMenu(MenuManager& menuManager, const ScreenObject& screen, WorldData& worldData, MiniGameWorldData& miniGameWorldData);

void createKeyboardMappingsMenu(MenuManager& menuManager, const ScreenObject& screen);

void createTestMenu(MenuManager& menuManager, const ScreenObject& screen);

void setUpFontSizeChart(FontSizeChart& fontSizeChart, SDL_Renderer* pRenderer);