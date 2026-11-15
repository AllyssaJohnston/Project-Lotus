#pragma once
#include <string>
#include <vector>
#include <map>
#include <chrono>
#include <SDL3/SDL.h>
#include <algorithm>

enum EDirection 
{
	EDirection_INVALID = -1,
	EDirection_LEFT, EDirection_RIGHT,
	EDirection_UP,   EDirection_DOWN,
	EDirection_NONE, EDirection_ALL,
	EDirection_MAX
};

std::string directionToString(EDirection dir);



enum EGameState
{
	EGameState_INVALID = -1,
	EGameState_PLAY,
	EGameState_PLAY_MINI_GAME,
	EGameState_MENU,
	EGameState_GAME_LOAD,
	EGameState_MAX
};

enum EMiniGameState
{
	EMiniGameState_INVALID = -1,
	EMiniGameState_PLAYER_WAIT_FOR_MOVE_INPUT,
	EMiniGameState_PLAYER_MOVE_CHARACTER,
	EMiniGameState_PLAYER_WAIT_FOR_ACTION_INPUT,
	EMiniGameState_PLAYER_WAIT_FOR_ATTACK_OPTION_INPUT,
	EMiniGameState_PLAYER_WAIT_FOR_ATTACK_DIRECTION_INPUT,
	EMiniGameState_PLAYER_WAIT_FOR_ATTACK_TILE_INPUT,
	EMiniGameState_PLAYER_WAIT_FOR_ATTACK_CHARACTER_INPUT,
	EMiniGameState_PLAYER_COMPLETE_ACTION_ATTACK,
	EMiniGameState_PLAYER_COMPLETE_ACTION_DEFEND,
	EMiniGameState_PLAYER_COMPLETE_ACTION_HEAL,
	EMiniGameState_ENEMY_MOVE_CHARACTER,
	EMiniGameState_ENEMY_TAKE_ACTION,
	EMiniGameState_CHARACTER_STUNNED,
	EMiniGameState_BUFFER,
	EMiniGameState_EXIT,
	EMiniGameState_MAX
};

static const std::vector<EMiniGameState> vAllMiniStates = { EMiniGameState_PLAYER_WAIT_FOR_MOVE_INPUT, EMiniGameState_PLAYER_MOVE_CHARACTER, EMiniGameState_PLAYER_WAIT_FOR_ACTION_INPUT,
		EMiniGameState_PLAYER_WAIT_FOR_ATTACK_OPTION_INPUT, EMiniGameState_PLAYER_WAIT_FOR_ATTACK_DIRECTION_INPUT, EMiniGameState_PLAYER_WAIT_FOR_ATTACK_TILE_INPUT,
		EMiniGameState_PLAYER_WAIT_FOR_ATTACK_CHARACTER_INPUT, EMiniGameState_PLAYER_COMPLETE_ACTION_ATTACK, EMiniGameState_PLAYER_COMPLETE_ACTION_DEFEND, EMiniGameState_PLAYER_COMPLETE_ACTION_HEAL,
		EMiniGameState_ENEMY_MOVE_CHARACTER, EMiniGameState_ENEMY_TAKE_ACTION, EMiniGameState_CHARACTER_STUNNED, EMiniGameState_BUFFER };

bool isWaitForInput(EMiniGameState state);

bool isPlayerState(EMiniGameState state);


