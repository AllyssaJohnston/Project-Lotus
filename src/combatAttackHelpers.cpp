#include "combatAttackHelpers.h"

float getDamageOutput(const Attack& attack, const int characterDamage) { return attack.mDamagePercent * (float)characterDamage * (1.0f - (attack.mConsecPenaltyPercent * (float)attack.getConsecUses())); }

std::string getAttackType(const Attack& attack) { return returnDescriptionOfGridPattern(attack.mType, attack.mNum, attack.mOut); }

std::string getAttackDamage(const Attack& attack, const int characterDamage) { return std::to_string((int)getDamageOutput(attack, characterDamage)) + " DAMAGE"; }

std::string getAttackCurCooldown(const Attack& attack) { return std::to_string(attack.mCurCooldown); }

std::string getAttackCooldownAmount(const Attack& attack) { return std::to_string(attack.mCooldownAmount); }

std::string getSpecialEffectAndNotes(const Attack& attack)
{
	std::string message = returnDescriptionCharacterAttack(attack.mNumTilesToAttack, attack.mAttackTargetType) + ". ";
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
