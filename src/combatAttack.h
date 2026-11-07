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
    const Pattern                           mPattern;
    const ECombatActionCategoryType         mCategory                       = ECombatActionCategoryType_INVALID;
    ECombatCharacterType                    mActionTargetType               = ECombatCharacterType_INVALID;
    ECombatCharacterState                   mActionTargetState              = ECombatCharacterState_ALIVE;
    ECombatNumTilesRange                    mNumTilesAffected               = ECombatNumTilesRange_ONE;
    const float                             mDamagePercent                  = 0;
    const float                             mConsecPenaltyPercent           = 0;
    const std::string                       mName;
    std::string                             mDescription                    = "";
    int                                     mCooldownAmount                 = 0;

    float                                   mDamageDropOff                  = 0.0f;
    std::vector <SpecialEffect>             mvCharacterTileSpecialEffects;          // special effects that target a character/ tile (s)
    std::vector <SpecialEffect>             mvGenericSpecialEffects;                // special effects that happen regardless of the character/ tile
    int                                     mLimit                          = -1;   // per battle

    int                                     mCurCooldown                    = 0;

private:
    bool                                    mUsed                           = false;
    int                                     mUses                           = 0;
    int                                     mCurConsecUses                  = 0;

    ActionSnapshot                          mSnapshot                       = ActionSnapshot();

public:
    Action(const Pattern& pattern, const ECombatCharacterType targetType, const ECombatActionCategoryType category, const float damagePercent, const float consecPenalty, const int cooldownAmount, const std::string name, const std::string description);
    Action(const Pattern& pattern, const ECombatCharacterType targetType, const ECombatActionCategoryType category, const float damagePercent, const float consecPenalty, const int cooldownAmount, const std::string name);
    
    int getTotalUses() const;

    int getConsecUses() const;

    bool canUse() const;

    void use();
    
    void resetCooldown();

    void postTick();

    void resetStats();

    ActionSnapshot getSnapshot() const;

    void resetSnapshot();

    void revertToState(const ActionSnapshot& prev);

    bool operator==(const Action& other) const;

    bool operator!=(const Action& other) const;

private:
    void setCooldown(const int cooldown);

    void setUses(const int uses);

    void setConsecUses(const int consecUses);
};