// Types of Hitbox Edges
enum EEntityEdgeType
{
	EEntityEdgeType_INVALID = -1,
	EEntityEdgeType_NEUTRAL,
	EEntityEdgeType_NON_EXISTENT,
	EEntityEdgeType_HAZARDOUS,
	EEntityEdgeType_SPIKEY,
	EEntityEdgeType_BURNING,
	EEntityEdgeType_ELECTRIC,
	EEntityEdgeType_SLIPPERY,
	EEntityEdgeType_STICKY,
	EEntityEdgeType_ICY,
	EEntityEdgeType_MAGNETIC,
	EEntityEdgeType_BOUNCY,
	EEntityEdgeType_MOVEABLE,
	EEntityEdgeType_CRUSHABLE,
	EEntityEdgeType_CRUMBLING,
	EEntityEdgeType_TELEPORTER,
	EEntityEdgeType_LOCKED,
	EEntityEdgeType_WEIGHT_SENSITIVE,
	EEntityEdgeType_WALL_JUMPABLE,
	EEntityEdgeType_GRABBING,
	EEntityEdgeType_MAX
};

enum EEntityCharacterTypes
{
	EEntityCharacterTypes_INVALID = -1,
	EEntityCharacterTypes_C_ENTITY,
	EEntityCharacterTypes_C_CHARACTER,
	EEntityCharacterTypes_C_PLAYER,
	EEntityCharacterTypes_E_RAT,
	EEntityCharacterTypes_E_FAST_RAT,
	EEntityCharacterTypes_E_BOUNCY_RAT,
	EEntityCharacterTypes_E_HIDING_RAT,
	EEntityCharacterTypes_E_FROG,
	EEntityCharacterTypes_E_BOUNCY_FROG,
	EEntityCharacterTypes_E_FIRE_RAT,
	EEntityCharacterTypes_E_FIRE_BAT_V,
	EEntityCharacterTypes_E_FIRE_FROG,
	EEntityCharacterTypes_E_SNAIL,
	EEntityCharacterTypes_E_SPIKEY_SNAIL,
	EEntityCharacterTypes_E_SPIKEY_SNAIL_CHAMELEON,
	EEntityCharacterTypes_E_BAT_H,
	EEntityCharacterTypes_E_BAT_V,
	EEntityCharacterTypes_E_BAT_D,
	EEntityCharacterTypes_E_HIDING_SNAIL,
	EEntityCharacterTypes_E_GRABBING_SNAIL,
	EEntityCharacterTypes_E_WALKING_FROG,
	EEntityCharacterTypes_P_STANDARD,
	EEntityCharacterTypes_P_SOLID,
	EEntityCharacterTypes_P_STICKY,
	EEntityCharacterTypes_P_ICY,
	EEntityCharacterTypes_P_MAGNETIC,
	EEntityCharacterTypes_P_ELECTRIC,
	EEntityCharacterTypes_P_BOUNCY,
	EEntityCharacterTypes_P_WALL_JUMPABLE,
	EEntityCharacterTypes_P_SPIKE,
	EEntityCharacterTypes_P_LAVA,
	EEntityCharacterTypes_P_CRUMBLING,
	EEntityCharacterTypes_P_GATE,
	EEntityCharacterTypes_P_TARGET,
	EEntityCharacterTypes_P_TARGET_GATE,
	EEntityCharacterTypes_P_PRESSURE_OPERATED_GATE,
	EEntityCharacterTypes_P_CRATE,
	EEntityCharacterTypes_P_ARMORED_CRATE,
	EEntityCharacterTypes_P_MAGNETIC_CRATE,
	EEntityCharacterTypes_P_MOVING_PLATFORM,
	EEntityCharacterTypes_P_PRESSURE_PLATE,
	EEntityCharacterTypes_P_WIND_GUST,
	EEntityCharacterTypes_PJ_PLAYER_PROJECTILE,
	EEntityCharacterTypes_PJ_ENEMY_PROJECTILE,
	EEntityCharacterTypes_C_SAVE_POINT,
	EEntityCharacterTypes_C_KEY,
	EEntityCharacterTypes_C_END_OF_LEVEL,
	EEntityCharacterTypes_C_MINI_GAME_LEVEL,
	EEntityCharacterTypes_C_LOTUS_COLLECTIBLE,
	EEntityCharacterTypes_MAX
};

