#pragma once
#include <vector>
#include <stack>
#include <algorithm>
#include "MiniGameState/miniGameState.h"
#include "miniGameStateManagerData.h"
#include "combatManager.h"
#include "helpers.h"
#include "miniGameLevel.h"
#include "miniGameStateHelpers.h"
#include "miniGameWorldData.h"
#include "lotusAdventureMenus.h"
#include "MiniGameState/MiniGameStateBuffer.h"
#include "MiniGameState/miniGameStateCharacterStunned.h"
#include "MiniGameState/miniGameStateEnemyMoveCharacter.h"
#include "MiniGameState/miniGameStateEnemyTakeAction.h"
#include "MiniGameState/miniGameStateExit.h"
#include "MiniGameState/miniGameStatePlayerCompleteAction.h"
#include "MiniGameState/miniGameStatePlayerMoveCharacter.h"
#include "MiniGameState/miniGameStatePlayerWaitForActionInput.h"
#include "MiniGameState/miniGameStatePlayerWaitForMoveInput.h"


class MiniGameStateManager
{
public:
    std::vector <MiniGameState*> mvpStates{};
    MiniGameState* mpCurState{ nullptr };
    MiniGameStateManagerData mData{ MiniGameStateManagerData() };
    MiniGameWorldData& mWorldData;
    MouseObjects mMouseObjects{ MouseObjects() };
    
    MiniGameStateManager(KeyboardData& keyboardData, MiniGameWorldData& miniGameWorldData, LevelManager& levelManager);

    ~MiniGameStateManager();

    void start();

    void preTick();
    virtual void tick();
    virtual void postTick();

    void undo();

    void resetStats();

    //TODO, rename "render"
    void printBoard(const ScreenObject& screenObject);

    void updateCurState(const EMiniGameState state);

private:
    
    bool mSetUp{ false };

    std::set<Tile*> mvpCombinedCharacterVisionRangeTiles;

    void setCombinedPlayerVisionTiles();

    void updateTileColors();

    void printCharacters(const ScreenObject& screenObject);

    void createDebugLog();

    std::string getCharacterChangesString();

    bool shouldDerageAggressiveCharacter(CombatCharacter& character);

    bool shouldDerageDefensiveCharacter(CombatCharacter& character);

    bool shouldDerageMeleeCharacter(CombatCharacter& character);

    bool shouldDerageRangedCharacter(CombatCharacter& character);
};