#include "audioManager.h"

#include <cmath>
#include <cstring>
#include <sstream>

AudioManager::~AudioManager() { shutdown(); }

bool AudioManager::failOpen(const std::string& message)
{
	logAudioWarnOnce(message);
	mFramesUntilReopen = kRetryFrames;
	return false;
}

void AudioManager::logAudioWarnOnce(const std::string& message)
{
	if (message == mLastAudioWarn)
	{
		return;
	}
	mLastAudioWarn = message;
	LoggingManager::get().Log(ELogType_WARN, ELogCategory_AUDIO, message);
}

void AudioManager::closeDevice()
{
	if (mDevice != 0)
	{
		SDL_CloseAudioDevice(mDevice);
		mDevice = 0;
	}
	if (mpOutputStream != nullptr)
	{
		SDL_DestroyAudioStream(mpOutputStream);
		mpOutputStream = nullptr;
	}
	mDirectCallback = true;
	mStreamBroken.store(false);
}

void AudioManager::repairStream()
{
	if (mDevice == 0 || mDirectCallback)
	{
		mStreamBroken.store(false);
		return;
	}

	AudioDeviceLock lock(mDevice);
	if (mpOutputStream != nullptr)
	{
		SDL_DestroyAudioStream(mpOutputStream);
		mpOutputStream = nullptr;
	}
	mpOutputStream = SDL_CreateAudioStream(SDL_AUDIO_F32SYS, kChannels, kMixRate, mDeviceFormat, mDeviceChannels, mDeviceFreq);
	if (mpOutputStream == nullptr)
	{
		logAudioWarnOnce(std::string("audio stream repair failed: ") + SDL_GetError());
		mStreamBroken.store(true);
		return;
	}
	mStreamBroken.store(false);
}

bool AudioManager::start()
{
	// A stopped id has to be closed first. pump() does that before calling start().
	if (mDevice != 0)
	{
		return true;
	}

	if (!mSubsystem)
	{
		if (SDL_InitSubSystem(SDL_INIT_AUDIO) < 0)
		{
			return failOpen(std::string("audio init failed: ") + SDL_GetError());
		}
		mSubsystem = true;
	}

	SDL_AudioSpec desired = {};
	desired.freq = kMixRate;
	desired.format = SDL_AUDIO_F32SYS;
	desired.channels = kChannels;
	desired.samples = 1024;
	desired.callback = &AudioManager::audioCallback;
	desired.userdata = this;

	SDL_AudioSpec obtained = {};
	const SDL_AudioDeviceID device = SDL_OpenAudioDevice(nullptr, 0, &desired, &obtained, SDL_AUDIO_ALLOW_ANY_CHANGE);
	if (device == 0)
	{
		return failOpen(std::string("audio device open failed: ") + SDL_GetError());
	}

	mDeviceFreq = obtained.freq;
	mDeviceFormat = obtained.format;
	mDeviceChannels = obtained.channels;
	mDeviceSilence = obtained.silence;
	mDirectCallback = obtained.format == SDL_AUDIO_F32SYS && obtained.channels == kChannels && obtained.freq == kMixRate;

	if (!mDirectCallback)
	{
		mpOutputStream = SDL_CreateAudioStream(SDL_AUDIO_F32SYS, kChannels, kMixRate, obtained.format, obtained.channels, obtained.freq);
		if (mpOutputStream == nullptr)
		{
			const std::string message = std::string("audio stream create failed: ") + SDL_GetError();
			SDL_CloseAudioDevice(device);
			return failOpen(message);
		}
	}

	mDevice = device;
	mScratch.resize(8192 * kChannels);
	if (SDL_PlayAudioDevice(mDevice) < 0)
	{
		const std::string message = std::string("audio device start failed: ") + SDL_GetError();
		closeDevice();
		return failOpen(message);
	}

	const char* driver = SDL_GetCurrentAudioDriver();
	const std::string driverName = driver != nullptr ? driver : "none";
	const char* verb = mOpenedBefore ? "audio device recovered driver=" : "audio device opened driver=";
	LoggingManager::get().Log(ELogType_INFO, ELogCategory_AUDIO, std::string(verb) + driverName);
	mOpenedBefore = true;
	mLastAudioWarn.clear();
	mFramesUntilReopen = 0;
	mStreamBroken.store(false);
	return true;
}

