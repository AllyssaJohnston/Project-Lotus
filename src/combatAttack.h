#pragma once
#include <vector>
#include <string>
#include <iostream>

#include "combatHelpers.h"
#include "combatAttackPresets.h"
#include "combatCharacterHelpers.h"

struct SpecialEffect
{
    const  ECombatSpecialEffectTypes  mType;
    const  ECombatCharacterType       mActionTargetType;
    const std::string                 mName;
    const float                       mAmount;
    const int                         mTurns;

    SpecialEffect(const SpecialEffectPreset& preset);
};


class Action
{
public:
    Pattern                                 mPattern;
    ECombatActionCategoryType               mCategory                       = ECombatActionCategoryType_INVALID;
    ECombatCharacterType                    mActionTargetType               = ECombatCharacterType_INVALID;
    ECombatActionTargetAlive                mActionTargetAlive              = ECombatActionTargetAlive_ALIVE;
    ECombatNumTilesRange                    mNumTilesAffected               = ECombatNumTilesRange_ONE;
    float                                   mDamagePercent                  = 0;
    float                                   mConsecPenaltyPercent           = 0;
    std::string                             mName;
    std::string                             mDescription;
    int                                     mCooldownAmount                 = 0;

    bool                                    mDamageDistanceDependent        = false;
    float                                   mDamageDropOff                  = .25f;
    std::vector <SpecialEffect>             mvCharacterTileSpecialEffects;          // special effects that target a character/ tile (s)
    std::vector <SpecialEffect>             mvGenericSpecialEffects;                // special effects that happen regardless of the character/ tile
    int                                     mLimit                          = -1;   // per battle

    int                                     mCurCooldown                    = 0;

private:
    bool                                    mUsed                           = false;
    int                                     mUses                           = 0;
    int                                     mCurConsecUses                  = 0;

    ActionSnapshot                          mSnapshot;

public:
    Action(const Pattern& pattern, const ECombatCharacterType targetType, const ECombatActionCategoryType category, const float damagePercent, const float consecPenalty, const int cooldownAmount, const std::string name, const std::string description);
    Action(const Pattern& pattern, const ECombatCharacterType targetType, const ECombatActionCategoryType category, const float damagePercent, const float consecPenalty, const int cooldownAmount, const std::string name);
    
    int getConsecUses() const;

    bool canUse() const;

    void use();
    
    void resetCooldown();

    void postTick();

    void resetStats();

    ActionSnapshot getSnapshot() const;

    void resetSnapshot();

    void revertToState(const ActionSnapshot& prev);

private:
    void setCooldown(const int cooldown);

    void setUses(const int uses);

    void setConsecUses(const int consecUses);
};