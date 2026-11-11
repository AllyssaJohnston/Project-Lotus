#include "loggingHelpers.h"

std::string LogTypeToString(ELogType type)
{
    switch (type)
    {
    case ELogType_INFO: return "INFO: ";
    case ELogType_WARN: return "WARN: ";
    case ELogType_ERR:  return "ERROR:";
    default: SDL_assert(false);
    return "fault";
    }
}

std::string LogCategoryToString(ELogCategory cat)
{
    switch (cat)
    {
    case ELogCategory_MOVEMENT:     return "MOVEMENT:  ";
    case ELogCategory_COLLISION:    return "COLLISION: ";
    case ELogCategory_COMBAT:       return "COMBAT:    ";
    case ELogCategory_UI:           return "UI:        ";
    case ELogCategory_SYSTEM:       return "SYSTEM:    ";
    case ELogCategory_EVENT:        return "EVENT:     ";
    case ELogCategory_KEYBOARD:     return "KEYBOARD:  ";
    case ELogCategory_AUDIO:        return "AUDIO:     ";
    default: SDL_assert(false);
    return "fault";
    }
}