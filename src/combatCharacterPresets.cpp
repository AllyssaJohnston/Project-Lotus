#include "combatCharacterPresets.h"

void CombatCharacterPreset::setMove(const ECombatActionGridPattern type, const int num, const int out)
{
    mMoveType = type;
    mMoveNum = num;
    mMoveOut = out;
}

// LOTUS
LotusCombatPreset::LotusCombatPreset() : CombatCharacterPreset()
{
    mType = ECombatCharacterType_PLAYER;
    mSpecies = ECombatCharacterSpecies_LOTUS;
    mName = "LOTUS";

    // OVERHEAD STRIKE
    Action attack1 = Action(ECombatActionGridPattern_CROSS,     ECombatCharacterType_ENEMY, 1, 0, ECombatActionCategoryType_ATTACK, 1.0f, 0.0f, 1, "Overhead Strike");
    attack1.mvCharacterTileSpecialEffects.push_back(SpecialEffectStun(1));
    mvActions.push_back(attack1);

    // CUT
    Action attack2 = Action(ECombatActionGridPattern_CROSS,     ECombatCharacterType_ENEMY, 1, 0, ECombatActionCategoryType_ATTACK, .67f, 0.0f, 0, "Cut");
    mvActions.push_back(attack2);

    // SWORD SWIPE
    Action attack3 = Action(ECombatActionGridPattern_SQUARE,    ECombatCharacterType_ENEMY, 1, 0, ECombatActionCategoryType_ATTACK, 0.5f, 0.0f, 0, "Sword Swipe");
    attack3.mNumTilesAffected = ECombatNumTilesRange_DIRECTION;
    mvActions.push_back(attack3);

    mHealAmount = 6;

    setMove(ECombatActionGridPattern_CROSS, 2, 0);

    mAttackDamage       = 12;
    mHealthCapacity     = 30;
    mDefenseCapacity    = 20;

    mModelFileName = "MiniGameModels/MiniGameModelsLotus.bmp";
    mIconFileName = "MiniGameUI/LotusPortrait.bmp";
}

// EZRA
EzraCombatPreset::EzraCombatPreset() : CombatCharacterPreset()
{
    mType = ECombatCharacterType_PLAYER;
    mSpecies = ECombatCharacterSpecies_EZRA;
    mName = "EZRA";

    // SUPPORT
    // ATTACK UP
    Action attack1 = Action(ECombatActionGridPattern_WHOLE_GRID, ECombatCharacterType_PLAYER, ECombatActionCategoryType_SUPPORT, 0.0f, 0.0f, 1, "Attack Up", "Increase all player attacks");
    attack1.mNumTilesAffected = ECombatNumTilesRange_ALL;
    attack1.mvGenericSpecialEffects.push_back(SpecialEffectAttackMultiplier(1.25f, INT_MAX, ECombatCharacterType_PLAYER));
    mvActions.push_back(attack1);

    // ATTACK UP ++
    Action attack2 = Action(ECombatActionGridPattern_WHOLE_GRID, ECombatCharacterType_PLAYER, ECombatActionCategoryType_SUPPORT, 0.0f, 0.0f, 0, "Attack Up ++", "Increase all player attacks");
    attack2.mNumTilesAffected = ECombatNumTilesRange_ALL;
    attack2.mvGenericSpecialEffects.push_back(SpecialEffectAttackMultiplier(1.5f, INT_MAX, ECombatCharacterType_PLAYER));
    attack2.mvGenericSpecialEffects.push_back(SpecialEffectSelfStun(1));
    mvActions.push_back(attack2);

    // DEFENSE CAPACITY UP
    Action attack3 = Action(ECombatActionGridPattern_WHOLE_GRID, ECombatCharacterType_PLAYER, ECombatActionCategoryType_SUPPORT, 0.0f, 0.0f, 0, "Defense Capacity Up", "Increase all player defense capacity");
    attack3.mNumTilesAffected = ECombatNumTilesRange_ALL;
    attack3.mvGenericSpecialEffects.push_back(SpecialEffectDefenseCapacityMultiplier(1.3f, INT_MAX, ECombatCharacterType_PLAYER));
    mvActions.push_back(attack3);

    // FULL CHARACTER HEAL
    Action attack4 = Action(ECombatActionGridPattern_WHOLE_GRID, ECombatCharacterType_PLAYER, ECombatActionCategoryType_SUPPORT, 0.0f, 0.0f, 5, "Full Heal");
    attack4.mNumTilesAffected = ECombatNumTilesRange_ONE;
    attack4.mvCharacterTileSpecialEffects.push_back(SpecialEffectFullHeal(ECombatCharacterType_PLAYER));
    mvActions.push_back(attack4);

    // ATTACKS
    // GROW ROOTS
    Action attack5 = Action(ECombatActionGridPattern_CHECKERBOARD, ECombatCharacterType_ENEMY, 2, 0, ECombatActionCategoryType_ATTACK, 1.0f, 0.0f, 0, "Grow Roots");
    attack5.mNumTilesAffected = ECombatNumTilesRange_ALL;
    mvActions.push_back(attack5);

    
    setMove(ECombatActionGridPattern_CROSS, 3, 0);

    mAttackDamage = 10;
    mHealthCapacity = 25;
    mDefenseCapacity = 25;
    mHealAmount = 10;

    mModelFileName = "MiniGameModels/Earth/MiniGameModelsEzra.bmp";
    mIconFileName = "MiniGameUI/Earth/EzraPortrait.bmp";
}


