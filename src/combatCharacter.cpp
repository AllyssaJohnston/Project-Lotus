#include "combatCharacter.h"

CombatCharacter::CombatCharacter(Tile& curTile, const CombatCharacterPreset& preset) : mCombatMovementManager(CombatMovementManager(curTile, preset))
{
    mName = preset.mName;
    mType = preset.mType;
    mSpecies = preset.mSpecies;

    mStandardAttackDamage       = preset.mAttackDamage;
    mStandardHealthCapacity     = preset.mHealthCapacity;
    mCurHealth                  = preset.mHealthCapacity;
    mHealAmount                 = preset.mHealAmount;
    mStandardDefenseCapacity    = preset.mDefenseCapacity;

    mModelFileName = preset.mModelFileName;
    mIconFileName = preset.mIconFileName;

    mModel.setupImageObject(mModelFileName, preset.mMaxWidth, preset.mMaxHeight, EHowToDetermineWidthHeight_GET_BEST_IMAGE_RATIO);
    mCombatMovementManager.mHitbox = Hitbox(curTile.mHitbox.getCenter().getX() - mModel.mIdealImageWidth / 2, curTile.mHitbox.getCenter().getX() + mModel.mIdealImageWidth / 2, curTile.mHitbox.getBottomRight().getY() - mModel.mIdealImageHeight, curTile.mHitbox.getBottomRight().getY());
}

void CombatCharacter::start() { mStarted = true; }

void CombatCharacter::preTick()
{
    if (mAmAlive)
    {
        mCombatMovementManager.setMoveTiles();
    }
}

void CombatCharacter::postTick()
{
    if (mAmAlive)
    {
        mCombatMovementManager.setMoveTiles();
        mCombatMovementManager.postTick();
        mTurnsToPass = std::max(0, mTurnsToPass - 1);
        

        // take damage from health modifiers
        takeDamage(getCurHealthModifier());
        updateAmAlive();

        // update all of the modifiers, removing them if neccessary
        updateModifiers(mvHealthModifiers);
        updateModifiers(mvAttackDamageModifiers);
        updateModifiers(mvHealthCapacityModifiers);
        updateModifiers(mvDefenseCapacityModifiers);
    }
}

void CombatCharacter::postTickRound()
{
    if (mAmAlive)
    {
        rage(mWasAttackedInTurn ? 1 : 0);
        mWasAttackedInTurn = false;
    }
}

void CombatCharacter::resetStats()
{
    mWasAttackedInTurn = false;
    mStarted        = false;
    mAmAlive        = true;
    mCurRage        = mStartingRage;
    mEnraged        = false;;
    mCurHealth      = mStandardHealthCapacity;
    mCurDefense     = 0;
    mTurnsToPass    = 0;
    mvAttackDamageModifiers.clear();
    mvHealthModifiers.clear();
    mvHealthCapacityModifiers.clear();
    mvDefenseCapacityModifiers.clear();
    mCombatMovementManager.resetStats();
}


bool CombatCharacter::isStarted() const { return mStarted;  }

bool CombatCharacter::isAlive() const { return mAmAlive; }

void CombatCharacter::updateAmAlive() 
{ 
    mAmAlive = mCurHealth > 0; 
    if (!mAmAlive)
    {
        mTurnsToPass = 0;
        mCurHealth = 0;
    }
}


int CombatCharacter::getCurDamage() const
{ 
    if (mvAttackDamageModifiers.size() == 0)
    {
        return mStandardAttackDamage;
    }
    float damage = 0.0f;
    for (const std::pair<float, int>& modifier : mvAttackDamageModifiers)
    {
        damage += mStandardAttackDamage * modifier.first;
    }
    return (int)damage;
}

int CombatCharacter::getBaseDamage() const { return mStandardAttackDamage; }

void CombatCharacter::addDamageModifier(const float multiplier, const int numTurns) 
{ 
    if (numTurns == INT_MAX)
    {
        mStandardAttackDamage = (int)(mStandardAttackDamage * multiplier);
    }
    else
    {
        mvAttackDamageModifiers.push_back(std::pair<float, int>(multiplier, numTurns));
    }
}

