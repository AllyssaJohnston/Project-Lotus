#include "combatAttackHelpers.h"

float getDamageOutput(const Action& attack, const int characterDamage) { return attack.mDamagePercent * (float)characterDamage * (1.0f - (attack.mConsecPenaltyPercent * (float)attack.getConsecUses())); }

std::string getActionType(const Action& attack) { return returnDescriptionOfGridPattern(attack.mPatternType, attack.mNum, attack.mOut); }

std::string getActionDamage(const Action& attack, const int characterDamage) { return std::to_string((int)getDamageOutput(attack, characterDamage)) + " DAMAGE"; }

std::string getActionCurCooldown(const Action& attack) { return std::to_string(attack.mCurCooldown); }

std::string getActionCooldownAmount(const Action& attack) { return std::to_string(attack.mCooldownAmount); }

std::string getSpecialEffectAndNotes(const Action& attack)
{
	std::string message = returnDescriptionCharacterAction(attack.mNumTilesAffected, attack.mActionTargetType) + ". ";
	message += (attack.mDamageDistanceDependent ? "Damage is distance dependent." : "");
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
