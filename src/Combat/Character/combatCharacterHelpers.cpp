#include "combatCharacterHelpers.h"

bool CharacterSnapshot::didHealthModifierChange() const { return (int)mvAddedHealthModifiers.size() > 0 || (int)mvRemovedHealthModifiers.size() > 0; }

bool CharacterSnapshot::didAttackDamageModifierChange() const { return (int)mvAddedAttackDamageModifiers.size() > 0 || (int)mvRemovedAttackDamageModifiers.size() > 0; }

bool CharacterSnapshot::didHealthCapacityModifierChange() const { return (int)mvAddedHealthCapacityModifiers.size() > 0 || (int)mvRemovedHealthCapacityModifiers.size() > 0; }

bool CharacterSnapshot::didDefenseCapacityModifierChange() const { return (int)mvAddedDefenseCapacityModifiers.size() > 0 || (int)mvRemovedDefenseCapacityModifiers.size() > 0; }

int CharacterSnapshot::getAttackDamageModifierChange(const int standardAttackDamage) const
{
	float preTickWithModifier = (float)standardAttackDamage;
	for (const std::pair<float, int>& modifier : mvAttackDamageModifiersPreTick)
	{
		preTickWithModifier += (modifier.first * (float)standardAttackDamage) - (float)standardAttackDamage;
	}

	float curTickWithModiifer = preTickWithModifier;
	for (const float& modifier : mvAddedAttackDamageModifiers)
	{
		curTickWithModiifer += (modifier * (float)standardAttackDamage) - (float)standardAttackDamage;
	}
	for (const float& modifier : mvRemovedAttackDamageModifiers)
	{
		curTickWithModiifer -= (modifier * (float)standardAttackDamage) - (float)standardAttackDamage;
	}
	return (int)curTickWithModiifer - (int)preTickWithModifier;
}

int CharacterSnapshot::getHealthCapacityModifierChange(const int healthCapacity) const
{
	float preTickWithModifier = (float)healthCapacity;
	for (const std::pair<float, int>& modifier : mvHealthCapacityModifiersPreTick)
	{
		preTickWithModifier += (modifier.first * (float)healthCapacity) - (float)healthCapacity;
	}

	float curTickWithModiifer = preTickWithModifier;
	for (const float& modifier : mvAddedHealthCapacityModifiers)
	{
		curTickWithModiifer += (modifier * healthCapacity) - (float)healthCapacity;
	}
	for (const float& modifier : mvRemovedHealthCapacityModifiers)
	{
		curTickWithModiifer -= modifier * healthCapacity - (float)healthCapacity;
	}
	return (int)curTickWithModiifer - (int)preTickWithModifier;
}

int CharacterSnapshot::getDefenseCapacityModifierChange(const int defenseCapacity) const
{
	float preTickWithModifier = (float)defenseCapacity;
	for (const std::pair<float, int>& modifier : mvDefenseCapacityModifiersPreTick)
	{
		preTickWithModifier += (modifier.first * (float)defenseCapacity) - (float)defenseCapacity;
	}

	float curTickWithModiifer = preTickWithModifier;
	for (const float& modifier : mvAddedDefenseCapacityModifiers)
	{
		curTickWithModiifer += (modifier * (float)defenseCapacity) - (float)defenseCapacity;
	}
	for (const float& modifier : mvRemovedDefenseCapacityModifiers)
	{
		curTickWithModiifer -= (modifier * (float)defenseCapacity) - (float)defenseCapacity;
	}
	return (int)curTickWithModiifer - (int)preTickWithModifier;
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
		&& mRageChange == other.mRageChange && mEnrageChange == other.mEnrageChange && mAttackedThisTurn == other.mAttackedThisTurn && mWasAttackedInTurn == other.mWasAttackedInTurn && mFriendDied == other.mFriendDied;
}

bool CharacterSnapshot::operator!=(const CharacterSnapshot& other) const { return !(*this == other); }



bool ActionSnapshot::operator==(const ActionSnapshot& other) const { return mCooldownChange == other.mCooldownChange && mUsesChange == other.mUsesChange && mConsecUsesChange == other.mConsecUsesChange; }

bool ActionSnapshot::operator!=(const ActionSnapshot& other) const { return !(*this == other); }



bool CombatMovementManagerSnapshot::operator==(const CombatMovementManagerSnapshot& other) const { return mTickedActionBehaviors == other.mTickedActionBehaviors && mMovedTiles == other.mMovedTiles && mpCurTile == other.mpCurTile; }

bool CombatMovementManagerSnapshot::operator!=(const CombatMovementManagerSnapshot& other) const { return !(*this == other); }




bool CombatCharacterChunkMemorySnapshot::operator==(const CombatCharacterChunkMemorySnapshot& other) const { return mvChunkMemory == other.mvChunkMemory; }

bool CombatCharacterChunkMemorySnapshot::operator!=(const CombatCharacterChunkMemorySnapshot& other) const { return !(*this == other); }