#pragma once
#include <string>
#include <SDL3/SDL.h>
#include "helpers.h"

std::string createTileName(const int row, const int col);

// state
enum EMiniGameStateAction
{
    EMiniGameStateAction_INVALID = -1,
    EMiniGameStateAction_NONE,
    EMiniGameStateAction_MOVE,
    EMiniGameStateAction_ATTACK,
    EMiniGameStateAction_DEFEND,
    EMiniGameStateAction_HEAL,
    EMiniGameStateAction_PASS,
    EMiniGameStateAction_MAX
};

// shape on the board
enum ECombatActionGridPattern
{
    ECombatActionGridPattern_INVALID = -1,
    ECombatActionGridPattern_NONE,
    ECombatActionGridPattern_SQUARE,
    ECombatActionGridPattern_CROSS,
    ECombatActionGridPattern_CHECKERBOARD,
    ECombatActionGridPattern_CIRCLE,
    ECombatActionGridPattern_WHOLE_GRID,
    ECombatActionGridPattern_MAX
};

// style of targeting on board
enum ECombatNumTilesRange
{
    ECombatNumTilesRange_INVALID = -1,
    ECombatNumTilesRange_ONE,
    ECombatNumTilesRange_DIRECTION,
    ECombatNumTilesRange_ALL,
    ECombatNumTilesRange_MAX
};

// special effects
enum ECombatSpecialEffectTypes
{
    ECombatSpecialEffectTypes_INVALID = -1,
    ECombatSpecialEffectTypes_NONE,
    ECombatSpecialEffectTypes_STUN,
    ECombatSpecialEffectTypes_LOSE_TURN,
    ECombatSpecialEffectTypes_ATTACK_MULTIPLIER,
    ECombatSpecialEffectTypes_DEFENSE_CAPACITY_MULTIPLIER,
    ECombatSpecialEffectTypes_HEALTH_CAPACITY_MULTIPLIER,
    ECombatSpecialEffectTypes_HEAL,
    ECombatSpecialEffectTypes_FULL_HEAL,
    ECombatSpecialEffectTypes_POISON,
    ECombatSpecialEffectTypes_REVIVE,
    ECombatSpecialEffectTypes_MAX
};

// attack vs support
enum ECombatActionCategoryType
{
    ECombatActionCategoryType_INVALID = -1,
    ECombatActionCategoryType_ATTACK,
    ECombatActionCategoryType_SUPPORT,
    ECombatActionCategoryType_MAX
};

// character type targeting
enum ECombatCharacterType
{
    ECombatCharacterType_INVALID = -1,
    ECombatCharacterType_CHARACTER,
    ECombatCharacterType_PLAYER,
    ECombatCharacterType_ENEMY,
    ECombatCharacterType_MAX
};

enum ECombatCharacterState
{
    ECombatCharacterState_INVALID = -1,
    ECombatCharacterState_NOT_STARTED,
    ECombatCharacterState_ALIVE,
    ECombatCharacterState_DEAD,
    ECombatCharacterState_SURRENDERED,
    ECombatCharacterState_MAX
};

// mouse on tile?
enum ECombatTileMode
{
    ECombatTileMode_INVALID = -1,
    ECombatTileMode_NOT_SELECTED,
    ECombatTileMode_SELECTED,
    ECombatTileMode_HIGHLIGHTED,
    ECombatTileMode_MAX
};

// enemy action behavior
enum EActionBehavior
{
    EActionBehavior_INVALID = -1,
    EActionBehavior_AGGRESSIVE_MELEE,
    EActionBehavior_AGGRESSIVE_RANGED,
    EActionBehavior_DEFENSIVE_MELEE,
    EActionBehavior_DEFENSIVE_RANGED,
    EActionBehavior_PACT_TACTICS,
    EActionBehavior_SUPPORTIVE,
    EActionBehavior_CURIOUS,
    EActionBehavior_LONER,
    EActionBehavior_MAX
};

// tile elemental modifier properities
enum ECombatTileElementModifier
{
    ECombatTileElementModifier_INVALID = -1,
    ECombatTileElementModifier_NONE,
    ECombatTileElementModifier_EARTH,
    ECombatTileElementModifier_FIRE,
    ECombatTileElementModifier_WATER,
    ECombatTileElementModifier_AIR,
    ECombatTileElementModifier_LIGHT,
    ECombatTileElementModifier_DARK,
    ECombatTileElementModifier_MAX
};

// tile combat attribute modifier properties
enum ECombatTileAttributeModifier
{
    ECombatTileAttributeModifier_INVALID = -1,
    ECombatTileAttributeModifier_NONE,
    ECombatTileAttributeModifier_ATTACK,
    ECombatTileAttributeModifier_DEFENSE,
    ECombatTileAttributeModifier_HEALTH,
    ECombatTileAttributeModifier_STUN,
    ECombatTileAttributeModifier_HIDE,
    ECombatTileAttributeModifier_POISON,
    ECombatTileAttributeModifier_MAX
};

// tile behavior properties
enum ECombatTileBehaviorType
{
    ECombatTileBehaviorType_INVALID = -1,
    ECombatTileBehaviorType_NORMAL,
    ECombatTileBehaviorType_IMPASSABLE,
    ECombatTileBehaviorType_TELEPORTER,
    ECombatTileBehaviorType_BURNING,
    ECombatTileBehaviorType_ICY,
    ECombatTileBehaviorType_GUSTY,
    ECombatTileBehaviorType_GLOWING,
    ECombatTileBehaviorType_MAX
};

struct GameOverStats
{
    bool mGameOver{ false };
    bool mWonGame{ false };
};

struct Pattern
{
    const ECombatActionGridPattern mPatternType;
    const int mPatternSize;
    const int mPatternOut;

    Pattern(const ECombatActionGridPattern patternType, const int patternSize, const int patternOut);

    bool operator== (const Pattern& other) const;

    bool operator!= (const Pattern& other) const;

    bool operator< (const Pattern& other) const;
};




bool characterTypeFit(const ECombatCharacterType targetType, const ECombatCharacterState targetState, const ECombatCharacterType givenCharacterType, const ECombatCharacterState givenCharacterState);

std::string returnDescriptionOfGridPattern(const Pattern& pattern);

std::string returnDescriptionCharacterAction(const ECombatNumTilesRange numTiles, const ECombatCharacterType targetType);

std::string getActionBehaviorString(const EActionBehavior attackBehavior);