#pragma once
#include <vector>
#include <string>
#include <iostream>

#include "combatHelpers.h"
#include "combatAttackPresets.h"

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
    ECombatActionGridPattern                mPatternType                    = ECombatActionGridPattern_INVALID;
    int                                     mNum                            = -1;
    int                                     mOut                            = -1;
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

    
public:
    Action(const ECombatActionGridPattern type, ECombatCharacterType targetType, const int num, const int out, const ECombatActionCategoryType category, const float damagePercent, const float consecPenalty, const int cooldownAmount, const std::string name, const std::string description);
    Action(const ECombatActionGridPattern type, ECombatCharacterType targetType, const int num, const int out, const ECombatActionCategoryType category, const float damagePercent, const float consecPenalty, const int cooldownAmount, const std::string name);
    Action(const ECombatActionGridPattern type, ECombatCharacterType targetType, const ECombatActionCategoryType category, const float damagePercent, const float consecPenalty, const int cooldownAmount, const std::string name, const std::string description);
    Action(const ECombatActionGridPattern type, ECombatCharacterType targetType, const ECombatActionCategoryType category, const float damagePercent, const float consecPenalty, const int cooldownAmount, const std::string name);

    int getConsecUses() const;

    bool canUse() const;

    void use();

    void postTick();

    void revertToState(const Action& prev);
};