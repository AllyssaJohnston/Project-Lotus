#include "modifiedTestCombatCharacterPresets.h"

// modified draguar blossom
StatusRatCombatPreset::StatusRatCombatPreset() : CombatCharacterPreset(Pattern(ECombatActionGridPattern_CROSS, 2, 0))
{
    mType = ECombatCharacterType_ENEMY;
    mSpecies = ECombatCharacterSpecies_RAT;
    mName = "STATUS DRAGAUR";

    // DRAGAUR GROWL
    Action attack3 = Action(Pattern(ECombatActionGridPattern_WHOLE_GRID, 0, 0), ECombatCharacterType_ENEMY, ECombatActionCategoryType_SUPPORT, 0.0f, 0.0f, 0, "Dragaur Growl", "Increase all enemies's attack damage");
    attack3.mNumTilesAffected = ECombatNumTilesRange_ALL;
    attack3.mvGenericSpecialEffects.push_back(SpecialEffectAttackMultiplier(1.25, 3, ECombatCharacterType_ENEMY));
    mvActions.push_back(attack3);

    mvActionBehaviors = { EActionBehavior_SUPPORTIVE };

    mAttackDamage = 8;
    mHealthCapacity = 36;
    mDefenseCapacity = 8;

    mModelFileName = "MiniGameModels/Earth/MiniGameModelsDragaurBlossom.bmp";
    mIconFileName = "MiniGameUI/Earth/DragaurBlossomPortrait.bmp";
}