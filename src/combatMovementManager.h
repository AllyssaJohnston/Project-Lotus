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
    std::vector<Action>             mvActions;
    std::vector<Action*>            mvpAttacks;     // actions with attack type
    std::vector<Action*>            mvpSupports;    // actions wtih support type
    std::vector<EActionBehavior>    mvOrgAttackBehaviors;
    std::queue<EActionBehavior>     mvAttackBehaviors;
    ECombatActionGridPattern        mType = ECombatActionGridPattern_INVALID;
    int                             mNum; // number of tiles in attack range
    int                             mOut; // gap of tiles, from character, attack range starts

    std::vector <TileCoords>        mvMoveTileCoords;
    std::map<Action*, std::vector<TileCoords>> mvActionTileCoords;

    Tile& mStartingTile;
    Tile* mpCurTile;

public:
    Hitbox mHitbox;

    CombatMovementManager(Tile& startingTile, const CombatCharacterPreset& preset);

    ~CombatMovementManager();

    void postTick();

    void resetStats();

    void setCurTile(Tile* pTileInput);

    void setMoveTileCoords();

    void setActionTileCoords();

    std::vector<TileCoords> getMoveTileCoords() const;

    bool isTileInMoveRange(const Tile& givenTile) const;

    std::vector<Action>& getActions();

    Action& getActionRef(int index);

    Action getActionCopy(int index) const;

    std::vector<Action*>& getAttacks();

    std::vector<Action*>& getSupports();

    Tile* getCurTile() const;

    ECombatActionGridPattern getMoveType() const;

    int getMoveNum() const;

    int getMoveOut() const;

    EActionBehavior getCurActionBehavior() const;

    EActionBehavior cycleActionBehavior();

    int getNumActionBehaviors() const;

    void revertToState(const CombatMovementManager& prev);
};