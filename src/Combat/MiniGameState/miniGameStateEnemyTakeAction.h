#include "miniGameState.h"

struct MiniGameEnemyTakeAction : public MiniGameState
{
    MiniGameEnemyTakeAction(KeyboardData& keyboardData, MiniGameStateData& data, MiniGameWorldData& worldData, MouseObjects& mouseObjects, LevelManager& levelManager);

    void tick() override;

    void postTick();

private:
    void planAction();

    void planUltraAggressiveAction();

    void planUltraDefensiveAction();

    void planAggressiveAction();

    void planDefensiveAction();

    void planSupportiveAction();

    bool shouldAction(const std::vector<Action*>& actions, float damageMultipler, float goodEffectsMultipler, float badEffectsMultipler);

    bool shouldAttack();

    bool shouldSupport();

    bool shouldDefend();

    bool shouldHeal();



    void performAction();

    void performAttack();
};