void AudioManager::shutdown()
{
	closeDevice();
	flush();
	mFramesUntilReopen = 0;
	mFramesUntilStreamRepair = 0;
	mOpenedBefore = false;
	mLastAudioWarn.clear();
	if (mSubsystem)
	{
		SDL_QuitSubSystem(SDL_INIT_AUDIO);
		mSubsystem = false;
	}
}

bool AudioManager::preload(const std::string& path)
{
	if (findClip(path) != nullptr)
	{
		return true;
	}
	if (!loadWav(path))
	{
		LoggingManager::get().Log(ELogType_WARN, ELogCategory_AUDIO, "load failed " + path);
		return false;
	}
	return true;
}

bool AudioManager::preloadSamples(const std::string& name, const float* interleavedStereo, int frameCount)
{
	if (findClip(name) != nullptr)
	{
		return true;
	}
	if (interleavedStereo == nullptr || frameCount <= 0)
	{
		return false;
	}

	const size_t bytes = sizeof(float) * (size_t)kChannels * (size_t)frameCount;
	float* samples = (float*)SDL_malloc(bytes);
	if (samples == nullptr)
	{
		return false;
	}
	std::memcpy(samples, interleavedStereo, bytes);
	storeClip(name, samples, frameCount);
	return true;
}

void AudioManager::freeClip(const std::string& path)
{
	AudioDeviceLock lock(mDevice);
	for (Voice& voice : mVoices)
	{
		if (voice.mActive && voice.mpClip != nullptr && voice.mpClip->mPath == path)
		{
			voice.mActive = false;
			voice.mpClip = nullptr;
		}
	}
	for (auto it = mClips.begin(); it != mClips.end(); ++it)
	{
		if ((*it)->mPath == path)
		{
			mClips.erase(it);
			break;
		}
	}
}

void AudioManager::flush()
{
	AudioDeviceLock lock(mDevice);
	for (Voice& voice : mVoices)
	{
		voice.mActive = false;
		voice.mpClip = nullptr;
	}
	mClips.clear();
}

SoundHandle AudioManager::play(const std::string& path, int priority, bool loop, float volume)
{
	if (SettingsManager::audioMute)
	{
		return SoundHandle();
	}
	volume = clamp(volume, 0.0f, 1.0f);

	AudioClip* pClip = findClip(path);
	if (pClip == nullptr)
	{
		if (!loadWav(path))
		{
			logPlay(path, priority, loop, volume, "missing", ELogType_WARN);
			return {};
		}
		pClip = findClip(path);
	}
	if (pClip == nullptr || pClip->mFrameCount <= 0)
	{
		logPlay(path, priority, loop, volume, "missing", ELogType_WARN);
		return {};
	}

	SoundHandle handle;
	bool started = false;
	{
		AudioDeviceLock lock(mDevice);
		int slot = findFreeVoice();
		if (slot < 0)
		{
			slot = findStealVoice(priority);
		}
		if (slot >= 0)
		{
			Voice& voice = mVoices[slot];
			voice.mActive = false;
			voice.mGeneration += 1;
			if (voice.mGeneration == 0)
			{
				voice.mGeneration = 1;
			}
			voice.mpClip = pClip;
			voice.mCursor = 0;
			voice.mPriority = priority;
			voice.mVolume = volume;
			voice.mLoop = loop;
			voice.mSerial = mNextSerial++;
			voice.mActive = true;
			voice.mDuck = voice.mPriority == maxPriority() ? 1.0f : kDuckGain;

			handle.mSlot = (uint32_t)slot;
			handle.mGeneration = voice.mGeneration;
			started = true;
		}
	}

	logPlay(path, priority, loop, volume, started ? "started" : "busy", ELogType_INFO);
	return handle;
}

void AudioManager::stop(SoundHandle handle)
{
	if (!handle.isValid() || handle.mSlot >= (uint32_t)kMaxVoices)
	{
		return;
	}

	AudioDeviceLock lock(mDevice);
	Voice& voice = mVoices[handle.mSlot];
	if (voice.mActive && voice.mGeneration == handle.mGeneration)
	{
		voice.mActive = false;
		voice.mpClip = nullptr;
	}
}

void AudioManager::stopAll(const std::string& path)
{
	AudioDeviceLock lock(mDevice);
	for (Voice& voice : mVoices)
	{
		if (voice.mActive && voice.mpClip != nullptr && voice.mpClip->mPath == path)
		{
			voice.mActive = false;
			voice.mpClip = nullptr;
		}
	}
}

void AudioManager::stopAll()
{
	AudioDeviceLock lock(mDevice);
	for (Voice& voice : mVoices)
	{
		voice.mActive = false;
		voice.mpClip = nullptr;
	}
}

