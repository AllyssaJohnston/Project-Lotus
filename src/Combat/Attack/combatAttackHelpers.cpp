#include "combatAttackHelpers.h"

float getElementalModifier(EElementModifier tileModifier, EElementModifier attackModifier)
{
    // attack on the tile
    float modifier = 1.0f;
    switch (attackModifier)
    {
    case EElementModifier_NONE:
        break;

    case EElementModifier_EARTH:
        switch (tileModifier)
        {
        case EElementModifier_EARTH:  modifier = .8f;     break;
        case EElementModifier_FIRE:   modifier = .5f;     break;
        case EElementModifier_WATER:  modifier = 1.5f;    break;
        case EElementModifier_AIR:    modifier = 1.5f;    break;
        }
        break;
    case EElementModifier_FIRE:
        switch (tileModifier)
        {
        case EElementModifier_EARTH:  modifier = 1.5f;    break;
        case EElementModifier_FIRE:   modifier = .8f;     break;
        case EElementModifier_WATER:  modifier = .5f;     break;
        case EElementModifier_AIR:    modifier = 1.5;     break;
        }
        break;
    case EElementModifier_WATER:
        switch (tileModifier)
        {
        case EElementModifier_EARTH:  modifier = 1.5f;    break;
        case EElementModifier_FIRE:   modifier = 1.5f;    break;
        case EElementModifier_WATER:  modifier = .8f;     break;
        case EElementModifier_AIR:    modifier = .5f;     break;
        }
        break;
    case EElementModifier_AIR:
        switch (tileModifier)
        {
        case EElementModifier_EARTH:  modifier = .5f;     break;
        case EElementModifier_FIRE:   modifier = 1.5f;    break;
        case EElementModifier_WATER:  modifier = 1.5f;    break;
        case EElementModifier_AIR:    modifier = .8f;     break;
        }
        break;
    case EElementModifier_LIGHT:
        switch (tileModifier)
        {
        case EElementModifier_LIGHT:  modifier = .8f;     break;
        case EElementModifier_DARK:   modifier = 1.5f;    break;
        }
        break;
    case EElementModifier_DARK:
        switch (tileModifier)
        {
        case EElementModifier_LIGHT:  modifier = 1.5f;    break;
        case EElementModifier_DARK:   modifier = .8f;     break;
        }
        break;
    default:
        SDL_assert(false);
        break;
    }
    return modifier;
}

float getDamageOutput(const Action& attack, const int characterDamage) { return attack.mDamagePercent * (float)characterDamage * (1.0f - (attack.mConsecPenaltyPercent * (float)attack.getConsecUses())); }

std::string getActionType(const Action& attack) { return returnDescriptionOfGridPattern(attack.mPattern); }

std::string getActionDamage(const Action& attack, const int characterDamage) { return std::to_string((int)getDamageOutput(attack, characterDamage)) + " DAMAGE"; }

std::string getActionCurCooldown(const Action& attack) { return std::to_string(attack.getCurCooldown()); }

std::string getActionCooldownAmount(const Action& attack) { return std::to_string(attack.mCooldownAmount); }

std::string getActionLimitAmount(const Action& attack) { return std::to_string(attack.mLimit); }

std::string getActionNumUses(const Action& attack) { return std::to_string(attack.getTotalUses()); }

std::string getSpecialEffectAndNotes(const Action& attack)
{
	std::string message = returnDescriptionCharacterAction(attack.mNumTilesAffected, attack.mActionTargetType) + ". ";
	message += (attack.mDamageDropOff > FLT_EPSILON ? "Damage is distance dependent." : "");
	for (SpecialEffect curSpecialEffect : attack.mvCharacterTileSpecialEffects)
	{
		message += curSpecialEffect.mName + ". ";
	}
	for (SpecialEffect curSpecialEffect : attack.mvGenericSpecialEffects)
	{
		message += curSpecialEffect.mName + ". ";
	}
	return message;
}

PreAttackResults::PreAttackResults(int damageOutput, int goodSpecialEffectsBonus, int badSpecialEffectPenalty)
	: mDamageOutput(damageOutput), mGoodSpecialEffectBonus(goodSpecialEffectsBonus), mBadSpecialEffectPenalty(badSpecialEffectPenalty) { ; }