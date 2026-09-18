#include "keyboard.h"

KeyData::KeyData(int key, int repeat) : mKey(key), mRepeat(repeat) { ; }

void KeyboardData::setMouseWheelInput(SDL_Event mouseWheelEvent)
{
	std::chrono::time_point<std::chrono::steady_clock> currentTime = std::chrono::high_resolution_clock::now();
	mMouseScroll = mouseWheelEvent.wheel.y * (mouseWheelEvent.wheel.direction == SDL_MOUSEWHEEL_FLIPPED ? 1 : -1);
	if ((getSign(mMouseScroll) == getSign(mLastMouseScroll) || getSign(mLastMouseScroll) == 0) && std::chrono::duration_cast<std::chrono::nanoseconds>(currentTime - mLastMouseScrollTime) < std::chrono::nanoseconds(250000000))
	{
		// still scrolling in same direction
		int x = 0;
	}
	else
	{
		mStartMouseScrollTime = currentTime;
		mLastMouseScroll = 0.0f;
	}
	mLastMouseScrollTime = currentTime;
	mLastMouseScroll = mMouseScroll;
}

void KeyboardData::getInput()
{
	for (int count = 0; count < mNumKeys; count++)
	{
		mLastFrameKeyState[count] = mKeyState[count];
	}
	mLastMouseScroll = mMouseScroll;
	mMouseScroll = 0.0f;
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
		case SDL_EVENT_QUIT:
			down = true;
			curKey = EKeyboardInput_DELETE;
			break;
		case SDL_EVENT_MOUSE_WHEEL:
			setMouseWheelInput(mEvents[count]);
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