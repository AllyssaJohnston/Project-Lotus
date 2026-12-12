#include "combatAttack.h"

SpecialEffect::SpecialEffect(const SpecialEffectPreset& preset) : mType(preset.mType), mName(preset.mName), mAmount(preset.mAmount), mTurns(preset.mTurns), mActionTargetType(preset.mActionTargetType) { ; }

Action::Action(const Pattern& pattern, const ECombatCharacterType targetType, const ECombatActionCategoryType category, const float damagePercent, const float consecPenalty, const int cooldownAmount, const std::string name, const std::string description)
    : mPattern(pattern), mActionTargetType(targetType), mCategory(category), mDamagePercent(damagePercent), mConsecPenaltyPercent(consecPenalty), mCooldownAmount(cooldownAmount), mName(name)
    { mDescription = name + ": " + description; }

Action::Action(const Pattern& pattern, const ECombatCharacterType targetType, const ECombatActionCategoryType category, const float damagePercent, const float consecPenalty, const int cooldownAmount, const std::string name)
    : mPattern(pattern), mActionTargetType(targetType), mCategory(category), mDamagePercent(damagePercent), mConsecPenaltyPercent(consecPenalty), mCooldownAmount(cooldownAmount), mName(name)
    { mDescription = name + ": " + returnDescriptionOfGridPattern(pattern); }

int Action::getTotalUses() const { return mUses; }

int Action::getConsecUses() const { return mCurConsecUses; }

bool Action::canUse() const { return mCurCooldown == 0 && (mLimit == -1 || mUses < mLimit); }

void Action::use()
{
    mUsed = true;
    setCooldown(mCooldownAmount);
    setUses(mUses + 1);
    setConsecUses(mCurConsecUses + 1);
}

void Action::resetCooldown() { setCooldown(0); }

int Action::getCurCooldown() const { return mCurCooldown; }

void Action::postTick()
{
    if (mUsed)
    {
        mUsed = false;
    }
    else
    {
        setConsecUses(0);
        setCooldown(mCurCooldown - 1);
    }
}

void Action::resetStats()
{
    setCooldown(0);
    setConsecUses(0);
    setUses(0);
    resetSnapshot();
}

ActionSnapshot Action::getSnapshot() const { return mSnapshot; }

void Action::resetSnapshot() { mSnapshot = ActionSnapshot(); }

void Action::revertToState(const ActionSnapshot& prev)
{
    setCooldown(mCurCooldown - prev.mCooldownChange);
    setConsecUses(mCurConsecUses - prev.mConsecUsesChange);
    setUses(mUses - prev.mUsesChange);
    mUsed = prev.mUsesChange < 0;
}

bool Action::operator==(const Action& other) const { return mCurCooldown == other.mCurCooldown && mUsed == other.mUsed && mUses == other.mUses && mCurConsecUses == other.mCurConsecUses && mSnapshot == other.mSnapshot; }

bool Action::operator!=(const Action& other) const { return !(*this == other); }

void Action::setCooldown(const int cooldown)
{
    int prevCooldown = mCurCooldown;
    mCurCooldown = std::min(std::max(cooldown, 0), mCooldownAmount);
    mSnapshot.mCooldownChange += mCurCooldown - prevCooldown;
}

void Action::setUses(const int uses)
{
    int prevUses = mUses;
    mUses = std::max(uses, 0);
    mSnapshot.mUsesChange += mUses - prevUses;
}

void Action::setConsecUses(const int consecUses)
{
    int prevUses = mCurConsecUses;
    mCurConsecUses = std::max(consecUses, 0);
    mSnapshot.mConsecUsesChange += mCurConsecUses - prevUses;
}