#include "helpers.h"

bool isWaitForInput(EMiniGameState state) {
	return state == EMiniGameState_PLAYER_WAIT_FOR_MOVE_INPUT || state == EMiniGameState_PLAYER_WAIT_FOR_ACTION_INPUT
		|| state == EMiniGameState_PLAYER_WAIT_FOR_ATTACK_OPTION_INPUT || state == EMiniGameState_PLAYER_WAIT_FOR_ATTACK_DIRECTION_INPUT || state == EMiniGameState_PLAYER_WAIT_FOR_ATTACK_TILE_INPUT
		|| state == EMiniGameState_PLAYER_WAIT_FOR_ATTACK_CHARACTER_INPUT;
}

bool isPlayerState(EMiniGameState state)
{
	return state == EMiniGameState_PLAYER_WAIT_FOR_MOVE_INPUT || state == EMiniGameState_PLAYER_MOVE_CHARACTER || state == EMiniGameState_PLAYER_WAIT_FOR_ACTION_INPUT
		|| state == EMiniGameState_PLAYER_WAIT_FOR_ATTACK_OPTION_INPUT || state == EMiniGameState_PLAYER_WAIT_FOR_ATTACK_DIRECTION_INPUT || state == EMiniGameState_PLAYER_WAIT_FOR_ATTACK_TILE_INPUT
		|| state == EMiniGameState_PLAYER_WAIT_FOR_ATTACK_CHARACTER_INPUT || state == EMiniGameState_PLAYER_COMPLETE_ACTION_ATTACK || state == EMiniGameState_PLAYER_COMPLETE_ACTION_DEFEND
		|| state == EMiniGameState_PLAYER_COMPLETE_ACTION_HEAL;
}

float clamp(float val, float min, float max) { return std::min(std::max(val, min), max); }

std::vector<std::string> tokenize(const std::string input, const std::string delimiter)
{
	std::vector<std::string> vTokens;
	int start = 0;
	int end   = 0;
	while (start < (int)input.size())
	{
		int end = (int)input.find(delimiter, start);
		std::string token = "";
		if (end == -1)
		{
			token = input.substr(start);
			start = (int)input.size();
		}
		else
		{
			token = input.substr(start, end - start);
			start = end + 1;
		}
		vTokens.push_back(token);
	}
	return vTokens;
}

std::vector<std::string> tokenizeByStringLength(const std::string input, int lineLength)
{
	std::vector<std::string> vTokens = tokenize(input, " ");
	std::string curLine = "";
	std::vector<std::string> lines;
	for (int i = 0; i < vTokens.size(); i++)
	{
		SDL_assert(0 != i or (vTokens[0].length() <= lineLength));  // is max width is too small?
		if (vTokens[i] == "\n")
		{
			lines.push_back(curLine);
			curLine = "";
		}
		else if (curLine.length() + vTokens[i].length() + 1 < lineLength)
		{
			curLine += " " + vTokens[i];
		}
		else
		{
			lines.push_back(curLine);
			curLine = " " + vTokens[i];
		}
	}
	lines.push_back(curLine);
	return lines;
}

void trim(std::string& orgString)
{
	const std::string space = " ";
	size_t startPos = orgString.find_first_not_of(space);
	if (startPos == std::string::npos)
	{
		orgString = "";
		return;
	}
	size_t endPos = orgString.find_last_not_of(space);
	orgString = orgString.substr(startPos, endPos - startPos + 1);
}

float degreesToImageRotationDegrees(int startingImageRotation, int degrees)
{
	int updatedDegrees = startingImageRotation - degrees;
	if (updatedDegrees < 0)
	{
		updatedDegrees += 360;
	}
	return (float)updatedDegrees;
}


std::string directionToString(EDirection dir)
{
	switch (dir)
	{
	case EDirection_LEFT:	return "left";
	case EDirection_RIGHT:	return "right";
	case EDirection_UP:		return "up";
	case EDirection_DOWN:	return "down";
	case EDirection_NONE:	return "none";
	}
	return "invalid";
}

std::string floatToString(float num)
{
	int numPercent = int(num * 100.0f);
	return std::to_string(numPercent / 100) + "." + std::to_string(numPercent % 100);
}

int getSign(float val)
{
	if (abs(val) < FLT_EPSILON)
	{
		return 0;
	}
	return val < 0 ? -1 : 1;
}

bool withinRange(float a, float b, float range) { return abs(a - b) <= range + FLT_EPSILON; }

std::chrono::nanoseconds getTimerDuration(const std::chrono::time_point<std::chrono::steady_clock> startTime, std::chrono::time_point<std::chrono::steady_clock>& curTime)
{
	curTime = std::chrono::high_resolution_clock::now();
	return std::chrono::duration_cast<std::chrono::nanoseconds>(curTime - startTime);
}

TimeInfo::TimeInfo(const std::chrono::time_point<std::chrono::steady_clock> startTime) : mStartTime(startTime)
{
	mOutTime = std::chrono::high_resolution_clock::now();
	mDuration = std::chrono::duration_cast<std::chrono::nanoseconds>(mOutTime - startTime);
}

bool timerDone(const std::chrono::nanoseconds timePassed, const float timerSeconds) { return (timePassed.count() / (1000 * 1000)) > timerSeconds * 1000; }