void AudioManager::setMasterVolume(float volume)
{
	AudioDeviceLock lock(mDevice);
	mMasterVolume = clamp(volume, 0.0f, 1.0f);
}

void AudioManager::mix(float* dstInterleavedStereo, int frameCount)
{
	if (dstInterleavedStereo == nullptr || frameCount <= 0)
	{
		return;
	}

	std::memset(dstInterleavedStereo, 0, sizeof(float) * (size_t)kChannels * (size_t)frameCount);

	const int topPriority = maxPriority();
	for (Voice& voice : mVoices)
	{
		if (!voice.mActive || voice.mpClip == nullptr)
		{
			continue;
		}

		AudioClip* pClip = voice.mpClip;
		if (pClip->mFrameCount <= 0 || pClip->mpSamples == nullptr)
		{
			voice.mActive = false;
			voice.mpClip = nullptr;
			continue;
		}

		const float duckTarget = voice.mPriority == topPriority ? 1.0f : kDuckGain;
		for (int frame = 0; frame < frameCount; frame++)
		{
			if (voice.mCursor >= pClip->mFrameCount)
			{
				if (voice.mLoop)
				{
					voice.mCursor = 0;
				}
				else
				{
					voice.mActive = false;
					voice.mpClip = nullptr;
					break;
				}
			}

			approachGain(voice.mDuck, duckTarget);
			const float applied = mMasterVolume * voice.mVolume * voice.mDuck;
			const float* src = pClip->mpSamples + (voice.mCursor * kChannels);
			dstInterleavedStereo[frame * kChannels] += src[0] * applied;
			dstInterleavedStereo[frame * kChannels + 1] += src[1] * applied;
			voice.mCursor += 1;
		}
	}

	const int sampleCount = frameCount * kChannels;
	for (int sample = 0; sample < sampleCount; sample++)
	{
		float value = dstInterleavedStereo[sample];
		if (value > 1.0f)
		{
			value = 1.0f;
		}
		else if (value < -1.0f)
		{
			value = -1.0f;
		}
		dstInterleavedStereo[sample] = value;
	}
}

void AudioManager::pump()
{
	if (mDevice != 0)
	{
		const SDL_AudioStatus status = SDL_GetAudioDeviceStatus(mDevice);
		if (status == SDL_AUDIO_PAUSED)
		{
			if (SDL_PlayAudioDevice(mDevice) < 0)
			{
				closeDevice();
			}
		}
		else if (status != SDL_AUDIO_PLAYING)
		{
			closeDevice();
		}
	}

	if (mDevice == 0)
	{
		if (mFramesUntilReopen > 0)
		{
			mFramesUntilReopen -= 1;
		}
		else
		{
			start();
		}
	}
	else if (!mDirectCallback && mStreamBroken.load())
	{
		if (mFramesUntilStreamRepair > 0)
		{
			mFramesUntilStreamRepair -= 1;
		}
		else
		{
			repairStream();
			mFramesUntilStreamRepair = kRetryFrames;
		}
	}

	if (mDevice != 0)
	{
		return;
	}

	float discard[kPumpFrames * kChannels];
	mix(discard, kPumpFrames);
}

// One step covers the duck drop from full volume to kDuckGain in about 10 ms at 44100 Hz.
void AudioManager::approachGain(float& gain, float target)
{
	const float step = (1.0f - kDuckGain) / kDuckRampFrames;
	const float diff = target - gain;
	if (diff > step)
	{
		gain += step;
	}
	else if (diff < -step)
	{
		gain -= step;
	}
	else
	{
		gain = target;
	}
}

AudioClip* AudioManager::findClip(const std::string& path)
{
	for (const std::unique_ptr<AudioClip>& clip : mClips)
	{
		if (clip->mPath == path)
		{
			return clip.get();
		}
	}
	return nullptr;
}

bool AudioManager::loadWav(const std::string& path)
{
	SDL_AudioSpec spec = {};
	Uint8* wav = nullptr;
	Uint32 wavLen = 0;
	if (SDL_LoadWAV(("./Audio/" + path).c_str(), &spec, &wav, &wavLen) == nullptr)
	{
		return false;
	}

	Uint8* converted = nullptr;
	int convertedLen = 0;
	const int convertedOk = SDL_ConvertAudioSamples(
		spec.format, spec.channels, spec.freq,
		wav, (int)wavLen,
		SDL_AUDIO_F32SYS, (Uint8)kChannels, kMixRate,
		&converted, &convertedLen);
	SDL_free(wav);
	if (convertedOk < 0 || converted == nullptr || convertedLen < (int)(sizeof(float) * kChannels))
	{
		SDL_free(converted);
		return false;
	}

	const int frameCount = convertedLen / (int)(sizeof(float) * kChannels);
	storeClip(path, (float*)converted, frameCount);
	return true;
}

