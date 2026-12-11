#include "combatCharacter.h"

CombatCharacter::CombatCharacter(Tile& curTile, const CombatCharacterPreset& preset) : mCombatMovementManager(CombatMovementManager(curTile, preset)), mName(preset.mName), mType(preset.mType), mSpecies(preset.mSpecies),
        mModelFileName(preset.mModelFileName), mIconFileName(preset.mIconFileName)
{
    mOrgStandardAttackDamage    = preset.mAttackDamage;
    mStandardAttackDamage       = preset.mAttackDamage;
    mStandardHealthCapacity     = preset.mHealthCapacity;
    mCurHealth                  = preset.mHealthCapacity;
    mHealAmount                 = preset.mHealAmount;
    mStandardDefenseCapacity    = preset.mDefenseCapacity;

    

    mModel.setupImageObject(mModelFileName, preset.mMaxWidth, preset.mMaxHeight, EImageRendering_GET_BEST_IMAGE_RATIO);
    mCombatMovementManager.mHitbox = Hitbox(curTile.mHitbox.getCenter().getX() - mModel.mIdealImageWidth / 2, curTile.mHitbox.getCenter().getX() + mModel.mIdealImageWidth / 2, curTile.mHitbox.getBottomRight().getY() - mModel.mIdealImageHeight, curTile.mHitbox.getBottomRight().getY());
}

void CombatCharacter::start() 
{ 
    ECombatCharacterState prevState = mState;
    setState(ECombatCharacterState_ALIVE);
    mCurCharacterSnapshot.mSpawned = prevState == ECombatCharacterState_NOT_STARTED || prevState == ECombatCharacterState_DEAD;
    mCurCharacterSnapshot.mvAttackDamageModifiersPreTick = mvAttackDamageModifiers;
    mCurCharacterSnapshot.mvHealthModifiersPreTick = mvHealthModifiers;
    mCurCharacterSnapshot.mvHealthCapacityModifiersPreTick = mvHealthCapacityModifiers;
    mCurCharacterSnapshot.mvDefenseCapacityModifiersPreTick = mvDefenseCapacityModifiers;
}

void CombatCharacter::postTickTurn()
{
    if (mState == ECombatCharacterState_ALIVE)
    {
        mCombatMovementManager.postTick();

        setStuns(std::max(0, mTurnsToPass - 1));
        // take damage from health modifiers
        const int healthLoss = (-1) * getCurHealthModifier() + (mCombatMovementManager.getCurTile()->getAttributeModifier() == ECombatTileAttributeModifier_POISON ? mPoisonTilePoisonAmount : 0);
        takeDamage(healthLoss);
        updateAmAlive();
        updateAllModifiers();
    }
}

void CombatCharacter::postTickRound(int rageAmount)
{
    if (mState == ECombatCharacterState_ALIVE)
    {
        if (rageAmount >= 0)
        {
            rage(rageAmount);
        }
        else
        {
            derage(-1 * rageAmount);
        }
        mWasAttackedInTurn = false;
        mAttackedThisTurn = false;
        mFriendDied = false;
    }
}

void CombatCharacter::resetStats()
{
    mAttackedThisTurn   = false;
    mWasAttackedInTurn  = false;
    mFriendDied         = false;
    mState              = ECombatCharacterState_NOT_STARTED;
    mCurRage            = mStartingRage;
    mEnraged            = false;
    mCurHealth          = mStandardHealthCapacity;
    mCurDefense         = 0;
    mTurnsToPass        = 0;
    mvAttackDamageModifiers.clear();
    mvHealthModifiers.clear();
    mvHealthCapacityModifiers.clear();
    mvDefenseCapacityModifiers.clear();
    mCombatMovementManager.resetStats();
    mCombatCharacterChunkMemory.resetStats();
    resetSnapshot();
}


bool CombatCharacter::isStarted() const { return (int)mState > (int)ECombatCharacterState_NOT_STARTED;  }

bool CombatCharacter::isAlive() const { return mState == ECombatCharacterState_ALIVE; }

bool CombatCharacter::isDead() const { return mState == ECombatCharacterState_DEAD; }

