#include "combatHelpers.h"
#include "combatAttack.h"

float getDamageOutput(const Attack& attack, const int characterDamage);

std::string getAttackType(const Attack& attack);

std::string getAttackDamage(const Attack& attack, const int characterDamage);

std::string getAttackCurCooldown(const Attack& attack);

std::string getAttackCooldownAmount(const Attack& attack);

std::string getSpecialEffectAndNotes(const Attack& attack);