void CombatCharacter::takeDamage(const int damageToTake)
{
    // take away defense, then health if needed.
    // don't let defense go below 0
    int defenseChange = (mCurDefense - damageToTake >= 0) ? damageToTake : mCurDefense;
    mCurDefense -= defenseChange;

    mCurHealth -= damageToTake - defenseChange;

    updateAmAlive();

    if (damageToTake > 0)
    {
        mWasAttackedInTurn = true;
    }
}

std::vector<std::pair<float, int>> CombatCharacter::getDamageModifiers() const { return mvAttackDamageModifiers; }


int CombatCharacter::getCurHealth() const { return mCurHealth; }

int CombatCharacter::getCurHealthModifier() const 
{
    if (mvHealthModifiers.size() == 0)
    {
        return 0;
    }
    int healthLoss = 0;
    for (const std::pair<int, int>& modifier : mvHealthModifiers)
    {
        healthLoss += modifier.first;
    }
    return healthLoss;
}

void CombatCharacter::addHealthModifier(const int amount, const int numTurns) { mvHealthModifiers.push_back(std::pair<int, int>(amount, numTurns)); }

std::vector<std::pair<int, int>> CombatCharacter::getHealthModifiers() const { return mvHealthModifiers; }


int CombatCharacter::getCurHealthCapacity() const 
{
    if (mvHealthCapacityModifiers.size() == 0)
    {
        return mStandardHealthCapacity;
    }
    float healthCapacity = 0.0f;
    for (const std::pair<float, int>& modifier : mvHealthCapacityModifiers)
    {
        healthCapacity += mStandardHealthCapacity * modifier.first;
    }
    return (int)healthCapacity;
}

int CombatCharacter::getBaseHealthCapacity() const { return mStandardHealthCapacity; }

bool CombatCharacter::returnIsLowHealth() const { return ((mCurHealth / getCurHealthCapacity()) * 100 <= 10); }

float CombatCharacter::getHealthRatio() const { return (float)mCurHealth / (float)getCurHealthCapacity(); }

void CombatCharacter::addHealthCapacityModifier(const float multiplier, const int numTurns) 
{ 
    if (numTurns == INT_MAX)
    {
        mStandardHealthCapacity = (int)(mStandardHealthCapacity * multiplier);
    }
    else
    {
        mvHealthCapacityModifiers.push_back(std::pair<float, int>(multiplier, numTurns));
    }
}

std::vector<std::pair<float, int>> CombatCharacter::getHealthCapacityModifiers() const { return mvHealthCapacityModifiers; }


void CombatCharacter::heal(const int amount)
{
    mCurHealth += amount;
    mCurHealth = std::min(mCurHealth, getCurHealthCapacity());
}

void CombatCharacter::fullHeal() { mCurHealth = getCurHealthCapacity(); }

int CombatCharacter::getHealAmount() const { return mHealAmount; }


void CombatCharacter::rage(const int amount)
{
    if (mEnraged)
    {
        mCurRage = mRageCapacity;
    }
    else
    {
        mCurRage += amount;
        mCurRage = std::max(0, std::min(mCurRage, mRageCapacity));
    }
    mEnraged = mEnraged || (mCurRage == mRageCapacity);
}

int CombatCharacter::getCurRage() const { return mCurRage; }

int CombatCharacter::getCurRageCapacity() const { return mRageCapacity; }

bool CombatCharacter::getIsEnraged() const { return mEnraged; }

float CombatCharacter::getRageRatio() const { return (float)mCurRage / (float)getCurRageCapacity(); }


int CombatCharacter::getCurDefense() const { return mCurDefense; }

int CombatCharacter::getCurDefenseCapacity() const
{
    if (mvDefenseCapacityModifiers.size() == 0)
    {
        return mStandardDefenseCapacity;
    }
    float defenseCapacity = 0.0f;
    for (const std::pair<float, int>& modifier : mvDefenseCapacityModifiers)
    {
        defenseCapacity += mStandardDefenseCapacity * modifier.first;
    }
    return (int)defenseCapacity;
}

