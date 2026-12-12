#pragma once
#include "combatHelpers.h"
#include "combatAttack.h"

float getElementalModifier(EElementModifier tileModifier, EElementModifier attackModifier);

float getDamageOutput(const Action& action, const int characterDamage);

std::string getActionType(const Action& action);

std::string getActionDamage(const Action& attack, const int characterDamage);

std::string getActionCurCooldown(const Action& attack);

std::string getActionCooldownAmount(const Action& attack);

std::string getActionLimitAmount(const Action& attack);

std::string getActionNumUses(const Action& attack);

std::string getSpecialEffectAndNotes(const Action& attack);

struct PreAttackResults
{
    int mDamageOutput{ 0 };
    int mGoodSpecialEffectBonus{ 0 };
    int mBadSpecialEffectPenalty{ 0 };

    PreAttackResults() { ; }

    PreAttackResults(int damageOutput, int goodSpecialEffectsBonus, int badSpecialEffectPenalty);
};