bool CombatCharacter::isSurrendered() const { return mState == ECombatCharacterState_SURRENDERED; }

bool CombatCharacter::isDone() const { return mState == ECombatCharacterState_DEAD || mState == ECombatCharacterState_SURRENDERED; }

ECombatCharacterState CombatCharacter::getState() const { return mState; }

void CombatCharacter::updateAmAlive() 
{ 
    bool prevAlive = (mState == ECombatCharacterState_ALIVE);
    bool alive = mCurHealth > 0; 
    if (!alive)
    {
        setStuns(0);
        setHealth(0);
    }
    
    mCurCharacterSnapshot.mDied = prevAlive && !alive;
    setState(alive ? ECombatCharacterState_ALIVE : ECombatCharacterState_DEAD);
}


int CombatCharacter::getCurDamage() const { return std::min(getValueWithModifiers(mvAttackDamageModifiers, mStandardAttackDamage), (int)(mOrgStandardAttackDamage * mMaxAttackDamageModifier)); }

int CombatCharacter::getBaseDamage() const { return mStandardAttackDamage; }

void CombatCharacter::addDamageModifier(const float multiplier, const int numTurns) 
{ 
    if (numTurns == INT_MAX)
    {
        int prevAttackDamage = mStandardAttackDamage;
        mStandardAttackDamage = (int)std::min(((float)mStandardAttackDamage * multiplier), mOrgStandardAttackDamage * mMaxAttackDamageModifier);
        mCurCharacterSnapshot.mBaseAttackDamageChange = mStandardAttackDamage - prevAttackDamage;
    }
    else
    {
        mvAttackDamageModifiers.push_back(std::pair<float, int>(multiplier, numTurns));
        mCurCharacterSnapshot.mvAddedAttackDamageModifiers.push_back(multiplier);
    }
}

void CombatCharacter::takeDamage(int damageToTake)
{
    // take away defense, then health if needed.
    // don't let defense go below 0
    const float tileModifier = mCombatMovementManager.getCurTile()->getAttributeModifier() == ECombatTileAttributeModifier_DEFENSE ? mDefenseTileDamageReduction : 1.0f;
    damageToTake = int((float)damageToTake * tileModifier);

    int defenseChange = (mCurDefense >= damageToTake) ? damageToTake : mCurDefense;
    setDefense(mCurDefense - defenseChange);
   
    setHealth(mCurHealth - damageToTake + defenseChange);
    
    updateAmAlive();

    if (damageToTake > 0)
    {
        mWasAttackedInTurn = true;
        mCurCharacterSnapshot.mWasAttackedInTurn = true;
    }
}

float CombatCharacter::getTileAttackModifier() const { return mAttackTileDamageBoost; }

std::vector<std::pair<float, int>> CombatCharacter::getDamageModifiers() const { return mvAttackDamageModifiers; }

float CombatCharacter::getTotalDamageModifierAmount() const { return std::min(getModifiersAmount(mvAttackDamageModifiers, mStandardAttackDamage), mMaxAttackDamageModifier); }


int CombatCharacter::getCurHealth() const { return mCurHealth; }

int CombatCharacter::getCurHealthModifier() const 
{
    if ((int)mvHealthModifiers.size() == 0)
    {
        return 0;
    }
    int healthChange = 0;
    for (const std::pair<int, int>& modifier : mvHealthModifiers)
    {
        healthChange += modifier.first;
    }
    return healthChange;
}

void CombatCharacter::addHealthModifier(const int amount, const int numTurns) 
{ 
    mvHealthModifiers.push_back(std::pair<int, int>(amount, numTurns)); 
    mCurCharacterSnapshot.mvAddedHealthModifiers.push_back(amount);
}

std::vector<std::pair<int, int>> CombatCharacter::getHealthModifiers() const { return mvHealthModifiers; }


int CombatCharacter::getCurHealthCapacity() const  { return getValueWithModifiers(mvHealthCapacityModifiers, mStandardHealthCapacity); }

int CombatCharacter::getBaseHealthCapacity() const { return mStandardHealthCapacity; }

bool CombatCharacter::returnIsLowHealth() const { return ((mCurHealth / getCurHealthCapacity()) * 100 <= 10); }

