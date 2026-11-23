#include "Character/combatCharacter.h"
#include "miniGameWorldData.h"

class DerageManager
{
public:
    const MiniGameWorldData& mWorldData;

    DerageManager(const MiniGameWorldData& worldData);

    bool shouldDerage(const CombatCharacter& character);

private:
    const float mEnemiesClose = 3.0f;
    const float mPlayersClose = 2.0f;

    bool didPlayerAttack(const CombatCharacter& character);

    bool canSeeEnemy(const CombatCharacter& character);

    bool closeToEnemy(const CombatCharacter& character);

    bool playersInVisionRange(const CombatCharacter& character);

    bool canMoveAwayFromPlayers(const CombatCharacter& character);

    bool shouldDeragePackTacticsCharacter(const CombatCharacter& character);

    bool arePlayersClose(const CombatCharacter& character);
};