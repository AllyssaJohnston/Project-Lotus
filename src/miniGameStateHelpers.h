#pragma once
#include <SDL3/SDL.h>
#include <vector>
#include <stack>
#include <algorithm>

#include "tile.h"
#include "tileCoords.h"
#include "combatCharacter.h"
#include "miniGameWorldData.h"
#include "settingsManager.h"
#include "loggingManager.h"

class MiniGameStateData
{
private:
    CombatCharacter* mpCharacter = nullptr;
    int              mCharacterIndex = -1;
public:
    Tile* mpTileToMoveTo    = nullptr;
    Tile* mpTileLastMovedTo = nullptr;

    EMiniGameStateAction        mActionPlan         = EMiniGameStateAction_INVALID;
    std::vector <Tile*>         mvpTilesToAttack;
    Action*                     mpCurAttack         = nullptr;
    ECombatActionCategoryType   mActionCategory     = ECombatActionCategoryType_INVALID;
    EDirection                  mCurAttackDirection = EDirection_INVALID;

    ECombatCharacterType mTargetCharacterType = ECombatCharacterType_INVALID;
    CombatCharacter* mpTargetCharacter = nullptr;

    std::string  mDebugLine  = " ";

    EMiniGameState mNextMiniGameState      = EMiniGameState_INVALID;
    EMiniGameState mPostBufferGameState    = EMiniGameState_INVALID;

    int  mTicks = 0;
    int  mTicksBeforeAction = 50;
    bool mTickYet       = false;
    bool mNeedToReset   = false;

    ~MiniGameStateData();

    CombatCharacter* getCharacter() const;

    int getCharacterIndex() const;

    void setCharacter(CombatCharacter* pCharacter, const int index);

    void reset();
};

struct MiniGameStateManagerData
{
    EMiniGameState      mLastFrameStateEnum = EMiniGameState_INVALID;
    EMiniGameState	    mCurStateEnum = EMiniGameState_PLAYER_WAIT_FOR_MOVE_INPUT;
    MiniGameStateData   mStateData = MiniGameStateData();
    std::stack<std::pair<EMiniGameState, MiniGameStateData>> msPreviousStateDatas;
    std::stack<std::vector<CombatCharacter>> msvPreTickCharacters;
    std::stack<int>                          msRoundNum;
    int mTicksSinceUndo = 0;
};

std::vector <Tile*> getPlayableTiles(const CombatCharacter& curCharacter, const Grid& grid, const CombatManager& combatManager);

std::vector <Tile*> returnTilesFromActionWithCharactersOnThem(const CombatManager& combatManager, const Grid& grid, const Tile* const pReferenceTile, const Action& curAction, const EDirection direction);

Tile* returnTileFromAttackWithLowestHealthPlayer(const CombatManager& combatManager, const Grid& grid, const Tile* const pReferenceTile, const Action& curAttack, const EDirection direction);

std::vector <Tile*> returnEncirclingTiles(const CombatCharacter& target, const std::vector<Tile*>& vpAllPossibleMoveTiles, const bool idealRangeFromPlayer, const bool margin);

std::vector<CombatCharacter*> findEncircling(const CombatManager& combatManager, const CombatCharacter& curEnemy, const CombatCharacter& target, const float idealRangeFromPlayer, const float margin);

Tile* encircle(const std::vector<Tile*>& vpCircleTiles, const std::vector<CombatCharacter*>& vpPackMembers, const float idealRangeFromPack);

Tile* tileShortestDistanceAway(const std::vector<Tile*>& vpMoveTiles, const CombatCharacter& curEnemy);


bool tileInAttackRange(const Action& attack, const EDirection attackDirection, const Grid& grid, const Tile* const pGivenTile, const Tile* const pTileToAttackFrom);

std::vector <Tile*> returnTilesWithoutCharacters(const CombatManager& pCombatManager, const std::vector <Tile*>& vpListOfTiles);



std::string getCharacterChangesString(const CombatManager& combatManager, const std::vector<CombatCharacter>& vpreTickCharacters);




void setUpForBufferState(CombatManager& combatManager, MiniGameStateData& data);

EMiniGameState getPostBufferState(const CombatCharacter& character);


bool buildNextLevel(const MiniGameWorldData& worldData, const LevelData& nextLevelData);