#pragma once
#include <vector>
#include <string>
#include <iostream>

#include "combatHelpers.h"
#include "combatAttackPresets.h"
#include "Character/combatCharacterHelpers.h"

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
    // pattern
    const Pattern                           mPattern;
    const ECombatActionCategoryType         mCategory{          ECombatActionCategoryType_INVALID };
    ECombatCharacterType                    mActionTargetType{  ECombatCharacterType_INVALID};
    ECombatCharacterState                   mActionTargetState{ ECombatCharacterState_ALIVE };
    ECombatNumTilesRange                    mNumTilesAffected{  ECombatNumTilesRange_ONE };

    // basics init in constructor
    const float                             mDamagePercent;
    const float                             mConsecPenaltyPercent;
    const std::string                       mName;
    std::string                             mDescription;
    const int                               mCooldownAmount;

    // special details may be redifined post-creation
    float                                   mDamageDropOff{ 0.0f };
    EElementModifier                        mElementModifier{ EElementModifier_NONE };
    std::vector <SpecialEffect>             mvCharacterTileSpecialEffects{};          // special effects that target a character/ tile (s)
    std::vector <SpecialEffect>             mvGenericSpecialEffects{};                // special effects that happen regardless of the character/ tile
    int                                     mLimit{ -1 };   // per battle

private:
    bool                                    mUsed{ false };
    int                                     mUses{ 0 };
    int                                     mCurConsecUses{ 0 };
    int                                     mCurCooldown{ 0 };

    ActionSnapshot                          mSnapshot{ ActionSnapshot() };

public:
    Action(const Pattern& pattern, const ECombatCharacterType targetType, const ECombatActionCategoryType category, const float damagePercent, const float consecPenalty, const int cooldownAmount, const std::string name, const std::string description);
    Action(const Pattern& pattern, const ECombatCharacterType targetType, const ECombatActionCategoryType category, const float damagePercent, const float consecPenalty, const int cooldownAmount, const std::string name);
    
    int getTotalUses() const;

    int getConsecUses() const;

    bool canUse() const;

    void use();
    
    void resetCooldown();

    int getCurCooldown() const;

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