#pragma once
#include "hitbox.h"
#include "Attack/combatAttack.h"
#include "Character/combatCharacter.h"
#include "Tile/tileHelpers.h"
#include "helpers.h"
#include "miniGameLevel.h"
#include "miniGameStateData.h"
#include "miniGameStateHelpers.h"
#include "miniGameWorldData.h"
#include "screen.h"
#include "keyboard.h"
#include "loggingManager.h"
#include "gtest/gtest_prod.h"


struct MiniGameState
{
    MiniGameStateData&  mData; 
    MiniGameWorldData&  mWorldData;
    KeyboardData&       mKeyboardData;
protected:
    MouseObjects& mMouseObjects;
    LevelManager& mLevelManager;
public:

    MiniGameState(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager);
    ~MiniGameState() { ; }

    virtual void tick() { ; }

    void useInput(const EMiniGameState curStateEnum, const ScreenObject& screenObject);

protected:
    void highlightTile(Tile* pTile);

    virtual void selectTile(Tile* pTile) { ; }

    void setUpForBufferState();

private:

    void postTickCharacter(CombatCharacter& character);

    bool shouldDerageAggressiveCharacter(const CombatCharacter& character);

    bool shouldDerageDefensiveCharacter(const CombatCharacter& character);

    bool shouldDerageMeleeCharacter(const CombatCharacter& character);

    bool shouldDerageRangedCharacter(const CombatCharacter& character);

    bool shouldDeragePackTacticsCharacter(const CombatCharacter& character);

    bool shouldDerageSupportiveCharacter(const CombatCharacter& character);
};
