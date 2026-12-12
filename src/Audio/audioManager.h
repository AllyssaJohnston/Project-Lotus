#pragma once
#include <SDL3/SDL.h>
#include <atomic>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
#include "loggingManager.h"
#include "loggingHelpers.h"
#include "settingsManager.h"
#include "helpers.h"
#include "audioHelpers.h"
#include "gtest/gtest_prod.h"

class AudioManager
{
public:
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

	// higher value of priority can steal lower priority slots
	SoundHandle play(const std::string& path, int priority, bool loop, float volume);

	void stop(SoundHandle handle);

	void stopAll(const std::string& path);

	void stopAll();


	void setMasterVolume(float volume);

	// Mixes interleaved stereo float at kMixRate into dst. Retires finished one-shots.
	void mix(float* dstInterleavedStereo, int frameCount);


	// Reopens a device that failed to start or that the driver later stopped.
	// While no device is open, advances voices by one 60 fps block.
	void pump();

private:
	static constexpr int kMaxVoices = 24;
	static constexpr float kDuckGain = 0.25f;
	static constexpr int kMixRate = 44100;
	static constexpr int kChannels = 2;
	static constexpr int kPumpFrames = 735;
	static constexpr int kDuckRampFrames = 441;
	// About one second at 60 Hz between open and stream-repair attempts.
	static constexpr int kRetryFrames = 60;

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

	// Drops the device and the resample stream. Loaded clips and voices stay.
	void closeDevice();

	bool failOpen(const std::string& message);

	void logAudioWarnOnce(const std::string& message);

	void repairStream();


	std::vector<std::unique_ptr<AudioClip>> mClips;

	Voice mVoices[kMaxVoices];

	uint64_t mNextSerial = 1;

	float mMasterVolume = 1.0f;


	SDL_AudioDeviceID mDevice = 0;

	bool mSubsystem = false;

	bool mDirectCallback = true;

	SDL_AudioStream* mpOutputStream = nullptr;

	std::vector<float> mScratch;


	int mDeviceFreq = kMixRate;

	SDL_AudioFormat mDeviceFormat = SDL_AUDIO_F32SYS;

	Uint8 mDeviceChannels = kChannels;

	Uint8 mDeviceSilence = 0;

	int mFramesUntilReopen = 0;

	int mFramesUntilStreamRepair = 0;

	std::atomic<bool> mStreamBroken{false};

	bool mOpenedBefore = false;

	std::string mLastAudioWarn;

	FRIEND_TEST(AudioManager, LoopWrapsInsideOneMix);
	FRIEND_TEST(AudioManager, VoiceCapStealsLowerPriorityAndRejectsEqual);
	FRIEND_TEST(AudioManager, PumpWaitsAndStillAdvancesWhenTheDeviceIsDown);
	FRIEND_TEST(AudioManager, ClosingTheDeviceKeepsLoadedClips);
	FRIEND_TEST(AudioManager, MissingConverterMarksTheStreamBroken);
	FRIEND_TEST(AudioManager, DirectFillDoesNotMarkTheStreamBroken);
};