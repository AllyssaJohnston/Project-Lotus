#pragma once
#include <vector>
#include <queue>
#include "Attack/combatAttack.h"
#include "combatHelpers.h"
#include "Character/combatCharacterPresets.h"
#include "Character/combatCharacterHelpers.h"
#include "Tile/tile.h"
#include "Tile/tileHelpers.h"

class CombatMovementManager
{
private:
    std::vector<Action>             mvActions{};
    std::vector<Action*>            mvpAttacks{};     // actions with attack type
    std::vector<Action*>            mvpSupports{};    // actions wtih support type
    int                             mNumActions{ 0 };
    std::vector<EActionBehavior>    mvOrgAttackBehaviors{};
    std::deque<EActionBehavior>     mvAttackBehaviors{};
    EExplorationBehavior            mExplorationBehavior{ EExplorationBehavior_INVALID };
    EDirection                      mCurExplorationDirection{   EDirection_UP };
    EDirection                      mLastExplorationDirection{  EDirection_INVALID };
    Tile& mStartingTile;
    Tile* mpCurTile = nullptr;

    CombatMovementManagerSnapshot mCurSnapshot = CombatMovementManagerSnapshot();

public:
    Hitbox mHitbox;

    const Pattern                   mMovePattern;
    const Pattern                   mVisionPattern;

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

    EActionBehavior getLastActionBehavior() const;

    EActionBehavior getCurActionBehavior() const;

    EExplorationBehavior getCurExplorationBehavior() const;

    EDirection getLastExplorationDirection() const;

    EDirection getCurExplorationDirection() const;

    void setCurExplorationDirection(EDirection direction);

    void cycleActionBehavior();

    int getNumActionBehaviors() const;

    void resetSnapshot();

    CombatMovementManagerSnapshot getSnapshot() const;

    void revertToState(const CombatMovementManagerSnapshot& prev);

    bool operator==(const CombatMovementManager& other) const;

    bool operator!=(const CombatMovementManager& other) const;
};