#include "audioHelpers.h"

AudioDeviceLock::AudioDeviceLock(SDL_AudioDeviceID device) : mDevice(device)
{
	if (mDevice != 0)
	{
		SDL_LockAudioDevice(mDevice);
	}
}

AudioDeviceLock::~AudioDeviceLock()
{
	if (mDevice != 0)
	{
		SDL_UnlockAudioDevice(mDevice);
	}
}
