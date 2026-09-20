#include "combatMovementManager.h"

CombatMovementManager::CombatMovementManager(Tile& startingTile, const CombatCharacterPreset& preset) : 
        mMovePattern(preset.mMovePattern), mStartingTile(startingTile), mpCurTile(&startingTile), mvActions(preset.mvActions), mvOrgAttackBehaviors(preset.mvActionBehaviors)
{ 
    for (const EActionBehavior& behavior : preset.mvActionBehaviors)
    {
        mvAttackBehaviors.push(behavior);
    }

    for (Action& action : mvActions)
    {
        switch (action.mCategory)
        {
        case ECombatActionCategoryType_ATTACK:
            mvpAttacks.push_back(&action);
            break;
        case ECombatActionCategoryType_SUPPORT:
            mvpSupports.push_back(&action);
            break;
        default:
            SDL_assert(false);
        }
    }
}

CombatMovementManager::~CombatMovementManager()
{
    mpCurTile       = nullptr;
}

void CombatMovementManager::CombatMovementManager::postTick()
{
    for (Action& attack : mvActions)
    {
        attack.postTick();
    }
}

void CombatMovementManager::resetStats()
{
    setCurTile(&mStartingTile);
    for (Action& attack : mvActions)
    {
        attack.mCurCooldown = 0;
    }
    while (!mvAttackBehaviors.empty())
    {
        mvAttackBehaviors.pop();
    }
    for (const EActionBehavior& behavior : mvOrgAttackBehaviors)
    {
        mvAttackBehaviors.push(behavior);
    }
}

void CombatMovementManager::setCurTile(Tile* pTileInput)  
{ 
    mpCurTile = pTileInput; 
    mHitbox.setCenter(mpCurTile->mHitbox.getCenter());
    mHitbox.setTopLeftY(mpCurTile->mHitbox.getBottomRight().getY() - mHitbox.getHeight());
}

std::vector<Action>& CombatMovementManager::getActions() { return mvActions; }

Action& CombatMovementManager::getActionRef(const int index) { return mvActions[index]; }

Action CombatMovementManager::getActionCopy(const int index) const { return mvActions[index]; }

std::vector<Action*>& CombatMovementManager::getAttacks() { return mvpAttacks; }

std::vector<Action*>& CombatMovementManager::getSupports() { return mvpSupports; }

Tile* CombatMovementManager::getCurTile() const { return mpCurTile; }

Pattern CombatMovementManager::getMovePattern() const { return mMovePattern; }

EActionBehavior CombatMovementManager::getCurActionBehavior() const { return mvAttackBehaviors.empty() ? EActionBehavior_INVALID : mvAttackBehaviors.front(); }

EActionBehavior CombatMovementManager::cycleActionBehavior() 
{
    EActionBehavior& curBehavior = mvAttackBehaviors.front();
    mvAttackBehaviors.pop();
    mvAttackBehaviors.push(curBehavior);
    return curBehavior;
}

int CombatMovementManager::getNumActionBehaviors() const { return (int)mvAttackBehaviors.size(); }

void CombatMovementManager::revertToState(const CombatMovementManager& prev)
{
    setCurTile(prev.getCurTile());
    mvAttackBehaviors = prev.mvAttackBehaviors;
    for (int attackCount = 0; attackCount < (int)mvActions.size(); attackCount++)
    {
        mvActions[attackCount].revertToState(prev.getActionCopy(attackCount));
    }
}