enum EEntityClassTypes
{
	EEntityClassTypes_INVALID = -1,
	EEntityClassTypes_ENTITY,
	EEntityClassTypes_PLAYER,
	EEntityClassTypes_ENEMY,
	EEntityClassTypes_PLATFORM,
	EEntityClassTypes_COLLECTIBLE,
	EEntityClassTypes_PROJECTILE,
	EEntityClassTypes_MAX
};

enum EEntitySubClassTypes
{
	EEntitySubClassTypes_INVALID = -1,
	EEntitySubClassTypes_NA,
	EEntitySubClassTypes_CRATE,
	EEntitySubClassTypes_AREA_EFFECT,
	EEntitySubClassTypes_MAX
};

enum EEnemyType
{
	EEnemyType_INVALID = -1,
	EEnemyType_STANDARD,
	EEnemyType_MULTISTAGED,
	EEnemyType_MAX
};

enum EEntityCharacteristicsTypes
{
	EEntityCharacteristicsTypes_INVALID = -1,
	EEntityCharacteristicsTypes_CRUSH_RESISTENT,
	EEntityCharacteristicsTypes_SPIKE_RESISTENT,
	EEntityCharacteristicsTypes_FIRE_RESISTENT,
	EEntityCharacteristicsTypes_ELECTRICITY_RESISTENT,
	EEntityCharacteristicsTypes_MAGNETIC,
	EEntityCharacteristicsTypes_SLIPPERY,
	EEntityCharacteristicsTypes_NONE,
	EEntityCharacteristicsTypes_INVINCIBLE,
	EEntityCharacteristicsTypes_MAX
};

enum EImageRendering
{
	EImageRendering_INVALID = -1,
	EImageRendering_USE_WIDTH_AND_HEIGHT_INPUT,
	EImageRendering_GET_BEST_IMAGE_RATIO,
	EImageRendering_USE_IMAGE_RATIO_INPUT,
	EImageRendering_CHUNK_IMAGES,
	EImageRendering_SPLICE,
	EImageRendering_MAX
};

enum EWorldType
{
	EWorldType_INVALID = -1,
	EWorldType_EARTH,
	EWorldType_FIRE,
	EWorldType_WATER,
	EWorldType_AIR,
	EWorldType_DARK,
	EWorldType_MAX
};

float clamp(float val, float min, float max);

std::vector<std::string> tokenize(const std::string input, const std::string delimiter);

std::vector<std::string> tokenizeByStringLength(const std::string input, int lineLength);

void trim(std::string& orgString);

float degreesToImageRotationDegrees(int startingImageRotation, int degrees);

template <typename T>
void addToListIfUnique(std::vector<T*>& list, T* elementToAdd)
{
	for (T* element : list)
	{
		if (element == elementToAdd)
		{
			return;
		}
	}
	list.push_back(elementToAdd);
}

std::string floatToString(float num);

int getSign(float val);

bool withinRange(float a, float b, float range);

std::chrono::nanoseconds getTimerDuration(const std::chrono::time_point<std::chrono::steady_clock> startTime, std::chrono::time_point<std::chrono::steady_clock>& curTime);

struct TimeInfo 
{
	std::chrono::time_point<std::chrono::steady_clock> mStartTime;
	std::chrono::time_point<std::chrono::steady_clock> mOutTime;
	std::chrono::nanoseconds mDuration;

	TimeInfo(const std::chrono::time_point<std::chrono::steady_clock> startTime);
};

bool timerDone(const std::chrono::nanoseconds timePassed, const float timerSeconds);

template <typename T>
bool hasSameContents(const std::vector<T>& v1, const std::vector<T>& v2)
{
	if (v1.size() != v2.size())
	{
		return false;
	}
	std::vector<T> v1Copy = v1;
	std::vector<T> v2Copy = v2;
	std::sort(v1Copy.begin(), v1Copy.end());
	std::sort(v2Copy.begin(), v2Copy.end());
	return v1Copy == v2Copy;
}