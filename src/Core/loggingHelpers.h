#pragma once
#include <string>
#include <SDL3/SDL_assert.h>

enum ELogType
{
    ELogType_INVALID = -1,
    ELogType_INFO,
    ELogType_WARN,
    ELogType_ERR,
    ELogType_MAX
};

enum ELogCategory
{
    ELogCategory_INVALID = -1,
    ELogCategory_MOVEMENT,
    ELogCategory_COLLISION,
    ELogCategory_COMBAT,
    ELogCategory_UI,
    ELogCategory_SYSTEM,
    ELogCategory_EVENT,
    ELogCategory_KEYBOARD,
    ELogCategory_AUDIO,
    ELogCategory_MAX
};

std::string LogTypeToString(ELogType type);

std::string LogCategoryToString(ELogCategory cat);