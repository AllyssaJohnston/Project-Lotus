#pragma once
#include "gameStateHelpers.h"
#include "menuManager.h"
#include "menuDataController.h"
#include "miniGameStateManager.h"
#include "keyboard.h"
#include "loggingManager.h"
#include "miniGameStateHelpers.h"
#include "audioManager.h"

class GameState
{
public:
    KeyboardData& mKeyboardData;

    MenuManager& mMenuManager;
    MenuDataController& mMenuDataController;

    GameStateData& mGameStateData;

    ScreenObject& mScreen;

    int mTicksSinceInput = 0;
    int mTicksBeforeUseInput = 10;

protected:
    Hitbox mMouseHitbox;

public:

    GameState(GameStateData& gameStateData, KeyboardData& keyboardData, MenuManager& menuManager, MenuDataController& menuController, ScreenObject& screen);

    virtual ~GameState() { ; }

    virtual void preTick();

    virtual void tick(GameStateManagerData& gameStateManagerData, MiniGameStateManager& miniGameStateManager) { ; }

    void getInput();

    virtual void useInput(GameStateManagerData& gameStateManagerData);

    virtual void useMouseCursor();

    virtual void render(EGameState curState) { ; }

    virtual void postTick(GameStateManagerData& gameStateManagerData, MiniGameStateManager& miniGameStateManager) { ; }

    virtual void takeMenuAction(MiniGameStateManager& miniGameStateManager);

    virtual AudioDetails getAudioDetails() = 0;

};

class GameStatePlay : public GameState
{
public:
    WorldData& mWorldData;
    CollisionManager& mCollisionManager;
    SlashManager& mSlashManager;

    GameStatePlay(GameStateData& gameStateData, KeyboardData& keyboardData, WorldData& worldData,
        MenuManager& menuManager, MenuDataController& menuController, CollisionManager& collisionManager, SlashManager& slashManager);

    ~GameStatePlay() { ; }

    void tick(GameStateManagerData& gameStateManagerData, MiniGameStateManager& miniGameStateManager) override;

    void useInput(GameStateManagerData& gameStateManagerData) override;

    void render(EGameState curState) override;

    void takeMenuAction(MiniGameStateManager& miniGameStateManager) override { ; }

    AudioDetails getAudioDetails() override;
};

class GameStatePlayMiniGame : public GameState
{
public:
    MiniGameStateManager& mMiniGameStateManager;

    GameStatePlayMiniGame(GameStateData& gameStateData, KeyboardData& keyboardData,
        MiniGameStateManager& miniGameStateManager, MenuManager& menuManager, MenuDataController& menuController, ScreenObject& screen);

    ~GameStatePlayMiniGame() { ; }

    void setUp();

    void tick(GameStateManagerData& gameStateManagerData, MiniGameStateManager& miniGameStateManager) override;

    void useInput(GameStateManagerData& gameStateManagerData) override;

    void useMouseCursor() override;

    void render(EGameState curState) override;

    AudioDetails getAudioDetails() override;

private:
    int mTicks = 0;
};

class GameStateMenu : public GameState
{
public:
    GameStateMenu(GameStateData& gameStateData, KeyboardData& keyboardData,
        MenuManager& menuManager, MenuDataController& menuController, WorldData& worldData);

    ~GameStateMenu() { ; }

    void tick(GameStateManagerData& gameStateManagerData, MiniGameStateManager& miniGameStateManager) override;

    void render(EGameState curState) override;

    AudioDetails getAudioDetails() override;
};