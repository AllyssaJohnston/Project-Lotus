#include "combatCharacterHelpers.h"

bool CharacterSnapshot::didHealthModifierChange() const { return (int)mvAddedHealthModifiers.size() > 0 || (int)mvRemovedHealthModifiers.size() > 0; }

bool CharacterSnapshot::didAttackDamageModifierChange() const { return (int)mvAddedAttackDamageModifiers.size() > 0 || (int)mvRemovedAttackDamageModifiers.size() > 0; }

bool CharacterSnapshot::didHealthCapacityModifierChange() const { return (int)mvAddedHealthCapacityModifiers.size() > 0 || (int)mvRemovedHealthCapacityModifiers.size() > 0; }

bool CharacterSnapshot::didDefenseCapacityModifierChange() const { return (int)mvAddedDefenseCapacityModifiers.size() > 0 || (int)mvRemovedDefenseCapacityModifiers.size() > 0; }

int CharacterSnapshot::getAttackDamageModifierChange(const int standardAttackDamage) const
{
	float change = 0;
	for (std::pair<float, int> modifier : mvAddedAttackDamageModifiers)
	{
		change += (modifier.first * (float)standardAttackDamage) - standardAttackDamage;
	}
	for (float modifier : mvRemovedAttackDamageModifiers)
	{
		change -= (modifier * (float)standardAttackDamage) - standardAttackDamage;
	}
	return (int)change;
}

int CharacterSnapshot::getHealthCapacityModifierChange(const int healthCapacity) const
{
	float change = 0;
	for (std::pair<float, int> modifier : mvAddedHealthCapacityModifiers)
	{
		change += modifier.first * healthCapacity;
	}
	for (float modifier : mvRemovedHealthCapacityModifiers)
	{
		change -= modifier * healthCapacity;
	}
	return (int)change;
}

int CharacterSnapshot::getDefenseCapacityModifierChange(const int defenseCapacity) const
{
	float change = 0;
	for (std::pair<float, int> modifier : mvAddedDefenseCapacityModifiers)
	{
		change += modifier.first * (float)defenseCapacity;
	}
	for (float modifier : mvRemovedDefenseCapacityModifiers)
	{
		change -= modifier * (float)defenseCapacity;
	}
	return (int)change;
}


bool CharacterSnapshot::operator==(const CharacterSnapshot& other) const
{
	return mState == other.mState && mSpawned == other.mSpawned && mDied == other.mDied && mRevived == other.mRevived && mSurrendered == other.mSurrendered
		&& mHealthChange == other.mHealthChange && mDefenseChange == other.mDefenseChange && mStunChange == other.mStunChange
		&& mBaseAttackDamageChange == other.mBaseAttackDamageChange && mBaseHealthCapacityChange == other.mBaseHealthCapacityChange && mBaseDefenseCapacityChange == other.mBaseDefenseCapacityChange
		&& hasSameContents(mvAddedAttackDamageModifiers, other.mvAddedAttackDamageModifiers) && hasSameContents(mvAddedHealthModifiers, other.mvAddedHealthModifiers)
		&& hasSameContents(mvAddedHealthCapacityModifiers, other.mvAddedHealthCapacityModifiers) && hasSameContents(mvAddedDefenseCapacityModifiers, other.mvAddedDefenseCapacityModifiers)
		&& hasSameContents(mvRemovedAttackDamageModifiers, other.mvRemovedAttackDamageModifiers) && hasSameContents(mvRemovedHealthModifiers, other.mvRemovedHealthModifiers)
		&& hasSameContents(mvRemovedHealthCapacityModifiers, other.mvRemovedHealthCapacityModifiers) && hasSameContents(mvRemovedDefenseCapacityModifiers, other.mvRemovedDefenseCapacityModifiers)
		&& mRageChange == other.mRageChange && mEnrageChange == other.mEnrageChange && mAttackedThisTurn == other.mAttackedThisTurn && mWasAttackedInTurn == other.mWasAttackedInTurn;
}

bool CharacterSnapshot::operator!=(const CharacterSnapshot& other) const { return !(*this == other); }



bool ActionSnapshot::operator==(const ActionSnapshot& other) const { return mCooldownChange == other.mCooldownChange && mUsesChange == other.mUsesChange && mConsecUsesChange == other.mConsecUsesChange; }

bool ActionSnapshot::operator!=(const ActionSnapshot& other) const { return !(*this == other); }


bool CombatMovementManagerSnapshot::operator==(const CombatMovementManagerSnapshot& other) const { return mTickedActionBehaviors == other.mTickedActionBehaviors && mMovedTiles == other.mMovedTiles && mpCurTile == other.mpCurTile; }

bool CombatMovementManagerSnapshot::operator!=(const CombatMovementManagerSnapshot& other) const { return !(*this == other); }