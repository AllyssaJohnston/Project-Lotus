#include "combatMovementManager.h"

CombatMovementManager::CombatMovementManager(Tile& startingTile, const CombatCharacterPreset& preset) : 
        mMovePattern(preset.mMovePattern), mVisionPattern(Pattern(ECombatActionGridPattern_CIRCLE, preset.mVisionRadius, 0)), mStartingTile(startingTile), mpCurTile(&startingTile), mvActions(preset.mvActions), mvOrgAttackBehaviors(preset.mvActionBehaviors)
{ 
    mNumActions = (int)mvActions.size();
    for (const EActionBehavior& behavior : preset.mvActionBehaviors)
    {
        mvAttackBehaviors.push_back(behavior);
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
    mExplorationBehavior = preset.mExplorationBehavior;
}

CombatMovementManager::~CombatMovementManager()
{
    mpCurTile = nullptr; 
    mvpAttacks.clear();
    mvpSupports.clear();
}

void CombatMovementManager::CombatMovementManager::postTick()
{
    for (Action& action : mvActions)
    {
        action.postTick();
    }
}

void CombatMovementManager::resetStats()
{
    setCurTile(&mStartingTile);
    for (Action& action : mvActions)
    {
        action.resetStats();
    }
    mvAttackBehaviors.clear();
    for (const EActionBehavior& behavior : mvOrgAttackBehaviors)
    {
        mvAttackBehaviors.push_back(behavior);
    }
    resetSnapshot();
}

void CombatMovementManager::setCurTile(Tile* pTileInput)  
{ 
    mpCurTile = pTileInput;
    mCurSnapshot.mpCurTile = mpCurTile;
    mCurSnapshot.mMovedTiles = true;
    mHitbox.setCenter(mpCurTile->mHitbox.getCenter());
    mHitbox.setTopLeftY(mpCurTile->mHitbox.getBottomRight().getY() - mHitbox.getHeight());
}

Tile* CombatMovementManager::getCurTile() const { return mpCurTile; }

std::vector<Action>& CombatMovementManager::getActions() { return mvActions; }

Action& CombatMovementManager::getActionRef(const int index) { return mvActions[index]; }

Action CombatMovementManager::getActionCopy(const int index) const { return mvActions[index]; }

std::vector<Action*>& CombatMovementManager::getAttacks() { return mvpAttacks; }

std::vector<Action*>& CombatMovementManager::getSupports() { return mvpSupports; }

int CombatMovementManager::getNumActions() const { return mNumActions; }

EActionBehavior CombatMovementManager::getLastActionBehavior() const { return mvAttackBehaviors.empty() ? EActionBehavior_INVALID : mvAttackBehaviors.back(); }

EActionBehavior CombatMovementManager::getCurActionBehavior() const { return mvAttackBehaviors.empty() ? EActionBehavior_INVALID : mvAttackBehaviors.front(); }

EExplorationBehavior CombatMovementManager::getCurExplorationBehavior() const { return mExplorationBehavior; }

EDirection CombatMovementManager::getLastExplorationDirection() const { return mLastExplorationDirection; }

EDirection CombatMovementManager::getCurExplorationDirection() const { return mCurExplorationDirection; }

void CombatMovementManager::setCurExplorationDirection(EDirection direction)
{ 
    if (mCurExplorationDirection != direction)
    {
        mLastExplorationDirection = mCurExplorationDirection;
        mCurExplorationDirection = direction;
    }
}

void CombatMovementManager::cycleActionBehavior() 
{
    EActionBehavior& curBehavior = mvAttackBehaviors.front();
    mvAttackBehaviors.pop_front();
    mvAttackBehaviors.push_back(curBehavior);
    mCurSnapshot.mTickedActionBehaviors = true;
}

int CombatMovementManager::getNumActionBehaviors() const { return (int)mvAttackBehaviors.size(); }

void CombatMovementManager::resetSnapshot() 
{ 
    mCurSnapshot = CombatMovementManagerSnapshot(); 
    mCurSnapshot.mpCurTile = mpCurTile;
    for (Action& action : mvActions)
    {
        action.resetSnapshot();
    }
    mCurSnapshot.mLastExplorationDirection = mLastExplorationDirection;
    mCurSnapshot.mCurExplorationDirection = mCurExplorationDirection;
}

CombatMovementManagerSnapshot CombatMovementManager::getSnapshot() const { return mCurSnapshot; }


void CombatMovementManager::revertToState(const CombatMovementManagerSnapshot& prev)
{
    setCurTile(prev.mpCurTile);
    if (mvAttackBehaviors.size() > 0 && prev.mTickedActionBehaviors)
    {
        EActionBehavior& curBehavior = mvAttackBehaviors.back();
        mvAttackBehaviors.pop_back();
        mvAttackBehaviors.push_front(curBehavior);
    }
    mLastExplorationDirection = prev.mLastExplorationDirection;
    mCurExplorationDirection = prev.mCurExplorationDirection;
    resetSnapshot();
}


bool CombatMovementManager::operator==(const CombatMovementManager& other) const { return mvActions == other.mvActions && mvAttackBehaviors == other.mvAttackBehaviors && mpCurTile == other.mpCurTile && mCurSnapshot == other.mCurSnapshot; }

bool CombatMovementManager::operator!=(const CombatMovementManager& other) const { return !(*this == other); }