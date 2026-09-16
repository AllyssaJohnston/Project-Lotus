#include "combatMovementManager.h"

CombatMovementManager::CombatMovementManager(Tile& startingTile, const CombatCharacterPreset& preset) : mType(preset.mMoveType), 
        mNum(preset.mMoveNum), mOut(preset.mMoveOut), mStartingTile(startingTile), mpCurTile(&startingTile), mvActions(preset.mvActions), mvOrgAttackBehaviors(preset.mvActionBehaviors)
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
    setMoveTileCoords();
    setActionTileCoords();
}

std::vector<TileCoords> CombatMovementManager::getMoveTileCoords() const { return mvMoveTileCoords; }

void CombatMovementManager::setMoveTileCoords() { mvMoveTileCoords = returnTileCoords(*mpCurTile, mType, mNum, mOut, EDirection_ALL); }

void CombatMovementManager::setActionTileCoords()
{
    for (Action& action : mvActions)
    {
        if (action.mPatternType == ECombatActionGridPattern_WHOLE_GRID)
        {
            mvActionTileCoords[&action] = std::vector<TileCoords>();
            continue;
        }
        mvActionTileCoords[&action] = returnTileCoords(*mpCurTile, action.mPatternType, action.mNum, action.mOut, EDirection_ALL);
    }
}

bool CombatMovementManager::isTileInMoveRange(const Tile& givenTile) const
{
    for (const TileCoords& curTileCoord : mvMoveTileCoords)
    {
        if (givenTile.mRow == curTileCoord.mRow and givenTile.mCol == curTileCoord.mCol)
        {
            return true;
        }
    }
    return false;
}

std::vector<Action>& CombatMovementManager::getActions() { return mvActions; }

Action& CombatMovementManager::getActionRef(int index) { return mvActions[index]; }

Action CombatMovementManager::getActionCopy(int index) const { return mvActions[index]; }

std::vector<Action*>& CombatMovementManager::getAttacks() { return mvpAttacks; }

std::vector<Action*>& CombatMovementManager::getSupports() { return mvpSupports; }

Tile* CombatMovementManager::getCurTile() const { return mpCurTile; }

ECombatActionGridPattern CombatMovementManager::getMoveType() const { return mType; }

int CombatMovementManager::getMoveNum() const { return mNum; }

int CombatMovementManager::getMoveOut() const { return mOut; }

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
    setMoveTileCoords();
    setActionTileCoords();
    mvAttackBehaviors = prev.mvAttackBehaviors;
    for (int attackCount = 0; attackCount < (int)mvActions.size(); attackCount++)
    {
        mvActions[attackCount].revertToState(prev.getActionCopy(attackCount));
    }
}