bool CombatCharacter::returnIsFullHealth() const { return mCurHealth == getCurHealthCapacity(); }

float CombatCharacter::getHealthRatio() const { return (float)mCurHealth / (float)getCurHealthCapacity(); }

void CombatCharacter::addHealthCapacityModifier(const float multiplier, const int numTurns) 
{ 
    if (numTurns == INT_MAX)
    {
        int prevHealthCapacity = mStandardHealthCapacity;
        mStandardHealthCapacity = (int)((float)mStandardHealthCapacity * multiplier);
        mCurCharacterSnapshot.mBaseHealthCapacityChange = mStandardHealthCapacity - prevHealthCapacity;
    }
    else
    {
        mvHealthCapacityModifiers.push_back(std::pair<float, int>(multiplier, numTurns));
        mCurCharacterSnapshot.mvAddedHealthCapacityModifiers.push_back(multiplier);
    }
}

std::vector<std::pair<float, int>> CombatCharacter::getHealthCapacityModifiers() const { return mvHealthCapacityModifiers; }

float CombatCharacter::getTotalHealthCapacityModifierAmount() const { return getModifiersAmount(mvHealthCapacityModifiers, mStandardHealthCapacity); }


void CombatCharacter::heal(const int amount) 
{ 
    const float tileModifier = mCombatMovementManager.getCurTile()->getAttributeModifier() == ECombatTileAttributeModifier_HEALTH ? mHealthTileHealthBoost : 1.0f;
    const int nextHealth = std::min(mCurHealth + int(amount * tileModifier), getCurHealthCapacity());
    setHealth(nextHealth);
}

void CombatCharacter::fullHeal() { setHealth(getCurHealthCapacity()); }

int CombatCharacter::getHealAmount() const { return mHealAmount; }

void CombatCharacter::revive()
{
    setState(ECombatCharacterState_ALIVE);
    setHealth(mStandardHealthCapacity);
    setDefense(0);
    setStuns(0);
    clearAllModifiers();
    mCurCharacterSnapshot.mRevived = true;
    mWasAttackedInTurn = false;
    mAttackedThisTurn = false;
    mFriendDied = false;
}


void CombatCharacter::rage(const int amount)
{
    if (mType != ECombatCharacterType_ENEMY)
    {
        return;
    }
    if (mEnraged)
    {
        setRage(mRageCapacity);
    }
    else
    {
        setRage(mCurRage + amount);
    }
}

int CombatCharacter::getCurRage() const { return mCurRage; }

int CombatCharacter::getCurRageCapacity() const { return mRageCapacity; }

bool CombatCharacter::getIsEnraged() const { return mEnraged; }

float CombatCharacter::getRageRatio() const { return (float)mCurRage / (float)getCurRageCapacity(); }

bool CombatCharacter::canDerage() const { return (!mWasAttackedInTurn && !mEnraged); }

void CombatCharacter::derage(const int amount)
{
    if (mType != ECombatCharacterType_ENEMY)
    {
        return;
    }
    if (!mEnraged)
    {
        setRage(mCurRage - amount);
    }
    if (mCurRage == 0)
    {
        ECombatCharacterState prevState = mState;
        setState(ECombatCharacterState_SURRENDERED);
        if (prevState == ECombatCharacterState_ALIVE)
        {
            mCurCharacterSnapshot.mSurrendered = true;
        }
    }
}


int CombatCharacter::getCurDefense() const  { return mCurDefense; }

int CombatCharacter::getCurDefenseCapacity() const { return getValueWithModifiers(mvDefenseCapacityModifiers, mStandardDefenseCapacity); }

int CombatCharacter::getBaseDefenseCapacity() const { return mStandardDefenseCapacity; }

float CombatCharacter::getDefenseRatio() const { return (float)mCurDefense / (float)getCurDefenseCapacity(); }

// defend up to max defense
void CombatCharacter::defend() { setDefense(getCurDefenseCapacity()); }

