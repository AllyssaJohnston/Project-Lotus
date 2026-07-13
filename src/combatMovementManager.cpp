#include "combatMovementManager.h"

CombatMovementManager::CombatMovementManager(Tile& startingTile, const CombatCharacterPreset& preset) : mType(preset.mMoveType), 
        mNum(preset.mMoveNum), mOut(preset.mMoveOut), mStartingTile(startingTile), mpCurTile(&startingTile), mvAttacks(preset.mvAttacks), mvOrgAttackBehaviors(preset.mvAttackBehaviors)
{ 
    for (const EAttackBehavior& behavior : preset.mvAttackBehaviors)
    {
        mvAttackBehaviors.push(behavior);
    }
}

CombatMovementManager::~CombatMovementManager()
{
    mpCurTile       = nullptr;
}

void CombatMovementManager::CombatMovementManager::postTick()
{
    for (Attack& attack : mvAttacks)
    {
        attack.postTick();
    }
}

void CombatMovementManager::resetStats()
{
    setCurTile(&mStartingTile);
    for (Attack& attack : mvAttacks)
    {
        attack.mCurCooldown = 0;
    }
    while (!mvAttackBehaviors.empty())
    {
        mvAttackBehaviors.pop();
    }
    for (const EAttackBehavior& behavior : mvOrgAttackBehaviors)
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

std::vector<TileCoords> CombatMovementManager::getMoveTileCoords() const { return mvTileCoords; }

void CombatMovementManager::setMoveTiles() { mvTileCoords = returnTileCoords(*mpCurTile, mType, mNum, mOut, EDirection_ALL); }

bool CombatMovementManager::isTileInMoveRange(const Tile& givenTile) const
{
    for (const TileCoords& curTileCoord : mvTileCoords)
    {
        if (givenTile.mRow == curTileCoord.mRow and givenTile.mCol == curTileCoord.mCol)
        {
            return true;
        }
    }
    return false;
}

std::vector<Attack>& CombatMovementManager::getAttacks() { return mvAttacks; }

Attack CombatMovementManager::getAttackCopy(int index) const { return mvAttacks[index]; }

Tile* CombatMovementManager::getCurTile() const { return mpCurTile; }

ECombatActionGridPattern CombatMovementManager::getMoveType() const { return mType; }

int CombatMovementManager::getMoveNum() const { return mNum; }

int CombatMovementManager::getMoveOut() const { return mOut; }

EAttackBehavior CombatMovementManager::getCurAttackBehavior() const { return mvAttackBehaviors.empty() ? EAttackBehavior_INVALID : mvAttackBehaviors.front(); }

EAttackBehavior CombatMovementManager::cycleAttackBehavior() 
{
    EAttackBehavior& curBehavior = mvAttackBehaviors.front();
    mvAttackBehaviors.pop();
    mvAttackBehaviors.push(curBehavior);
    return curBehavior;
}

int CombatMovementManager::getNumAttackBehaviors() const { return (int)mvAttackBehaviors.size(); }

void CombatMovementManager::revertToState(const CombatMovementManager& prev)
{
    setCurTile(prev.getCurTile());
    setMoveTiles();
    mvAttackBehaviors = prev.mvAttackBehaviors;
    for (int attackCount = 0; attackCount < getAttacks().size(); attackCount++)
    {
        getAttacks()[attackCount].revertToState(prev.getAttackCopy(attackCount));
    }
}