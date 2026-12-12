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

#include "derageManager.h"

struct MiniGameState
{
    MiniGameStateData&  mData; 
    MiniGameWorldData&  mWorldData;
    KeyboardData&       mKeyboardData;
protected:
    MouseObjects& mMouseObjects;
    LevelManager& mLevelManager;
    DerageManager mDerageManager;
public:

    MiniGameState(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager);
    ~MiniGameState() { ; }

    virtual void start();

    virtual void preTick() { ; }

    virtual void tick();

    void resetState();

    void useInput(const EMiniGameState curStateEnum, const ScreenObject& screenObject);

    void switchFocalCharacter(CombatCharacter* pFocalCharacter);

protected:
    void highlightTile(Tile* pTile);

    virtual void selectTile(Tile* pTile) { ; }

    void setUpForBufferState();

private:
    const int mTicksBeforeFocalInput = 30;
    int mCurTicksBeforeFocalInput = 0;
    void setCombinedPlayerVisionTiles();

    void postTickCharacter(CombatCharacter& character);

    void rotateFocalCharacter(EDirection direction);
};