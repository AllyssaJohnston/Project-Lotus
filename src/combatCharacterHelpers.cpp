#include "combatCharacterHelpers.h"

CombatMovementManagerSnapshot::CombatMovementManagerSnapshot(const int numActions)
{
	mActionSnapshots = std::vector<ActionSnapshot>(numActions);
}

bool CharacterSnapshot::didHealthModifierChange() const { return (int)mvAddedHealthModifiers.size() > 0 || (int)mvRemovedHealthModifiers.size() > 0; }

bool CharacterSnapshot::didAttackDamageModifierChange() const { return (int)mvAddedAttackDamageModifiers.size() > 0 || (int)mvRemovedAttackDamageModifiers.size() > 0; }

bool CharacterSnapshot::didHealthCapacityModifierChange() const { return (int)mvAddedHealthCapacityModifiers.size() > 0 || (int)mvRemovedHealthCapacityModifiers.size() > 0; }

bool CharacterSnapshot::didDefenseCapacityModifierChange() const { return (int)mvAddedDefenseCapacityModifiers.size() > 0 || (int)mvRemovedDefenseCapacityModifiers.size() > 0; }

int CharacterSnapshot::getAttackDamageModifierChange(const int standardAttackDamage) const
{
	float change = 0;
	for (std::pair<float, int> modifier : mvAddedAttackDamageModifiers)
	{
		change += modifier.first * standardAttackDamage;
	}
	for (float modifier : mvRemovedAttackDamageModifiers)
	{
		change -= modifier * standardAttackDamage;
	}
	return (int)change;
}

int CharacterSnapshot::getHealthCapacityModifierChange(const int healthCapacity) const
{
	float change = 0;
	for (std::pair<float, int> modifier : mvAddedAttackDamageModifiers)
	{
		change += modifier.first * healthCapacity;
	}
	for (float modifier : mvRemovedAttackDamageModifiers)
	{
		change -= modifier * healthCapacity;
	}
	return (int)change;
}

int CharacterSnapshot::getDefenseCapacityModifierChange(const int defenseCapacity) const
{
	float change = 0;
	for (std::pair<float, int> modifier : mvAddedAttackDamageModifiers)
	{
		change += modifier.first * defenseCapacity;
	}
	for (float modifier : mvRemovedAttackDamageModifiers)
	{
		change -= modifier * defenseCapacity;
	}
	return (int)change;
}