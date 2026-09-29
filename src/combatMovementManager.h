#pragma once
#include <vector>
#include <queue>
#include "combatAttack.h"
#include "combatHelpers.h"
#include "combatCharacterPresets.h"
#include "combatCharacterHelpers.h"
#include "tile.h"
#include "tileHelpers.h"

class CombatMovementManager
{
private:
    std::vector<Action>             mvActions;
    std::vector<Action*>            mvpAttacks;     // actions with attack type
    std::vector<Action*>            mvpSupports;    // actions wtih support type
    int                             mNumActions;
    std::vector<EActionBehavior>    mvOrgAttackBehaviors;
    std::deque<EActionBehavior>     mvAttackBehaviors;
    const Pattern                         mMovePattern;
    const Pattern                         mVisionPattern;

    Tile& mStartingTile;
    Tile* mpCurTile;

    CombatMovementManagerSnapshot mCurSnapshot;

public:
    Hitbox mHitbox;

    CombatMovementManager(Tile& startingTile, const CombatCharacterPreset& preset);

    ~CombatMovementManager();

    void postTick();

    void resetStats();

    void setCurTile(Tile* pTileInput);

    std::vector<Action>& getActions();

    Action& getActionRef(const int index);

    Action getActionCopy(const int index) const;

    std::vector<Action*>& getAttacks();

    std::vector<Action*>& getSupports();

    int getNumActions() const;

    Tile* getCurTile() const;

    Pattern getMovePattern() const;

    Pattern getVisionPattern() const;

    EActionBehavior getLastActionBehavior() const;

    EActionBehavior getCurActionBehavior() const;

    void cycleActionBehavior();

    int getNumActionBehaviors() const;

    void resetSnapshot();

    CombatMovementManagerSnapshot getSnapshot() const;

    void revertToState(const CombatMovementManagerSnapshot& prev);

    bool operator==(const CombatMovementManager& other) const;

    bool operator!=(const CombatMovementManager& other) const;
};