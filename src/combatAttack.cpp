#include "combatAttack.h"

SpecialEffect::SpecialEffect(const SpecialEffectPreset& preset) : mType(preset.mType), mName(preset.mName), mAmount(preset.mAmount), mTurns(preset.mTurns), mActionTargetType(preset.mActionTargetType) { ; }

Action::Action(const ECombatActionGridPattern type, ECombatCharacterType targetType, const int num, const int out, const ECombatActionCategoryType category, const float damagePercent, const float consecPenalty, const int cooldownAmount, const std::string name, const std::string description)
    : mPatternType(type), mActionTargetType(targetType), mNum(num), mOut(out), mCategory(category), mDamagePercent(damagePercent), mConsecPenaltyPercent(consecPenalty), mCooldownAmount(cooldownAmount), mName(name)
    { mDescription = name + ": " + description; }

Action::Action(const ECombatActionGridPattern type, ECombatCharacterType targetType, const int num, const int out, const ECombatActionCategoryType category, const float damagePercent, const float consecPenalty, const int cooldownAmount, const std::string name)
    : mPatternType(type), mActionTargetType(targetType), mNum(num), mOut(out), mCategory(category), mDamagePercent(damagePercent), mConsecPenaltyPercent(consecPenalty), mCooldownAmount(cooldownAmount), mName(name)
    { mDescription = name + ": " + returnDescriptionOfGridPattern(type, num, out); }

Action::Action(const ECombatActionGridPattern type, ECombatCharacterType targetType, const ECombatActionCategoryType category, const float damagePercent, const float consecPenalty, const int cooldownAmount, const std::string name, const std::string description)
    : mPatternType(type), mActionTargetType(targetType), mCategory(category), mDamagePercent(damagePercent), mConsecPenaltyPercent(consecPenalty), mCooldownAmount(cooldownAmount), mName(name)
    { mDescription = name + ": " + description; }

Action::Action(const ECombatActionGridPattern type, ECombatCharacterType targetType, const ECombatActionCategoryType category, const float damagePercent, const float consecPenalty, const int cooldownAmount, const std::string name)
    : mPatternType(type), mActionTargetType(targetType), mCategory(category), mDamagePercent(damagePercent), mConsecPenaltyPercent(consecPenalty), mCooldownAmount(cooldownAmount), mName(name)
    { mDescription = name + ": " + returnDescriptionOfGridPattern(type, -1, -1); }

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
    mCurConsecUses = prev.getConsecUses();
}