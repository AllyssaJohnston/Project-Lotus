#pragma once
#include <set>
#include "Character/combatCharacter.h"
#include "Tile/tile.h"
#include "combatHelpers.h"
#include "Attack/combatAttack.h"

class MiniGameStateData
{
private:
    CombatCharacter* mpCharacter = nullptr;
    int              mCharacterIndex = -1;
public:
    Tile* mpTileToMoveTo = nullptr;
    Tile* mpTileLastMovedTo = nullptr;

    EMiniGameStateAction        mActionPlan = EMiniGameStateAction_INVALID;
    std::vector <Tile*>         mvpTilesToAttack = {};
    Action*                     mpCurAttack = nullptr;
    ECombatActionCategoryType   mActionCategory = ECombatActionCategoryType_INVALID;
    EDirection                  mCurAttackDirection = EDirection_INVALID;
   
    CombatCharacter* mpFocalCharacter = nullptr;
    std::vector<Tile*> mvpCombinedCharacterVisionRangeTiles{};

    ECombatCharacterType mTargetCharacterType = ECombatCharacterType_INVALID;
    CombatCharacter* mpTargetCharacter = nullptr;

    std::string  mDebugLine = " ";

    EMiniGameState mNextMiniGameState = EMiniGameState_INVALID;
    EMiniGameState mPostBufferGameState = EMiniGameState_INVALID;

    int  mTicks = 0;
    int  mTicksBeforeAction = 50;
    bool mNeedToReset = false;

    ~MiniGameStateData();

    CombatCharacter* getCharacter() const;

    int getCharacterIndex() const;

    void setCharacter(CombatCharacter* pCharacter, const int index);

    void reset();
};