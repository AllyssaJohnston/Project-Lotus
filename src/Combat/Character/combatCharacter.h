#pragma once
#include <string>
#include "Tile/tile.h"
#include "combatHelpers.h"
#include "combatCharacterPresets.h"
#include "combatMovementManager.h"
#include "image.h"
#include "combatCharacterChunkMemory.h"

class CombatCharacter
{
public:
    std::string                     mName;
    const ECombatCharacterType      mType;
    const ECombatCharacterSpecies   mSpecies;
    const std::string mModelFileName;
    const std::string mIconFileName;

    CombatMovementManager mCombatMovementManager;
    CombatCharacterChunkMemory mCombatCharacterChunkMemory;
    ImageObject mModel{ ImageObject() };

private:
    ECombatCharacterState mState{ ECombatCharacterState_NOT_STARTED };

    int mOrgStandardAttackDamage{   -1 };
    int mStandardAttackDamage{      -1 };
    std::vector<std::pair<float, int>> mvAttackDamageModifiers{};       // multiplier amount, num turns
    float mMaxAttackDamageModifier{ 3.0f };                             // max modifier that can be applied on current attack damage. (modifiers may go above this, but this is the max that will be returned)

    int mHealAmount{    -1 };
    int mCurHealth{     -1 };
    std::vector<std::pair<int, int>> mvHealthModifiers{};               // flat amount, num turns

    int mStandardHealthCapacity{ -1 };
    std::vector<std::pair<float, int>> mvHealthCapacityModifiers{};     // multiplier amount, num turns

    int mStartingRage{  15 };
    int mCurRage{       mStartingRage };
    int mRageCapacity{  30 };
    bool mEnraged{      false };

    int mCurDefense{                0 };
    int mStandardDefenseCapacity{  -1 };
    std::vector<std::pair<float, int>> mvDefenseCapacityModifiers{};  // multiplier amount, num turns

    int mTurnsToPass{       0 };
    int mMaxTurnsToPass{    3 };

    bool mAttackedThisTurn{ false };
    bool mWasAttackedInTurn{ false };
    bool mFriendDied{ false };

    CharacterSnapshot mCurCharacterSnapshot;

    const float mAttackTileDamageBoost = 1.25f;
    const float mDefenseTileDamageReduction = .8f;
    const float mHealthTileHealthBoost = 1.5f;
    const int   mPoisonTilePoisonAmount = 1;

public:

    CombatCharacter(Tile& curTile, const CombatCharacterPreset& preset);

    ~CombatCharacter() { ; }

    void start();

    void preTickTurn() { ; }

    void postTickTurn();

    void postTickRound(int rageAmount);

    void resetStats();


    bool isStarted() const;

    bool isAlive() const;

    bool isDead() const;

    bool isSurrendered() const;

    bool isDone() const;

    ECombatCharacterState getState() const;


    int getCurDamage() const;
    
    int getBaseDamage()const ;

    void addDamageModifier(const float multiplier, const int numTurns);

    std::vector<std::pair<float, int>> getDamageModifiers() const;

    float getTotalDamageModifierAmount() const;

    void takeDamage(int damageToTake);

    float getTileAttackModifier() const;


    int getCurHealth() const;

    int getCurHealthModifier() const;

    void addHealthModifier(const int amount, const int numTurns);

    std::vector<std::pair<int, int>> getHealthModifiers() const;


    int getCurHealthCapacity() const;

    int getBaseHealthCapacity() const;

    bool returnIsFullHealth() const;

    bool returnIsLowHealth() const;

    float getHealthRatio() const;

    void addHealthCapacityModifier(const float multiplier, const int numTurns);

    std::vector<std::pair<float, int>> getHealthCapacityModifiers() const;

    float getTotalHealthCapacityModifierAmount() const;


    void heal(const int amount);

    void fullHeal();

    int getHealAmount() const; // flat rate character heals at

    void revive();

    
    void rage(const int amount);

    int getCurRage() const;

    int getCurRageCapacity() const;

    bool getIsEnraged() const;

    float getRageRatio() const;

    bool canDerage() const;

    void derage(const int amount);


    int getCurDefense() const;

    int getCurDefenseCapacity() const;

    int getBaseDefenseCapacity() const;

    float getDefenseRatio() const;

    void defend();

    void addDefenseCapacityModifier(const float multiplier, const int numTurns);

    std::vector<std::pair<float, int>> getDefenseCapacityModifiers() const;

    float getTotalDefenseCapacityModifierAmount() const;


    int getStuns() const;

    void stun(int numTurnsStunned);


    void attack();

    bool didAttack() const;

    bool wasAttacked() const;

    void friendDied();

    bool didFriendDied() const;


    void resetSnapshot();

    void resetSnapshot(bool spawned, bool died, bool surrendered, bool revived);

    CharacterSnapshot getSnapshot() const;

    void revertToState(const CharacterSnapshot& prevState);

    bool operator==(const CombatCharacter& character) const;

    bool operator!=(const CombatCharacter& character) const;

private:
    void updateAmAlive();

    // setters that update the snapshot correctly
    void setState(const ECombatCharacterState state); // does not update mSpawned, mDied

    void setDefense(const int defense);

    void setHealth(const int health);

    void setStuns(const int stuns);

    void setRage(const int rage);

    void enrage();

    float getModifiersAmount(const std::vector<std::pair<float, int>>& vModifierlist, const int& baseValue) const;

    int getValueWithModifiers(const std::vector<std::pair<float, int>>& vModifierlist, const int& baseValue) const;
    int getValueWithModifiers(const std::vector<std::pair<int, int>>& vModifierlist, const int& baseValue) const;
    
    void updateAllModifiers();

    void updateModifiers(std::vector<std::pair<float, int>>& vModifierlist, std::vector<float>& snapshotList);
    void updateModifiers(std::vector<std::pair<int, int>>& vModifierlist, std::vector<int>& snapshotList);

    void clearAllModifiers();
    void clearModifiers(std::vector<std::pair<float, int>>& vModifierlist, std::vector<float>& snapshotList);
    void clearModifiers(std::vector<std::pair<int, int>>& vModifierlist, std::vector<int>& snapshotList);
};

struct SortCharacterByTileRow { bool operator()(const CombatCharacter* const pChar1, const CombatCharacter* const pChar2) const; };

struct SortCharacterByHealth { bool operator()(const CombatCharacter* const pChar1, const CombatCharacter* const pChar2) const; };