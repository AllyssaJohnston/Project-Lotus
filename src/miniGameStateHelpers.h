#pragma once
#include <SDL3/SDL.h>
#include <vector>
#include <stack>

#include "tile.h"
#include "tileCoords.h"
#include "combatCharacter.h"
#include "miniGameWorldData.h"
#include "settingsManager.h"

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
    Attack*                     mpCurAttack         = nullptr;
    ECombatAttackCategoryType   mAttackCategory     = ECombatAttackCategoryType_INVALID;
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

Tile* getMostAggressiveTile(const std::vector <Tile*>& vpAllPossibleMoveTiles, const CombatManager& combatManager, const Grid& grid, CombatCharacter& curEnemy, const bool melee);

Tile* getMostDefensiveTile(const std::vector <Tile*>& vpAllPossibleMoveTiles, const CombatManager& combatManager, const Grid& grid, const CombatCharacter& curEnemy, const bool melee);

Tile* getPactTacticsTile(const std::vector <Tile*>& vpAllPossibleMoveTiles, const CombatManager& combatManager, const Grid& grid, const CombatCharacter& curEnemy);

Tile* getMostSupportiveTile(const std::vector <Tile*>& vpAllPossibleMoveTiles, const CombatManager& combatManager, const Grid& grid, CombatCharacter& curEnemy);



Tile* getMostDamageTile(const std::vector <Tile*>& vpAllPossibleMoveTiles, const CombatManager& combatManager, const Grid& grid, CombatCharacter& curEnemy, const bool melee);

Tile* moveCloserToPlayer(const std::vector <Tile*>& vpAllPossibleMoveTiles, const CombatManager& combatManager, const CombatCharacter& curEnemy);

Tile* moveAwayToPlayer(const std::vector <Tile*>& vpAllPossibleMoveTiles, const CombatManager& combatManager, const CombatCharacter& curEnemy);



std::vector <Tile*> returnTilesFromAttackWithPlayersOnThem(const CombatManager& combatManager, const Grid& grid, const Tile* const pReferenceTile, const Attack& curAttack, const EDirection direction);
std::vector <Tile*> returnTilesFromAttacksWithPlayersOnThem(const CombatManager& combatManager, const Grid& grid, const Tile* const pReferenceTile, const std::vector<Attack>& vAttacks, const EDirection direction);

std::vector<Tile*> returnTilesFromSupportiveAttack(const CombatManager& combatManager, const Grid& grid, const Tile* const pReferenceTile, const std::vector<Attack>& attacks, const EDirection direction);
std::vector<Tile*> returnTilesFromSupportiveAttack(const CombatManager& combatManager, const Grid& grid, const Tile* const pReferenceTile, const Attack& curAttack, const EDirection direction);


Tile* returnTileFromAttackWithLowestHealthPlayer(const CombatManager& combatManager, const Grid& grid, const Tile* const pReferenceTile, const Attack& curAttack, const EDirection direction);


bool tileInAttackRange(const Attack& attack, const EDirection attackDirection, const Grid& grid, const Tile* const pGivenTile, const Tile* const pTileToAttackFrom);

std::vector <Tile*> returnTilesWithoutCharacters(const CombatManager& pCombatManager, const std::vector <Tile*>& vpListOfTiles);



std::string getCharacterChangesString(const CombatManager& combatManager, const std::vector<CombatCharacter>& vpreTickCharacters);




void setUpForBufferState(CombatManager& combatManager, MiniGameStateData& data);

EMiniGameState getPostBufferState(const CombatCharacter& character);


bool buildNextLevel(const MiniGameWorldData& worldData, const LevelData& nextLevelData);