// DRAGAUR BLOSSOM
RatCombatPreset::RatCombatPreset() : CombatCharacterPreset()
{
    mType = ECombatCharacterType_ENEMY;
    mSpecies = ECombatCharacterSpecies_RAT;
    mName = "DRAGAUR";

    // SLASH
    Action attack1 = Action(ECombatActionGridPattern_SQUARE, ECombatCharacterType_PLAYER, 2, 0, ECombatActionCategoryType_ATTACK, 0.6f, 0.3f, 0, "Slash");
    attack1.mNumTilesAffected = ECombatNumTilesRange_DIRECTION;
    mvActions.push_back(attack1);

    // SPIT THORNS
    Action attack2 = Action(ECombatActionGridPattern_CROSS, ECombatCharacterType_PLAYER, 3, 1, ECombatActionCategoryType_ATTACK, 1.0f, 0.2f, 0, "Spit Thorns");
    attack2.mNumTilesAffected = ECombatNumTilesRange_ALL;
    mvActions.push_back(attack2);

    // DRAGAUR GROWL
    Action attack3 = Action(ECombatActionGridPattern_WHOLE_GRID, ECombatCharacterType_ENEMY, ECombatActionCategoryType_SUPPORT, 0.0f, 0.0f, 1, "Dragaur Growl", "Increase all enemies's attack damage");
    attack3.mNumTilesAffected = ECombatNumTilesRange_ALL;
    attack3.mvGenericSpecialEffects.push_back(SpecialEffectAttackMultiplier(1.25, 3, ECombatCharacterType_ENEMY));
    mvActions.push_back(attack3);

    mvActionBehaviors = { EActionBehavior_AGGRESSIVE_MELEE, EActionBehavior_AGGRESSIVE_MELEE, EActionBehavior_SUPPORTIVE };

    setMove(ECombatActionGridPattern_CROSS, 2, 0);

    mAttackDamage       = 8;
    mHealthCapacity     = 36;
    mDefenseCapacity    = 8;

    mModelFileName = "MiniGameModels/Earth/MiniGameModelsDragaurBlossom.bmp";
    mIconFileName = "MiniGameUI/Earth/DragaurBlossomPortrait.bmp";
}