int CombatCharacter::getBaseDefenseCapacity() const { return mStandardDefenseCapacity; }

float CombatCharacter::getDefenseRatio() const { return (float)mCurDefense / (float)getCurDefenseCapacity(); }

// defend up to max defense
void CombatCharacter::defend() { mCurDefense = getCurDefenseCapacity(); }

void CombatCharacter::addDefenseCapacityModifier(const float multiplier, const int numTurns) 
{
    if (numTurns == INT_MAX)
    {
        mStandardDefenseCapacity = (int)(mStandardDefenseCapacity * multiplier);
    }
    else
    {
        mvDefenseCapacityModifiers.push_back(std::pair<float, int>(multiplier, numTurns));
    }
}

std::vector<std::pair<float, int>> CombatCharacter::getDefenseCapacityModifiers() const { return mvDefenseCapacityModifiers; }


int CombatCharacter::getStuns() const { return mTurnsToPass; }

void CombatCharacter::stun(const int numTurnsStunned) 
{ 
    mTurnsToPass += numTurnsStunned; 
    mTurnsToPass = std::min(mTurnsToPass, mMaxTurnsToPass);
}

void CombatCharacter::revertToState(CombatCharacter& prevState)
{
    mStarted                    = prevState.mStarted;
    mAmAlive                    = prevState.mAmAlive;

    mStandardAttackDamage       = prevState.mStandardAttackDamage;
    mvAttackDamageModifiers     = prevState.mvAttackDamageModifiers;

    mHealAmount                 = prevState.mHealAmount;

    mCurHealth                  = prevState.mCurHealth;
    mvHealthModifiers           = prevState.mvHealthModifiers;

    mStandardHealthCapacity     = prevState.mStandardHealthCapacity;
    mvHealthCapacityModifiers   = prevState.mvHealthCapacityModifiers;

    mCurRage                    = prevState.mCurRage;
    mEnraged                    = prevState.mEnraged;

    mCurDefense                 = prevState.mCurDefense;
    mStandardDefenseCapacity    = prevState.mStandardDefenseCapacity;
    mvDefenseCapacityModifiers  = prevState.mvDefenseCapacityModifiers;

    mTurnsToPass                = prevState.mTurnsToPass;

    mWasAttackedInTurn          = prevState.mWasAttackedInTurn;

    mCombatMovementManager.setCurTile(prevState.mCombatMovementManager.getCurTile());
    mCombatMovementManager.setMoveTiles();
    for (int attackCount = 0; attackCount < mCombatMovementManager.getAttacks().size(); attackCount++)
    {
        mCombatMovementManager.getAttacks()[attackCount].mCurCooldown = prevState.mCombatMovementManager.getAttacks()[attackCount].mCurCooldown;
    }
}


void CombatCharacter::updateModifiers(std::vector<std::pair<float, int>>& modifierlist)
{
    for (int i = (int)modifierlist.size() - 1; i > -1; i--)
    {
        std::pair<float, int>& modifier = modifierlist[i];
        modifier.second -= 1;
        if (modifier.second < 0)
        {
            modifierlist.erase(modifierlist.begin() + i); // remove the modifier
        }
    }
}

void CombatCharacter::updateModifiers(std::vector<std::pair<int, int>>& modifierlist)
{
    for (int i = (int)modifierlist.size() - 1; i > -1; i--)
    {
        std::pair<int, int>& modifier = modifierlist[i];
        modifier.second -= 1;
        if (modifier.second < 0)
        {
            modifierlist.erase(modifierlist.begin() + i); // remove the modifier
        }
    }
}



bool SortCharacterByTileRow::operator()(const CombatCharacter* const pChar1, const CombatCharacter* const pChar2) const { return pChar2->mCombatMovementManager.getCurTile()->mRow > pChar1->mCombatMovementManager.getCurTile()->mRow; }