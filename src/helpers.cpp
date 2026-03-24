#include "helpers.h"

KeyData::KeyData(int key, int repeat) : mKey(key), mRepeat(repeat) { ; }

void KeyboardData::getInput()
{
	for (int count = 0; count < mNumKeys; count++)
	{
		mLastFrameKeyState[count] = mKeyState[count];
	}
	mCurKeysString = "Keys: ";

	int numEvents = SDL_PeepEvents(mEvents, numEventsToGrab, SDL_GETEVENT, SDL_EVENT_FIRST, SDL_EVENT_LAST);
	SDL_assert(numEvents <= numEventsToGrab);

	for (int count = 0; count < numEvents; count++)
	{
		EKeyboardInput curKey = EKeyboardInput_INVALID;
		bool down = false;
		std::map<const SDL_Keycode, const EKeyboardInput>::const_iterator it;
		switch (mEvents[count].type)
		{
		case SDL_EVENT_KEY_DOWN:
		case SDL_EVENT_KEY_UP:
			down = mEvents[count].type == SDL_EVENT_KEY_DOWN;
			it = SDLKToKeyboardMap.find(mEvents[count].key.keysym.sym);
			if (it != SDLKToKeyboardMap.end())
			{
				curKey = it->second;
			}

			break;
		case SDL_EVENT_MOUSE_BUTTON_DOWN:
		case SDL_EVENT_MOUSE_BUTTON_UP:
			down = mEvents[count].type == SDL_EVENT_MOUSE_BUTTON_DOWN;
			switch (mEvents[count].button.button)
			{
			case SDL_BUTTON_LEFT:
				curKey = EKeyboardInput_MOUSE_LEFT;
				break;
			case SDL_BUTTON_MIDDLE:
				curKey = EKeyboardInput_MOUSE_MIDDLE;
				break;
			case SDL_BUTTON_RIGHT:
				curKey = EKeyboardInput_MOUSE_RIGHT;
				break;

			default:
				break;
			}
			break;

		case SDL_EVENT_FINGER_DOWN:
			down = true;
			curKey = EKeyboardInput_MOUSE_LEFT;
			break;
		case SDL_EVENT_FINGER_UP:
			down = false;
			curKey = EKeyboardInput_MOUSE_LEFT;
			break;
		case SDL_EVENT_QUIT:
			down = true;
			curKey = EKeyboardInput_ESC;
			break;
		default:
			break;
		}

		if (curKey != EKeyboardInput_INVALID)
		{
			mKeyState[(int)curKey] = down;
		}
	}

	for (int count = 0; count < mNumKeys; count++)
	{
		if (mLastFrameKeyState[count] == mKeyState[count])
		{
			mKeyStateRepeat[count] += 1;
		}
		else
		{
			mKeyStateRepeat[count] = 0;
		}

		if (mKeyState[count])
		{
			mCurKeysString += keyboardToStringMap.at(EKeyboardInput(count)) + " ";
		}
	}
}

bool isWaitForInput(EMiniGameState state) {
	return state == EMiniGameState_PLAYER_WAIT_FOR_MOVE_INPUT || state == EMiniGameState_PLAYER_WAIT_FOR_ACTION_INPUT
		|| state == EMiniGameState_PLAYER_WAIT_FOR_ATTACK_OPTION_INPUT || state == EMiniGameState_PLAYER_WAIT_FOR_ATTACK_DIRECTION_INPUT || state == EMiniGameState_PLAYER_WAIT_FOR_ATTACK_TILE_INPUT
		|| state == EMiniGameState_PLAYER_WAIT_FOR_ATTACK_CHARACTER_INPUT;
}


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
		if (0 == i and (vTokens[0].length() > lineLength))
		{
			SDL_assert(false);  // max width is too small
		}
		else if (curLine.length() + vTokens[i].length() + 1 < lineLength)
		{
			curLine += " " + vTokens[i];
		}
		else
		{
			lines.push_back(curLine);
			curLine = vTokens[i];
		}
	}
	lines.push_back(curLine);
	return lines;
}

std::string createStringFromKeyboardList(const std::vector <EKeyboardInput>& vList)
{
	std::string message;
	for (int count = 0; count < (int)vList.size() - 1; count++)
	{
		message += keyboardToStringMap.at(vList[count]) + " / ";
	}
	message += keyboardToStringMap.at(vList[(int)vList.size() - 1]);
	return message;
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

std::string floatDecimalToString(float num)
{
	int numPercent = int(num * 100.0f);
	return std::to_string(numPercent / 100) + "." + std::to_string(numPercent % 100);
}