// SHROOM VIPER
BouncyRatCombatPreset::BouncyRatCombatPreset() : CombatCharacterPreset()
{
    mType = ECombatCharacterType_ENEMY;
    mSpecies = ECombatCharacterSpecies_BOUNCY_RAT;
    mName = "SHROOM VIPER";

    // CHOMP
    Action attack1 = Action(ECombatActionGridPattern_CROSS, ECombatCharacterType_PLAYER, 2, 0, ECombatActionCategoryType_ATTACK, 1.0f, 0.2f, 0, "Chomp");
    attack1.mNumTilesAffected = ECombatNumTilesRange_ALL;
    mvActions.push_back(attack1);

    // LICK
    Action attack2 = Action(ECombatActionGridPattern_SQUARE, ECombatCharacterType_PLAYER, 1, 0, ECombatActionCategoryType_ATTACK, 0.5f, 0.1f, 0, "Lick");
    attack2.mNumTilesAffected = ECombatNumTilesRange_DIRECTION;
    mvActions.push_back(attack2);

    mvActionBehaviors = { EActionBehavior_PACT_TACTICS };

    setMove(ECombatActionGridPattern_CROSS, 3, 0);

    mAttackDamage = 8;
    mHealthCapacity = 48;
    mDefenseCapacity = 4;

    mModelFileName = "MiniGameModels/Earth/MiniGameModelsShroomViper.bmp";
    mIconFileName = "MiniGameUI/Earth/ShroomViperPortrait.bmp";
}

// FROCODILE
FrogCombatPreset::FrogCombatPreset() : CombatCharacterPreset()
{
    mType = ECombatCharacterType_ENEMY;
    mSpecies = ECombatCharacterSpecies_FROG;
    mName = "FROCODILE";

    // JUMP STRIKE
    Action attack1 = Action(ECombatActionGridPattern_CROSS, ECombatCharacterType_PLAYER, 5, 0, ECombatActionCategoryType_ATTACK, 0.6f, 0.1f, 1, "Jump Strike");
    attack1.mDamageDistanceDependent = true;
    attack1.mDamageDropOff           = .25f;
    attack1.mNumTilesAffected        = ECombatNumTilesRange_ALL;
    mvActions.push_back(attack1);

    // SPIT
    Action attack2 = Action(ECombatActionGridPattern_SQUARE, ECombatCharacterType_PLAYER, 1, 1, ECombatActionCategoryType_ATTACK, 1.0f, 0.2f, 0, "Spit");
    attack2.mNumTilesAffected = ECombatNumTilesRange_ALL;
    mvActions.push_back(attack2);

    mvActionBehaviors = { EActionBehavior_AGGRESSIVE_RANGED };

    setMove(ECombatActionGridPattern_CROSS, 3, 1);

    mAttackDamage = 5;
    mHealthCapacity = 40;
    mDefenseCapacity = 4;

    mModelFileName = "MiniGameModels/Earth/MiniGameModelsFrocodile.bmp";
    mIconFileName = "MiniGameUI/Earth/FrocodilePortrait.bmp";
}

// FROG SHROOM
BouncyFrogCombatPreset::BouncyFrogCombatPreset() : CombatCharacterPreset()
{
    mType = ECombatCharacterType_ENEMY;
    mSpecies = ECombatCharacterSpecies_BOUNCY_FROG;
    mName = "FROG SHROOM";

    // TODO JUMP (teleport)
    // 5 turn cooldown

    // CRUSH
    Action attack1 = Action(ECombatActionGridPattern_CROSS, ECombatCharacterType_PLAYER, 2, 1, ECombatActionCategoryType_ATTACK, 0.67f, 0.2f, 0, "Crush");
    attack1.mNumTilesAffected = ECombatNumTilesRange_ALL;
    mvActions.push_back(attack1);

    // CRUSH ++
    Action attack2 = Action(ECombatActionGridPattern_CROSS, ECombatCharacterType_PLAYER, 3, 0, ECombatActionCategoryType_ATTACK, 1.0f, 0.5f, 0, "Crush++");
    attack2.mNumTilesAffected = ECombatNumTilesRange_ALL;
    attack2.mCooldownAmount             = 3;
    attack2.mvCharacterTileSpecialEffects.push_back(SpecialEffect(SpecialEffectStun(1)));
    mvActions.push_back(attack2);

    mvActionBehaviors = { EActionBehavior_DEFENSIVE_MELEE };

    setMove(ECombatActionGridPattern_CROSS, 2, 1);

    mAttackDamage = 12;
    mHealthCapacity = 24;
    mDefenseCapacity = 8;

    mModelFileName = "MiniGameModels/Earth/MiniGameModelsFrogShroom.bmp";
    mIconFileName = "MiniGameUI/Earth/FrogShroomPortrait.bmp";
}