void AudioManager::storeClip(const std::string& path, float* samples, int frameCount)
{
	std::unique_ptr<AudioClip> clip = std::make_unique<AudioClip>();
	clip->mPath = path;
	clip->mpSamples = samples;
	clip->mFrameCount = frameCount;
	mClips.push_back(std::move(clip));
}

int AudioManager::findFreeVoice() const
{
	for (int index = 0; index < kMaxVoices; index++)
	{
		if (!mVoices[index].mActive)
		{
			return index;
		}
	}
	return -1;
}

int AudioManager::findStealVoice(int priority) const
{
	int best = -1;
	for (int index = 0; index < kMaxVoices; index++)
	{
		const Voice& voice = mVoices[index];
		if (!voice.mActive || voice.mPriority >= priority)
		{
			continue;
		}
		if (best < 0
			|| voice.mPriority < mVoices[best].mPriority
			|| (voice.mPriority == mVoices[best].mPriority && voice.mSerial < mVoices[best].mSerial))
		{
			best = index;
		}
	}
	return best;
}

int AudioManager::maxPriority() const
{
	bool any = false;
	int top = 0;
	for (const Voice& voice : mVoices)
	{
		if (!voice.mActive)
		{
			continue;
		}
		if (!any || voice.mPriority > top)
		{
			top = voice.mPriority;
			any = true;
		}
	}
	return top;
}

void AudioManager::logPlay(const std::string& path, int priority, bool loop, float volume, const char* result, ELogType logType)
{
	std::ostringstream line;
	line << "play " << path
		<< " priority=" << priority
		<< " loop=" << (loop ? "1" : "0")
		<< " volume=" << volume
		<< " result=" << result;
	LoggingManager::get().Log(logType, ELogCategory_AUDIO, line.str());
}

void SDLCALL AudioManager::audioCallback(void* userdata, Uint8* stream, int len)
{
	AudioManager* pAudio = static_cast<AudioManager*>(userdata);
	if (pAudio == nullptr)
	{
		return;
	}
	pAudio->fillDevice(stream, len);
}

void AudioManager::fillDevice(Uint8* stream, int len)
{
	if (stream == nullptr || len <= 0)
	{
		return;
	}

	if (mDirectCallback)
	{
		const int frameBytes = (int)sizeof(float) * kChannels;
		const int frames = len / frameBytes;
		mix(reinterpret_cast<float*>(stream), frames);
		const int used = frames * frameBytes;
		if (used < len)
		{
			SDL_memset(stream + used, 0, (size_t)(len - used));
		}
		return;
	}

	const int bytesPerFrame = (SDL_AUDIO_BITSIZE(mDeviceFormat) / 8) * (int)mDeviceChannels;
	if (mpOutputStream == nullptr || bytesPerFrame <= 0 || mDeviceFreq <= 0)
	{
		SDL_memset(stream, mDeviceSilence, (size_t)len);
		mStreamBroken.store(true);
		return;
	}

	int guard = 0;
	while (SDL_GetAudioStreamAvailable(mpOutputStream) < len && guard < 8)
	{
		const int available = SDL_GetAudioStreamAvailable(mpOutputStream);
		const int still = len - (available > 0 ? available : 0);
		const double framesNeeded = std::ceil((still / (double)bytesPerFrame) * ((double)kMixRate / (double)mDeviceFreq));
		int srcFrames = (int)framesNeeded;
		if (srcFrames < 1)
		{
			srcFrames = 1;
		}
		if ((int)mScratch.size() < srcFrames * kChannels)
		{
			mScratch.resize((size_t)srcFrames * kChannels);
		}
		mix(mScratch.data(), srcFrames);
		if (SDL_PutAudioStreamData(mpOutputStream, mScratch.data(), srcFrames * kChannels * (int)sizeof(float)) < 0)
		{
			mStreamBroken.store(true);
			break;
		}
		guard += 1;
	}

	const int got = SDL_GetAudioStreamData(mpOutputStream, stream, len);
	const int written = got > 0 ? got : 0;
	if (written < len)
	{
		SDL_memset(stream + written, mDeviceSilence, (size_t)(len - written));
	}
}
