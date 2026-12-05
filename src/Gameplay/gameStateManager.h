#pragma once
#include <SDL3/SDL.h>
#include "gameState.h"
#include "gameStateHelpers.h"
#include "helpers.h"
#include "miniGameWorldData.h"
#include "miniGameLevel.h"
#include "MiniGameState/miniGameState.h"
#include "miniGameStateManager.h"
#include "worldData.h"
#include "collisionManager.h"
#include "settingsManager.h"
#include "slashManager.h"
#include "screen.h"
#include "menuManager.h"


class GameStateManager
{
public: 

    GameStateData               mGameStateData;
	std::vector <GameState*>    mvpStates;
	GameState*				    mpCurState;
    GameStateManagerData        mData;
    MiniGameStateManager&       mMiniGameStateManager;

private:
    WorldData& mWorldData;
    AudioManager& mAudioManager;
    SoundHandle mCurBackgroundMusicHandle;

public:

    GameStateManager(LevelManager& levelManager, KeyboardData& keyboardData, WorldData& worldData, MenuManager& menuManager, MenuDataController& menuController,
                    CollisionManager& collisionManager, SlashManager& slashManager, AudioManager& audioManager, MiniGameStateManager& miniGameStateManager);

    ~GameStateManager();

    void preTick();

	void tick();

	void updateCurState(EGameState newStateEnum);

    void updateCurLevel();

    void postTick();

private:
    GameState* getState(EGameState stateEnum);

    void switchToMiniGame();

    void syncBackgroundMusic(EGameState oldGameState, EGameState nextGameState, bool forceReset);
};