// SPIDERING
HidingRatCombatPreset::HidingRatCombatPreset() : CombatCharacterPreset()
{
    mType = ECombatCharacterType_ENEMY;
    mSpecies = ECombatCharacterSpecies_HIDING_RAT;
    mName = "SPIDERIG";

    // WEB
    Action attack1 = Action(ECombatActionGridPattern_CROSS, ECombatCharacterType_PLAYER,  2, 0, ECombatActionCategoryType_SUPPORT, 0.0f, 0.0f, 2, "Web");
    attack1.mNumTilesAffected = ECombatNumTilesRange_ONE;
    attack1.mvCharacterTileSpecialEffects.push_back(SpecialEffectStun(1));
    mvActions.push_back(attack1);

    // POISON
    Action attack2 = Action(ECombatActionGridPattern_CROSS, ECombatCharacterType_PLAYER, 1, 0, ECombatActionCategoryType_ATTACK, 1.0f, 0.2f, 2, "Poison");
    attack2.mNumTilesAffected = ECombatNumTilesRange_ONE;
    attack2.mvCharacterTileSpecialEffects.push_back(SpecialEffect(SpecialEffectPoison(2, 2)));
    mvActions.push_back(attack2);

    mvActionBehaviors = { EActionBehavior_AGGRESSIVE_MELEE, EActionBehavior_PACT_TACTICS };

    setMove(ECombatActionGridPattern_SQUARE, 1, 0);

    mAttackDamage = 6;
    mHealthCapacity = 20;
    mDefenseCapacity = 12;

    mModelFileName = "MiniGameModels/Earth/MiniGameModelsSpiderig.bmp";
    mIconFileName = "MiniGameUI/Earth/SpiderigPortrait.bmp";
}

// SEEDLING
FastRatCombatPreset::FastRatCombatPreset() : CombatCharacterPreset()
{
    mType = ECombatCharacterType_ENEMY;
    mSpecies = ECombatCharacterSpecies_FAST_RAT;
    mName = "SEEDLING";

    // Poke
    Action attack1 = Action(ECombatActionGridPattern_WHOLE_GRID, ECombatCharacterType_PLAYER, ECombatActionCategoryType_ATTACK, 1.0f, 0.2f, 0, "Poke");
    attack1.mNumTilesAffected = ECombatNumTilesRange_ONE;
    mvActions.push_back(attack1);

    // Heal
    Action attack2 = Action(ECombatActionGridPattern_WHOLE_GRID, ECombatCharacterType_ENEMY, ECombatActionCategoryType_SUPPORT, 0.0f, 0.0f, 5, "Heal friends");
    attack2.mNumTilesAffected = ECombatNumTilesRange_ONE;
    attack2.mvCharacterTileSpecialEffects.push_back(SpecialEffect(SpecialEffectHeal(15, ECombatCharacterType_ENEMY)));
    mvActions.push_back(attack2);

    // REVIVE (limit once)
    Action attack3 = Action(ECombatActionGridPattern_WHOLE_GRID, ECombatCharacterType_ENEMY, ECombatActionCategoryType_SUPPORT, 0.0f, 0.0f, 5, "Revive");
    attack3.mNumTilesAffected   = ECombatNumTilesRange_ONE;
    attack3.mActionTargetAlive = ECombatActionTargetAlive_DEAD;
    attack3.mLimit                      = 1;
    attack3.mvCharacterTileSpecialEffects.push_back(SpecialEffectRevive(ECombatCharacterType_ENEMY));
    mvActions.push_back(attack3);

    mvActionBehaviors = { EActionBehavior_SUPPORTIVE };
    //mvActionBehaviors = { EActionBehavior_DEFENSIVE_RANGED, EActionBehavior_SUPPORTIVE };

    setMove(ECombatActionGridPattern_SQUARE, 2, 0);

    mAttackDamage = 2;
    mHealthCapacity = 24;
    mDefenseCapacity = 6;

    mModelFileName = "MiniGameModels/Earth/MiniGameModelsSeedling.bmp";
    mIconFileName = "MiniGameUI/Earth/SeedlingPortrait.bmp";
}

