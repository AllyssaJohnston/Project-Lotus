#include "combatMovementManager.h"

CombatMovementManager::CombatMovementManager(Tile& startingTile, const CombatCharacterPreset& preset) : mType(preset.mMoveType), 
        mNum(preset.mMoveNum), mOut(preset.mMoveOut), mStartingTile(startingTile), mpCurTile(&startingTile), mvAttacks(preset.mvAttacks) { ; }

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

Tile* CombatMovementManager::getCurTile() const { return mpCurTile; }

ECombatActionGridPattern CombatMovementManager::getMoveType() const { return mType; }

int CombatMovementManager::getMoveNum() const { return mNum; }

int CombatMovementManager::getMoveOut() const { return mOut; }