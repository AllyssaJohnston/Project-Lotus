#include <SDL3/SDL.h>
#include <string>
#pragma once

struct AudioDetails
{
	std::string mPath{ "" };
	int mPriority{ 0 };
	bool mLoop{ false };
	float mVolume{ 1.0f };

	AudioDetails() { ; }
	AudioDetails(std::string path, int priority, bool loop, float volume);
};

struct SoundHandle
{
	uint32_t mSlot = 0;
	uint32_t mGeneration = 0;

	bool isValid() const;
};

class AudioDeviceLock
{
public:
	explicit AudioDeviceLock(SDL_AudioDeviceID device);

	~AudioDeviceLock();

	AudioDeviceLock(const AudioDeviceLock&) = delete;
	AudioDeviceLock& operator=(const AudioDeviceLock&) = delete;

private:
	SDL_AudioDeviceID mDevice;
};

struct AudioClip
{
	std::string mPath;
	float* mpSamples = nullptr;
	int mFrameCount = 0;

	~AudioClip();
	AudioClip() = default;
	AudioClip(const AudioClip&) = delete;
	AudioClip& operator=(const AudioClip&) = delete;
};

struct Voice
{
	uint32_t mGeneration = 0;
	AudioClip* mpClip = nullptr;
	int mCursor = 0;
	int mPriority = 0;
	float mVolume = 1.0f;
	bool mLoop = false;
	bool mActive = false;
	uint64_t mSerial = 0;
	float mDuck = 1.0f;
};