#pragma once
#include <SDL3/SDL.h>
#include <vector>
#include <stack>
#include <algorithm>

#include "Tile/tile.h"
#include "Character/combatCharacter.h"
#include "Character/combatCharacterHelpers.h"
#include "miniGameWorldData.h"
#include "settingsManager.h"
#include "loggingManager.h"

struct MouseObjects
{
    Tile* mpMouseTile = nullptr;
    Tile* mpTooltipTile = nullptr;
    std::chrono::time_point<std::chrono::steady_clock> mTileEnter = std::chrono::high_resolution_clock::now();
    Tile* mpLastValidTile = nullptr; // last mouse tile hovered over, even if mouse is not hovering over a tile right now
    std::chrono::time_point<std::chrono::steady_clock> mLastValidTileEnter = std::chrono::high_resolution_clock::now();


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


bool inPlayerVisionRange(const CombatCharacter& characterToSee, const CombatManager& combatManager, const Grid& grid);


void updateChunksSeen(CombatCharacter& character, const Grid& grid);

int distToWall(const Tile* pTile, const Grid& grid);

float distFromOtherEnemies(const CombatCharacter& curEnemy, const Tile& refTile, const CombatManager& combatManager);


std::string getExplanationOfMoveString(const CombatCharacter& movingCharacter, CombatCharacter* pTargetCharacter, const Tile& tileMovedTo, bool visible);


void changeGridFocalPoint(CombatManager& combatManager, Grid& grid, CombatCharacter& focalCharacter, std::vector<Tile*>& vpPlayerVisionTiles);


EMiniGameState getPostBufferState(const CombatCharacter& character);


bool buildNextLevel(const MiniGameWorldData& worldData, const LevelData& nextLevelData);