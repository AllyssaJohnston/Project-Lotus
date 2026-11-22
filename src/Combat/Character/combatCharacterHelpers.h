#pragma once
#include <vector>
#include "Tile/tile.h"

struct CharacterSnapshot
{
    ECombatCharacterState mState{ ECombatCharacterState_NOT_STARTED };
    bool mSpawned{      false };
    bool mDied{         false };
    bool mRevived{      false };
    bool mSurrendered{  false };

    int mHealthChange{  0 };
    int mDefenseChange{ 0 };
    int mStunChange{    0 };

    int mBaseAttackDamageChange{    0 };
    int mBaseHealthCapacityChange{  0 };
    int mBaseDefenseCapacityChange{ 0 };

    std::vector<float>  mvAddedAttackDamageModifiers{};
    std::vector<int>    mvAddedHealthModifiers{};
    std::vector<float>  mvAddedHealthCapacityModifiers{};
    std::vector<float>  mvAddedDefenseCapacityModifiers{};

    std::vector<float>  mvRemovedAttackDamageModifiers{};
    std::vector<int>    mvRemovedHealthModifiers{};
    std::vector<float>  mvRemovedHealthCapacityModifiers{};
    std::vector<float>  mvRemovedDefenseCapacityModifiers{};

    std::vector<std::pair<float, int>>  mvAttackDamageModifiersPreTick{};
    std::vector<std::pair<int, int>>    mvHealthModifiersPreTick{};
    std::vector<std::pair<float, int>>  mvHealthCapacityModifiersPreTick{};
    std::vector<std::pair<float, int>>  mvDefenseCapacityModifiersPreTick{};

    int mRageChange{    0 };
    bool mEnrageChange{ false };

    bool mAttackedThisTurn{     false };
    bool mWasAttackedInTurn{    false };
    bool mFriendDied{           false };

    bool didHealthModifierChange() const;

    bool didAttackDamageModifierChange() const;

    bool didHealthCapacityModifierChange() const;

    bool didDefenseCapacityModifierChange() const;

    int getAttackDamageModifierChange(const int standardAttackDamage) const;

    int getHealthCapacityModifierChange(const int healthCapacity) const;

    int getDefenseCapacityModifierChange(const int defenseCapacity) const;

    bool operator==(const CharacterSnapshot& other) const;
    bool operator!=(const CharacterSnapshot& other) const;
};

struct ActionSnapshot
{
    int mCooldownChange{    0 };
    int mUsesChange{        0 };
    int mConsecUsesChange{  0 };

    bool operator==(const ActionSnapshot& other) const;
    bool operator!=(const ActionSnapshot& other) const;
};

struct CombatMovementManagerSnapshot
{
    bool mTickedActionBehaviors{            false };
    bool mMovedTiles{ false };
    Tile* mpCurTile{ nullptr };

    bool operator==(const CombatMovementManagerSnapshot& other) const;
    bool operator!=(const CombatMovementManagerSnapshot& other) const;
};

struct CombatCharacterChunkMemorySnapshot
{
    std::vector<int> mvChunkMemory{};

    bool operator==(const CombatCharacterChunkMemorySnapshot& other) const;
    bool operator!=(const CombatCharacterChunkMemorySnapshot& other) const;
};

struct FullCharacterSnapshot
{
    CharacterSnapshot mCharacterSnapshot{ CharacterSnapshot() };
    CombatMovementManagerSnapshot mMovementManagerSnapshot{ CombatMovementManagerSnapshot() };
    CombatCharacterChunkMemorySnapshot mChunkMemorySnapshot{ CombatCharacterChunkMemorySnapshot() };
    std::vector<ActionSnapshot> mvActionSnapshots{};
};
