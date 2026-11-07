#pragma once
#include <SDL3/SDL.h>
#include <vector>
#include <stack>
#include <algorithm>

#include "tile.h"
#include "combatCharacter.h"
#include "combatCharacterHelpers.h"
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
    std::vector <Tile*>         mvpTilesToAttack    = {};
    Action*                     mpCurAttack         = nullptr;
    ECombatActionCategoryType   mActionCategory     = ECombatActionCategoryType_INVALID;
    EDirection                  mCurAttackDirection = EDirection_INVALID;
    int                         mNumReachableCharacters = 0;

    ECombatCharacterType mTargetCharacterType = ECombatCharacterType_INVALID;
    CombatCharacter* mpTargetCharacter = nullptr;

    std::string  mDebugLine  = " ";

    EMiniGameState mNextMiniGameState      = EMiniGameState_INVALID;
    EMiniGameState mPostBufferGameState    = EMiniGameState_INVALID;

    int  mTicks = 0;
    int  mTicksBeforeAction = 50;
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
    std::stack<std::pair<EMiniGameState, MiniGameStateData>> msPreviousStateDatas = {};
    //std::stack<std::vector<CombatCharacter>> msvPreTickCharacters           = {};
    std::stack<std::vector<FullCharacterSnapshot>> msvPreTickCharacters2    = {};
    std::stack<int> msRoundNum  = {};
    int mTicksSinceUndo         { 0 };
};

struct MouseObjects
{
    Tile* mpMouseTile = nullptr;
    CombatCharacter* mpMouseCharacter = nullptr; // what is currently under the mouse
    std::chrono::time_point<std::chrono::steady_clock> mCharacterEnter = std::chrono::high_resolution_clock::now();
    CombatCharacter* mpLastValidMouseCharacter = nullptr; // last mouse character hovered over, even if mouse is not hovering over a character right now
    std::chrono::time_point<std::chrono::steady_clock> mLastValidCharacterEnter = std::chrono::high_resolution_clock::now();

    ~MouseObjects();

    void reset();
};

std::vector <Tile*> getPlayableMoveTiles(const CombatCharacter& curCharacter, const Grid& grid, const CombatManager& combatManager);

std::vector<Tile*> getActionTiles(const CombatManager& combatManager, const Grid& grid, const Tile& refTile, const Action& action, EDirection& outDirection, const Pattern& visionPattern);

std::vector <Tile*> returnTilesFromActionWithCharactersOnThem(const CombatManager& combatManager, const Grid& grid, const Tile& tileToActionFrom, const Tile& tileToVisionFrom, const Action& curAction, EDirection direction, const Pattern& visionPattern);
std::vector <Tile*> returnTilesFromActionWithCharactersOnThem(const CombatManager& combatManager, const Grid& grid, const Tile& refTile, const Action& curAction, EDirection direction, const Pattern& visionPattern);


Tile* returnTileFromAttackWithLowestHealthCharacter(const CombatManager& combatManager, const Grid& grid, const Tile& tileToActionFrom, const Tile& tileToVisionFrom, const Action& curAction, const EDirection direction, const Pattern& visionPattern);
Tile* returnTileFromAttackWithLowestHealthCharacter(const CombatManager& combatManager, const Grid& grid, const Tile& refTile, const Action& curAction, const EDirection direction, const Pattern& visionPattern);


CombatCharacter* getClosestCharacterType(const CombatManager& combatManager, const Tile& refTile, const ECombatCharacterType characterType, float& outDist);

Tile* tileShortestDistanceAway(const std::vector<Tile*>& vpMoveTiles, const CombatCharacter& curEnemy);

bool onSafeTile(const std::vector<CombatCharacter*> pAllCharacters, const CombatCharacter& curCharacter, const Tile& tileToTest, const Grid& grid);

std::vector <Tile*> returnTilesWithoutCharacters(const CombatManager& pCombatManager, const std::vector <Tile*>& vpListOfTiles);

// tile needs to be at least rangeFromPack away from packMembers
bool encirclingTile(const std::vector<CombatCharacter*> vpPackMembers, const float rangeFromPack, const Tile& tile);

std::vector<bool> wallsSeen(const Grid& grid, const std::vector<Tile*>& vpVisionTiles);



EMiniGameState getPostBufferState(const CombatCharacter& character);


bool buildNextLevel(const MiniGameWorldData& worldData, const LevelData& nextLevelData);