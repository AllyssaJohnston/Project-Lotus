#pragma once
#include <vector>
#include <stack>
#include <algorithm>
#include "miniGameState.h"
#include "combatManager.h"
#include "helpers.h"
#include "miniGameLevel.h"
#include "miniGameStateHelpers.h"
#include "miniGameWorldData.h"
#include "lotusAdventureMenus.h"


class MiniGameStateManager
{
public:
    std::vector <MiniGameState*> mvpStates;
    MiniGameState* mpCurState = nullptr;
    MiniGameStateManagerData mData = MiniGameStateManagerData();
    MiniGameWorldData& mWorldData;

    MiniGameStateManager(KeyboardData& keyboardData, MiniGameWorldData& miniGameWorldData, LevelManager& levelManager);

    ~MiniGameStateManager();

    void start();

    void preTick();
    virtual void tick();
    virtual void postTick();

    void undo();

    void printBoard(const ScreenObject& screenObject);

    void printCharacters(const ScreenObject& screenObject);

    void updateCurState(const EMiniGameState state);

private:
    bool mSetUp = false;

    void updateTileColors();

    void colorTile(Tile& tile, const EMiniGameStateAction tileType);

    void createDebugLog();

    std::string getCharacterChangesString();

    std::string getCharacterChangesString2();
};