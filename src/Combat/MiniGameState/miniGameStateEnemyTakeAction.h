#include "miniGameState.h"
#include "enemyActionManager.h"

struct MiniGameEnemyTakeAction : public MiniGameState
{
    MiniGameEnemyTakeAction(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager);

    void tick() override;

    void postTick();

private:
    EnemyActionManager mEnemyActionManager;

    void performAction();

    void performAttack();
};