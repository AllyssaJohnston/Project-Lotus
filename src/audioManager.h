#pragma once
#include <SDL3/SDL.h>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
#include "loggingHelpers.h"
#include "helpers.h"
#include "audioHelpers.h"

struct SoundHandle
{
	uint32_t mSlot = 0;
	uint32_t mGeneration = 0;

	bool isValid() const { return mGeneration != 0; }
};

class AudioManager
{
public:
	static constexpr int kMaxVoices = 24;
	static constexpr float kDuckGain = 0.25f;
	static constexpr int kMixRate = 44100;
	static constexpr int kChannels = 2;

	AudioManager() = default;
	~AudioManager();

	AudioManager(const AudioManager&) = delete;
	AudioManager& operator=(const AudioManager&) = delete;

	bool start();
	void shutdown();

	bool preload(const std::string& path);
	bool preloadSamples(const std::string& name, const float* interleavedStereo, int frameCount);
	void freeClip(const std::string& path);
	void flush();

	SoundHandle play(const std::string& path, int priority = 0, bool loop = false, float volume = 1.0f);
	void stop(SoundHandle handle);
	void stopAll(const std::string& path);
	void stopAll();

	void setMasterVolume(float volume);

	// Mixes interleaved stereo float at kMixRate into dst. Retires finished one-shots.
	void mix(float* dstInterleavedStereo, int frameCount);

	// When no device is open, advances voices by one 60 fps block. No-op while a device is playing.
	void pump();

private:
	const int mDuckRampFrames = 441;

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

	// One step covers the duck drop from full volume to kDuckGain in about 10 ms at 44100 Hz.
	void approachGain(float& gain, float target);

	AudioClip* findClip(const std::string& path);
	bool loadWav(const std::string& path);
	void storeClip(const std::string& path, float* samples, int frameCount);
	int findFreeVoice() const;
	int findStealVoice(int priority) const;
	int maxPriority() const;
	void logPlay(const std::string& path, int priority, bool loop, float volume, const char* result, ELogType logType);

	static void SDLCALL audioCallback(void* userdata, Uint8* stream, int len);
	void fillDevice(Uint8* stream, int len);

	std::vector<std::unique_ptr<AudioClip>> mClips;
	Voice mVoices[kMaxVoices];
	uint64_t mNextSerial = 1;
	float mMasterVolume = 1.0f;

	SDL_AudioDeviceID mDevice = 0;
	bool mSubsystem = false;
	bool mDirectCallback = true;
	SDL_AudioStream* mOutputStream = nullptr;
	std::vector<float> mScratch;

	int mDeviceFreq = kMixRate;
	SDL_AudioFormat mDeviceFormat = SDL_AUDIO_F32SYS;
	Uint8 mDeviceChannels = kChannels;
	Uint8 mDeviceSilence = 0;
};
