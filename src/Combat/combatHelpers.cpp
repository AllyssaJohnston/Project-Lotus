#include "combatHelpers.h"

std::string createTileName(const int row, const int col) { return std::to_string(row) + " " + std::to_string(col); }

bool characterTypeFit(const ECombatCharacterType targetType, const ECombatCharacterState targetState, const ECombatCharacterType givenCharacterType, const ECombatCharacterState givenCharacterState)
{
	return (targetType == ECombatCharacterType_CHARACTER || targetType == givenCharacterType) && (givenCharacterState == targetState);
}

std::string returnDescriptionOfGridPattern(const Pattern& pattern)
{
	std::string type;
	switch (pattern.mPatternType)
	{
	case ECombatActionGridPattern_SQUARE:		type = "SQUARE";		break;
	case ECombatActionGridPattern_CROSS:		type = "CROSS";			break;
	case ECombatActionGridPattern_CHECKERBOARD: type = "CHECKERBOARD";	break;
	case ECombatActionGridPattern_CIRCLE:		type = "CIRCLE";		break;
	case ECombatActionGridPattern_WHOLE_GRID: return "WHOLE GRID";
	default: SDL_assert(false); break;
	}
	
	if (pattern.mPatternOut == 0)
	{
		return type + " " + std::to_string(pattern.mPatternSize);
	}
	return type + " " + std::to_string(pattern.mPatternSize) + ", " + std::to_string(pattern.mPatternOut);
}

std::string returnDescriptionCharacterAction(const ECombatNumTilesRange numTiles, const ECombatCharacterType targetType)
{
	std::string target;
	switch (targetType)
	{
	case ECombatCharacterType_CHARACTER:	target = "CHARACTER";	break;
	case ECombatCharacterType_PLAYER:		target = "PLAYER";		break;
	case ECombatCharacterType_ENEMY:		target = "ENEMY";		break;
	default: SDL_assert(false); break;
	}
	
	switch (numTiles)
	{
	case ECombatNumTilesRange_ONE:			return "ONE " + target + " TILE";
	case ECombatNumTilesRange_DIRECTION:	return "ALL " + target + " TILES IN ONE DIRECTION";
	case ECombatNumTilesRange_ALL:			return "ALL " + target + " TILES";
	default: SDL_assert(false); break;
	}
	return "";
}

std::string getActionBehaviorString(const EActionBehavior attackBehavior)
{
	switch (attackBehavior)
	{
	case EActionBehavior_AGGRESSIVE_MELEE:	return "aggressive melee";
	case EActionBehavior_AGGRESSIVE_RANGED: return "aggressive ranged";
	case EActionBehavior_DEFENSIVE_MELEE:	return "defensive melee";
	case EActionBehavior_DEFENSIVE_RANGED:	return "defensive ranged";
	case EActionBehavior_PACT_TACTICS:		return "pack tactics";
	case EActionBehavior_SUPPORTIVE:		return "supportive";
	case EActionBehavior_CURIOUS:			return "curious";
	case EActionBehavior_LONER:				return "loner";
	case EActionBehavior_INVALID:
	default:
		return "unknown";
	}
}

EDirection getNextExplorationDirection(const EDirection lastDirection, const EDirection curDirection, const std::vector<bool>& wallsSeen, const EExplorationBehavior behavior)
{
	switch (behavior)
	{
	case EExplorationBehavior_SNAKE:
		switch (curDirection)
		{
		case EDirection_LEFT:

			if (wallsSeen[EDirection_LEFT] && wallsSeen[EDirection_UP])
			{
				return EDirection_RIGHT;
			}
			if (wallsSeen[EDirection_UP])
			{
				return EDirection_DOWN;
			}
			if (wallsSeen[EDirection_DOWN])
			{
				return EDirection_UP;
			}
			return curDirection;

		case EDirection_RIGHT:

			if (wallsSeen[EDirection_RIGHT] && wallsSeen[EDirection_UP])
			{
				return EDirection_LEFT;
			}
			if (wallsSeen[EDirection_UP])
			{
				return EDirection_DOWN;
			}
			if (wallsSeen[EDirection_DOWN])
			{
				return EDirection_UP;
			}
			return curDirection;

		case EDirection_UP:

			if (wallsSeen[EDirection_LEFT] && wallsSeen[EDirection_UP])
			{
				return EDirection_RIGHT;
			}
			if (wallsSeen[EDirection_RIGHT] && wallsSeen[EDirection_UP])
			{
				return EDirection_LEFT;
			}
			if (wallsSeen[EDirection_UP])
			{
				switch (lastDirection)
				{
				case EDirection_LEFT:  return EDirection_LEFT;
				case EDirection_RIGHT: return EDirection_RIGHT;
				}
				return EDirection_RIGHT;
			}
			return curDirection;

		case EDirection_DOWN:

			if (wallsSeen[EDirection_DOWN])
			{
				switch (lastDirection)
				{
				case EDirection_LEFT:  return EDirection_LEFT;
				case EDirection_RIGHT: return EDirection_RIGHT;
				}
				return EDirection_RIGHT;
			}
			return curDirection;

		default:
			SDL_assert(false);
			break;
		}
	case EExplorationBehavior_SPIRAL:
		SDL_assert(false);
		break;
	default:
		SDL_assert(false);
		break;
	}
	return EDirection_INVALID;
}


Pattern::Pattern(const ECombatActionGridPattern patternType, const int patternSize, const int patternOut) : mPatternType(patternType), 
	mPatternSize(patternType == ECombatActionGridPattern_WHOLE_GRID ? 0 : patternSize),
	mPatternOut(patternType == ECombatActionGridPattern_WHOLE_GRID ? 0 : patternOut) { ; }

bool Pattern::operator== (const Pattern& other) const { 
	return mPatternType == other.mPatternType && mPatternSize == other.mPatternSize && mPatternOut == other.mPatternOut; 
}

bool Pattern::operator!= (const Pattern& other) const { return !(*this == other); }

bool Pattern::operator< (const Pattern& other) const
{	
	if (mPatternType == other.mPatternType)
	{
		if (mPatternSize == other.mPatternSize)
		{
			return mPatternOut < other.mPatternOut;
		}
		return mPatternSize < other.mPatternSize;
	}
	return mPatternType < other.mPatternType;
}