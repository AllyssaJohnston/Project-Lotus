#include "audioHelpers.h"

AudioDetails::AudioDetails(std::string path, int priority, bool loop, float volume) : mPath(path), mPriority(priority), mLoop(loop), mVolume(volume){;}

bool SoundHandle::isValid() const { return mGeneration != 0; }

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


AudioClip::~AudioClip() { SDL_free(mpSamples); }