void CombatCharacter::addDefenseCapacityModifier(const float multiplier, const int numTurns) 
{
    if (numTurns == INT_MAX)
    {
        int prevDefenseCapacity = mStandardDefenseCapacity;
        mStandardDefenseCapacity = (int)((float)mStandardDefenseCapacity * multiplier);
        mCurCharacterSnapshot.mBaseDefenseCapacityChange = mStandardDefenseCapacity - prevDefenseCapacity;
    }
    else
    {
        mvDefenseCapacityModifiers.push_back(std::pair<float, int>(multiplier, numTurns));
        mCurCharacterSnapshot.mvAddedDefenseCapacityModifiers.push_back(multiplier);
    }
}

std::vector<std::pair<float, int>> CombatCharacter::getDefenseCapacityModifiers() const { return mvDefenseCapacityModifiers; }

float CombatCharacter::getTotalDefenseCapacityModifierAmount() const { return getModifiersAmount(mvDefenseCapacityModifiers, mStandardDefenseCapacity); }


int CombatCharacter::getStuns() const { return mTurnsToPass; }

void CombatCharacter::stun(const int numTurnsStunned) { setStuns(mTurnsToPass + numTurnsStunned); }


void CombatCharacter::attack()
{
    mAttackedThisTurn = true;
    mCurCharacterSnapshot.mAttackedThisTurn = true;
}

bool CombatCharacter::didAttack() const { return mAttackedThisTurn; }

bool CombatCharacter::wasAttacked() const { return mWasAttackedInTurn; }

void CombatCharacter::friendDied()
{
    mFriendDied = true;
    mCurCharacterSnapshot.mFriendDied = true;
}

bool CombatCharacter::didFriendDied() const { return mFriendDied; }



void CombatCharacter::resetSnapshot() 
{ 
    mCurCharacterSnapshot = CharacterSnapshot(); 
    mCurCharacterSnapshot.mState = mState;
    mCombatMovementManager.resetSnapshot();
    mCurCharacterSnapshot.mvAttackDamageModifiersPreTick = mvAttackDamageModifiers;
    mCurCharacterSnapshot.mvHealthModifiersPreTick = mvHealthModifiers;
    mCurCharacterSnapshot.mvHealthCapacityModifiersPreTick = mvHealthCapacityModifiers;
    mCurCharacterSnapshot.mvDefenseCapacityModifiersPreTick = mvDefenseCapacityModifiers;
}

void CombatCharacter::resetSnapshot(bool spawned, bool died, bool surrendered, bool revived)
{
    resetSnapshot();
    mCurCharacterSnapshot.mSpawned = spawned;
    mCurCharacterSnapshot.mDied = died;
    mCurCharacterSnapshot.mSurrendered = surrendered;
    mCurCharacterSnapshot.mRevived = revived;
}


CharacterSnapshot CombatCharacter::getSnapshot() const { return mCurCharacterSnapshot; }

void CombatCharacter::revertToState(const CharacterSnapshot& prevState)
{
    mState = prevState.mState;

    mStandardAttackDamage -= prevState.mBaseAttackDamageChange;
    mvAttackDamageModifiers = prevState.mvAttackDamageModifiersPreTick;

    mCurHealth -= prevState.mHealthChange;
    mvHealthModifiers = prevState.mvHealthModifiersPreTick;

    mStandardHealthCapacity -= prevState.mBaseHealthCapacityChange;
    mvHealthCapacityModifiers = prevState.mvHealthCapacityModifiersPreTick;

    mCurRage -= prevState.mRageChange;
    mEnraged = mCurRage == mRageCapacity;

    mCurDefense -= prevState.mDefenseChange;
    mStandardDefenseCapacity -= prevState.mBaseDefenseCapacityChange;
    mvDefenseCapacityModifiers = prevState.mvDefenseCapacityModifiersPreTick;

    mTurnsToPass -= prevState.mStunChange;

    mAttackedThisTurn = prevState.mAttackedThisTurn;
    mWasAttackedInTurn = prevState.mWasAttackedInTurn;
    mFriendDied = prevState.mFriendDied;

    resetSnapshot(prevState.mSpawned, prevState.mDied, prevState.mSurrendered, prevState.mRevived);
}

