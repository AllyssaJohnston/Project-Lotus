#include "combatAttack.h"

SpecialEffect::SpecialEffect(const SpecialEffectPreset& preset) : mType(preset.mType), mName(preset.mName), mAmount(preset.mAmount), mTurns(preset.mTurns), mActionTargetType(preset.mActionTargetType) { ; }

Action::Action(const Pattern& pattern, const ECombatCharacterType targetType, const ECombatActionCategoryType category, const float damagePercent, const float consecPenalty, const int cooldownAmount, const std::string name, const std::string description)
    : mPattern(pattern), mActionTargetType(targetType), mCategory(category), mDamagePercent(damagePercent), mConsecPenaltyPercent(consecPenalty), mCooldownAmount(cooldownAmount), mName(name)
    { mDescription = name + ": " + description; }

Action::Action(const Pattern& pattern, const ECombatCharacterType targetType, const ECombatActionCategoryType category, const float damagePercent, const float consecPenalty, const int cooldownAmount, const std::string name)
    : mPattern(pattern), mActionTargetType(targetType), mCategory(category), mDamagePercent(damagePercent), mConsecPenaltyPercent(consecPenalty), mCooldownAmount(cooldownAmount), mName(name)
    { mDescription = name + ": " + returnDescriptionOfGridPattern(pattern); }

int Action::getConsecUses() const { return mCurConsecUses; }

bool Action::canUse() const { return mCurCooldown == 0 && (mLimit == -1 || mUses < mLimit); }

void Action::use()
{
    mUsed = true;
    mCurCooldown = mCooldownAmount;  
    mUses++;
    mCurConsecUses++;
}

void Action::postTick()
{
    if (mUsed)
    {
        mUsed = false;
    }
    else
    {
        mCurConsecUses = 0;
        mCurCooldown = std::max(0, mCurCooldown - 1); // dec cooldown
    }
}

void Action::revertToState(const Action& prev)
{
    mCurCooldown = prev.mCurCooldown;
    mUses = prev.mUses;
    mCurConsecUses = prev.getConsecUses();
}