#pragma once
#include <vector>
#include <queue>
#include "combatAttack.h"
#include "combatHelpers.h"
#include "combatCharacterPresets.h"
#include "tileCoords.h"
#include "tile.h"
#include "tileHelpers.h"

class CombatMovementManager
{
private:
    std::vector<Attack>         mvAttacks; // attack, attack cooldown pair
    std::vector<EAttackBehavior> mvOrgAttackBehaviors;
    std::queue<EAttackBehavior> mvAttackBehaviors;
    ECombatActionGridPattern    mType = ECombatActionGridPattern_INVALID;
    int                         mNum;
    int                         mOut;
    std::vector <TileCoords>    mvTileCoords;

    Tile& mStartingTile;
    Tile* mpCurTile;

public:
    Hitbox mHitbox;

    CombatMovementManager(Tile& startingTile, const CombatCharacterPreset& preset);

    ~CombatMovementManager();

    void postTick();

    void resetStats();

    void setCurTile(Tile* pTileInput);

    void setMoveTiles();

    std::vector<TileCoords> getMoveTileCoords() const;

    bool isTileInMoveRange(const Tile& givenTile) const;

    std::vector<Attack>& getAttacks();

    Attack getAttackCopy(int index) const;

    Tile* getCurTile() const;

    ECombatActionGridPattern getMoveType() const;

    int getMoveNum() const;

    int getMoveOut() const;

    EAttackBehavior getCurAttackBehavior() const;

    EAttackBehavior cycleAttackBehavior();

    int getNumAttackBehaviors() const;

    void revertToState(const CombatMovementManager& prev);
};