bool CombatCharacter::operator==(const CombatCharacter& other) const
{
    return mName == other.mName && mCombatMovementManager == other.mCombatMovementManager && mCombatCharacterChunkMemory == other.mCombatCharacterChunkMemory && mState == other.mState
        && mStandardAttackDamage == other.mStandardAttackDamage && hasSameContents(mvAttackDamageModifiers, other.mvAttackDamageModifiers)
        && mHealAmount == other.mHealAmount && mCurHealth == other.mCurHealth && hasSameContents(mvHealthModifiers, other.mvHealthModifiers)
        && mStandardHealthCapacity == other.mStandardHealthCapacity && hasSameContents(mvHealthCapacityModifiers, other.mvHealthCapacityModifiers)
        && mCurRage == other.mCurRage && mRageCapacity == other.mRageCapacity && mEnraged == other.mEnraged
        && mCurDefense == other.mCurDefense && mStandardDefenseCapacity == other.mStandardDefenseCapacity && hasSameContents(mvDefenseCapacityModifiers, other.mvDefenseCapacityModifiers)
        && mTurnsToPass == other.mTurnsToPass
        && mAttackedThisTurn == other.mAttackedThisTurn
        && mWasAttackedInTurn == other.mWasAttackedInTurn
        && mFriendDied == other.mFriendDied
        && mCurCharacterSnapshot == other.mCurCharacterSnapshot;
}

bool CombatCharacter::operator!=(const CombatCharacter& character) const { return !(*this == character); }

float CombatCharacter::getModifiersAmount(const std::vector<std::pair<float, int>>& vModifierlist, const int& baseValue) const
{
    float valueWithModifiers = 0.0f;
    for (const std::pair<float, int>& modifier : vModifierlist)
    {
        valueWithModifiers += (baseValue * modifier.first) - baseValue;
    }
    return std::max(valueWithModifiers, 0.0f);
}

int CombatCharacter::getValueWithModifiers(const std::vector<std::pair<float, int>>& vModifierlist, const int& baseValue) const
{
    if ((int)vModifierlist.size() == 0)
    {
        return baseValue;
    }
    float valueWithModifiers = (float)baseValue;
    for (const std::pair<float, int>& modifier : vModifierlist)
    {
        valueWithModifiers += (baseValue * modifier.first) - baseValue;
    }
    return std::max((int)valueWithModifiers, 0);
}

int CombatCharacter::getValueWithModifiers(const std::vector<std::pair<int, int>>& vModifierlist, const int& baseValue) const
{
    if ((int)vModifierlist.size() == 0)
    {
        return baseValue;
    }
    int valueWithModifiers = baseValue;
    for (const std::pair<int, int>& modifier : vModifierlist)
    {
        valueWithModifiers += (baseValue * modifier.first) - baseValue;
    }
    return std::max(valueWithModifiers, 0);
}



void CombatCharacter::updateAllModifiers()
{
    // update all of the modifiers, removing them if neccessary
    updateModifiers(mvAttackDamageModifiers, mCurCharacterSnapshot.mvRemovedAttackDamageModifiers);
    updateModifiers(mvHealthModifiers, mCurCharacterSnapshot.mvRemovedHealthModifiers);
    updateModifiers(mvHealthCapacityModifiers, mCurCharacterSnapshot.mvRemovedHealthCapacityModifiers);
    updateModifiers(mvDefenseCapacityModifiers, mCurCharacterSnapshot.mvRemovedDefenseCapacityModifiers);
}

void CombatCharacter::updateModifiers(std::vector<std::pair<float, int>>& vModifierlist, std::vector<float>& snapshotList)
{
    for (int i = (int)vModifierlist.size() - 1; i > -1; i--)
    {
        std::pair<float, int>& modifier = vModifierlist[i];
        modifier.second -= 1;
        if (modifier.second < 0)
        {
            vModifierlist.erase(vModifierlist.begin() + i); // remove the modifier
            snapshotList.push_back(modifier.first); // note this in the snapshot
        }
    }
}

void CombatCharacter::updateModifiers(std::vector<std::pair<int, int>>& vModifierlist, std::vector<int>& snapshotList)
{
    for (int i = (int)vModifierlist.size() - 1; i > -1; i--)
    {
        std::pair<int, int>& modifier = vModifierlist[i];
        modifier.second -= 1;
        if (modifier.second < 0)
        {
            vModifierlist.erase(vModifierlist.begin() + i); // remove the modifier
            snapshotList.push_back(modifier.first); // note this in the snapshot
        }
    }
}

void CombatCharacter::clearAllModifiers()
{
    // clear all of the modifiers, note this in snapshot
    clearModifiers(mvAttackDamageModifiers, mCurCharacterSnapshot.mvRemovedAttackDamageModifiers);
    clearModifiers(mvHealthModifiers, mCurCharacterSnapshot.mvRemovedHealthModifiers);
    clearModifiers(mvHealthCapacityModifiers, mCurCharacterSnapshot.mvRemovedHealthCapacityModifiers);
    clearModifiers(mvDefenseCapacityModifiers, mCurCharacterSnapshot.mvRemovedDefenseCapacityModifiers);
}

void CombatCharacter::clearModifiers(std::vector<std::pair<float, int>>& vModifierlist, std::vector<float>& snapshotList)
{
    for (int i = (int)vModifierlist.size() - 1; i > -1; i--)
    {
        std::pair<float, int>& modifier = vModifierlist[i];
        vModifierlist.erase(vModifierlist.begin() + i); // remove the modifier
        snapshotList.push_back(modifier.first); // note this in the snapshot
    }
}

void CombatCharacter::clearModifiers(std::vector<std::pair<int, int>>& vModifierlist, std::vector<int>& snapshotList)
{
    for (int i = (int)vModifierlist.size() - 1; i > -1; i--)
    {
        std::pair<int, int>& modifier = vModifierlist[i];
        vModifierlist.erase(vModifierlist.begin() + i); // remove the modifier
        snapshotList.push_back(modifier.first); // note this in the snapshot
    }
}


void CombatCharacter::setState(const ECombatCharacterState state)
{
    mState = state;
    mCurCharacterSnapshot.mState = state;
}

void CombatCharacter::setStuns(const int stuns)
{
    int prevTurnsToPass = mTurnsToPass;
    mTurnsToPass = std::min(std::max(stuns, 0), mMaxTurnsToPass);
    mCurCharacterSnapshot.mStunChange += mTurnsToPass - prevTurnsToPass;
}

void CombatCharacter::setHealth(const int health)
{
    int prevHealth = mCurHealth;
    mCurHealth = std::min(std::max(health, 0), getCurHealthCapacity());
    mCurCharacterSnapshot.mHealthChange += mCurHealth - prevHealth;
}

void CombatCharacter::setDefense(const int defense)
{
    int prevDefense = mCurDefense;
    mCurDefense = std::min(std::max(defense, 0), getCurDefenseCapacity());
    mCurCharacterSnapshot.mDefenseChange += mCurDefense - prevDefense;
}

void CombatCharacter::setRage(const int rage)
{
    if (mType != ECombatCharacterType_ENEMY)
    {
        return;
    }
    int prevRage = mCurRage;
    mCurRage = std::max(0, std::min(rage, mRageCapacity));
    mCurCharacterSnapshot.mRageChange += mCurRage - prevRage;

    bool prevEnraged = mEnraged;
    mEnraged = mCurRage == mRageCapacity;
    mCurCharacterSnapshot.mEnrageChange = prevEnraged != mEnraged;
    if (!prevEnraged && mEnraged)
    {
        enrage();
    }
}

void CombatCharacter::enrage()
{
    if (mType != ECombatCharacterType_ENEMY)
    {
        return;
    }
    setRage(mRageCapacity);
    addDamageModifier(1.1f, INT_MAX);
    for (Action& action : mCombatMovementManager.getActions())
    {
        action.resetCooldown();
    }
}

// lower rows first
bool SortCharacterByTileRow::operator()(const CombatCharacter* const pChar1, const CombatCharacter* const pChar2) const { return pChar2->mCombatMovementManager.getCurTile()->mRow > pChar1->mCombatMovementManager.getCurTile()->mRow; }

// increasing order
bool SortCharacterByHealth::operator()(const CombatCharacter* const pChar1, const CombatCharacter* const pChar2) const { return pChar1->getCurHealth() < pChar2->getCurHealth(); }