#include <gtest/gtest.h>
#include "audioManager.h"

#include <SDL3/SDL.h>

#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <vector>

namespace
{
	std::vector<float> stereoConstant(int frames, float left, float right)
	{
		std::vector<float> samples((size_t)frames * 2);
		for (int frame = 0; frame < frames; frame++)
		{
			samples[(size_t)frame * 2] = left;
			samples[(size_t)frame * 2 + 1] = right;
		}
		return samples;
	}

	void expectSilent(const std::vector<float>& samples)
	{
		for (float sample : samples)
		{
			EXPECT_FLOAT_EQ(sample, 0.0f);
		}
	}
}

TEST(AudioManager, OneShotCopiesThenGoesSilent)
{
	AudioManager audio;
	const std::vector<float> clip = { 0.5f, -0.25f, 0.25f, 0.125f };
	ASSERT_TRUE(audio.preloadSamples("one", clip.data(), 2));

	const SoundHandle handle = audio.play("one", 0, false, 1);
	ASSERT_TRUE(handle.isValid());

	std::vector<float> out(8, 1.0f);
	audio.mix(out.data(), 4);

	EXPECT_NEAR(out[0], 0.5f, 1e-5f);
	EXPECT_NEAR(out[1], -0.25f, 1e-5f);
	EXPECT_NEAR(out[2], 0.25f, 1e-5f);
	EXPECT_NEAR(out[3], 0.125f, 1e-5f);
	EXPECT_FLOAT_EQ(out[4], 0.0f);
	EXPECT_FLOAT_EQ(out[5], 0.0f);
	EXPECT_FLOAT_EQ(out[6], 0.0f);
	EXPECT_FLOAT_EQ(out[7], 0.0f);

	std::vector<float> again(4, 1.0f);
	audio.mix(again.data(), 2);
	expectSilent(again);
}

TEST(AudioManager, LoopWrapsInsideOneMix)
{
	AudioManager audio;
	const std::vector<float> clip = { 0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.6f };
	ASSERT_TRUE(audio.preloadSamples("loop", clip.data(), 3));
	ASSERT_TRUE(audio.play("loop", 0, true, 1.0f).isValid());

	std::vector<float> out(10);
	audio.mix(out.data(), 5);

	const float expected[10] = { 0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.6f, 0.1f, 0.2f, 0.3f, 0.4f };
	for (int index = 0; index < 10; index++)
	{
		EXPECT_NEAR(out[(size_t)index], expected[index], 1e-5f);
	}
}

TEST(AudioManager, StopSilencesOneVoiceAndStaleHandleDoesNotStopTheNext)
{
	AudioManager audio;
	const std::vector<float> clip = stereoConstant(8, 0.3f, 0.3f);
	ASSERT_TRUE(audio.preloadSamples("tone", clip.data(), 8));

	const SoundHandle first = audio.play("tone", 0, true, 1.0f);
	ASSERT_TRUE(first.isValid());
	audio.stop(first);

	std::vector<float> stopped(2, 1.0f);
	audio.mix(stopped.data(), 1);
	expectSilent(stopped);

	const SoundHandle second = audio.play("tone", 0, true, 1.0f);
	ASSERT_TRUE(second.isValid());
	EXPECT_EQ(first.mSlot, second.mSlot);
	EXPECT_NE(first.mGeneration, second.mGeneration);

	audio.stop(first);
	std::vector<float> stillPlaying(2);
	audio.mix(stillPlaying.data(), 1);
	EXPECT_NEAR(stillPlaying[0], 0.3f, 1e-5f);
	EXPECT_NEAR(stillPlaying[1], 0.3f, 1e-5f);

	audio.stop(second);
	std::vector<float> after(2, 1.0f);
	audio.mix(after.data(), 1);
	expectSilent(after);
}

TEST(AudioManager, StopAllPathLeavesOtherClipsPlaying)
{
	AudioManager audio;
	const std::vector<float> clipA = stereoConstant(4, 0.25f, 0.25f);
	const std::vector<float> clipB = stereoConstant(4, 0.5f, 0.5f);
	ASSERT_TRUE(audio.preloadSamples("a", clipA.data(), 4));
	ASSERT_TRUE(audio.preloadSamples("b", clipB.data(), 4));
	ASSERT_TRUE(audio.play("a", 0, true, 1.0f).isValid());
	ASSERT_TRUE(audio.play("b", 0, true, 1.0f).isValid());

	audio.stopAll("a");
	std::vector<float> out(2);
	audio.mix(out.data(), 1);
	EXPECT_NEAR(out[0], 0.5f, 1e-5f);
	EXPECT_NEAR(out[1], 0.5f, 1e-5f);
}

TEST(AudioManager, VoiceCapStealsLowerPriorityAndRejectsEqual)
{
	AudioManager audio;
	const std::vector<float> loud = stereoConstant(4, 1.0f, 1.0f);
	const std::vector<float> silent = stereoConstant(4, 0.0f, 0.0f);
	const std::vector<float> pri = stereoConstant(4, 0.5f, 0.5f);
	ASSERT_TRUE(audio.preloadSamples("loud", loud.data(), 4));
	ASSERT_TRUE(audio.preloadSamples("silent", silent.data(), 4));
	ASSERT_TRUE(audio.preloadSamples("pri", pri.data(), 4));

	ASSERT_TRUE(audio.play("loud", 0, true, 1.0f).isValid());
	for (int index = 1; index < AudioManager::kMaxVoices; index++)
	{
		ASSERT_TRUE(audio.play("silent", 0, true, 1.0f).isValid());
	}

	std::vector<float> before(2);
	audio.mix(before.data(), 1);
	EXPECT_NEAR(before[0], 1.0f, 1e-5f);

	ASSERT_TRUE(audio.play("pri", 1, true, 1.0f).isValid());
	std::vector<float> stolen(2);
	audio.mix(stolen.data(), 1);
	EXPECT_NEAR(stolen[0], 0.5f, 1e-5f);

	EXPECT_FALSE(audio.play("loud", 0, true, 1.0f).isValid());
	std::vector<float> rejected(2);
	audio.mix(rejected.data(), 1);
	EXPECT_NEAR(rejected[0], 0.5f, 1e-5f);
}

TEST(AudioManager, HigherPriorityDucksOthersInOneStep)
{
	AudioManager audio;
	const std::vector<float> low = stereoConstant(1000, 0.8f, 0.8f);
	const std::vector<float> high = stereoConstant(1000, 0.2f, 0.2f);
	ASSERT_TRUE(audio.preloadSamples("low", low.data(), 1000));
	ASSERT_TRUE(audio.preloadSamples("high", high.data(), 1000));
	ASSERT_TRUE(audio.play("low", 0, false, 1.0f).isValid());
	ASSERT_TRUE(audio.play("high", 5, false, 1.0f).isValid());

	std::vector<float> out((size_t)1000 * 2);
	audio.mix(out.data(), 1000);

	EXPECT_NEAR(out[0], 1.0f, 0.02f);
	EXPECT_NEAR(out[999 * 2], 0.4f, 0.02f);
}

TEST(AudioManager, EqualTopPriorityDoesNotDuck)
{
	AudioManager audio;
	const std::vector<float> clip = stereoConstant(4, 0.4f, 0.4f);
	ASSERT_TRUE(audio.preloadSamples("same", clip.data(), 4));
	ASSERT_TRUE(audio.play("same", 5, false, 1.0f).isValid());
	ASSERT_TRUE(audio.play("same", 5, false, 1.0f).isValid());

	std::vector<float> out(2);
	audio.mix(out.data(), 1);
	EXPECT_NEAR(out[0], 0.8f, 1e-4f);
	EXPECT_NEAR(out[1], 0.8f, 1e-4f);
}

TEST(AudioManager, FreeClipStopsVoicesUntilLoadedAgain)
{
	AudioManager audio;
	const std::vector<float> clip = stereoConstant(4, 0.6f, 0.6f);
	ASSERT_TRUE(audio.preloadSamples("gone", clip.data(), 4));
	ASSERT_TRUE(audio.play("gone", 0, true, 1.0f).isValid());

	audio.freeClip("gone");
	std::vector<float> out(2, 1.0f);
	audio.mix(out.data(), 1);
	expectSilent(out);

	EXPECT_FALSE(audio.play("gone", 0, false, 1.0f).isValid());
	ASSERT_TRUE(audio.preloadSamples("gone", clip.data(), 4));
	EXPECT_TRUE(audio.play("gone", 0, false, 1.0f).isValid());
}

TEST(AudioManager, PreloadWavFeedsTheMixer)
{
	ASSERT_EQ(SDL_Init(0), 0);

	const std::filesystem::path path = "playMusic.wav";
	const std::string file = path.string();

	const int frames = 8;
	std::vector<int16_t> pcm((size_t)frames * 2, 16000);
	const int dataBytes = frames * 2 * (int)sizeof(int16_t);

	FILE* wav = nullptr;
	ASSERT_EQ(fopen_s(&wav, file.c_str(), "wb"), 0);
	ASSERT_NE(wav, nullptr);

	auto write4 = [&](const char* text) { fwrite(text, 1, 4, wav); };
	auto write32 = [&](uint32_t value) { fwrite(&value, 4, 1, wav); };
	auto write16 = [&](uint16_t value) { fwrite(&value, 2, 1, wav); };
	write4("RIFF");
	write32((uint32_t)(36 + dataBytes));
	write4("WAVE");
	write4("fmt ");
	write32(16);
	write16(1);
	write16(2);
	write32(44100);
	write32(44100 * 4);
	write16(4);
	write16(16);
	write4("data");
	write32((uint32_t)dataBytes);
	fwrite(pcm.data(), 1, (size_t)dataBytes, wav);
	fclose(wav);

	{
		AudioManager audio;
		ASSERT_TRUE(audio.preload(file));
		ASSERT_TRUE(audio.play(file, 0, false, 1.0f).isValid());

		std::vector<float> out((size_t)frames * 2);
		audio.mix(out.data(), frames);

		bool heard = false;
		for (float sample : out)
		{
			if (sample > 0.1f)
			{
				heard = true;
				break;
			}
		}
		EXPECT_TRUE(heard);
	}

	std::filesystem::remove(path);
	SDL_Quit();
}

TEST(AudioManager, PumpWaitsAndStillAdvancesWhenTheDeviceIsDown)
{
	AudioManager audio;
	const int frames = AudioManager::kPumpFrames * 2 + 4;
	const std::vector<float> clip = stereoConstant(frames, 0.5f, 0.5f);
	ASSERT_TRUE(audio.preloadSamples("hold", clip.data(), frames));
	ASSERT_TRUE(audio.play("hold", 0, false, 1.0f).isValid());

	audio.mFramesUntilReopen = 2;
	audio.pump();
	EXPECT_EQ(audio.mDevice, 0);
	EXPECT_EQ(audio.mFramesUntilReopen, 1);

	audio.pump();
	EXPECT_EQ(audio.mDevice, 0);
	EXPECT_EQ(audio.mFramesUntilReopen, 0);

	std::vector<float> out(8, 0.0f);
	audio.mix(out.data(), 4);
	EXPECT_NEAR(out[0], 0.5f, 1e-5f);
	EXPECT_NEAR(out[1], 0.5f, 1e-5f);
}

TEST(AudioManager, ClosingTheDeviceKeepsLoadedClips)
{
	AudioManager audio;
	const std::vector<float> clip = { 0.5f, 0.5f };
	ASSERT_TRUE(audio.preloadSamples("keep", clip.data(), 1));
	audio.closeDevice();
	EXPECT_TRUE(audio.play("keep", 0, false, 1.0f).isValid());
}

TEST(AudioManager, MissingConverterMarksTheStreamBroken)
{
	AudioManager audio;
	audio.mDirectCallback = false;
	audio.mDeviceFreq = 48000;
	audio.mDeviceChannels = 2;
	audio.mDeviceFormat = SDL_AUDIO_F32SYS;
	Uint8 buffer[32];
	std::memset(buffer, 0xAB, sizeof(buffer));
	audio.fillDevice(buffer, (int)sizeof(buffer));
	EXPECT_TRUE(audio.mStreamBroken.load());
	for (Uint8 byte : buffer)
	{
		EXPECT_EQ(byte, 0);
	}
}

TEST(AudioManager, DirectFillDoesNotMarkTheStreamBroken)
{
	AudioManager audio;
	const std::vector<float> clip = { 0.25f, -0.25f };
	ASSERT_TRUE(audio.preloadSamples("direct", clip.data(), 1));
	ASSERT_TRUE(audio.play("direct", 0, false, 1.0f).isValid());
	std::vector<float> buffer(2, 1.0f);
	audio.fillDevice(reinterpret_cast<Uint8*>(buffer.data()), (int)(buffer.size() * sizeof(float)));
	EXPECT_FALSE(audio.mStreamBroken.load());
	EXPECT_NEAR(buffer[0], 0.25f, 1e-5f);
	EXPECT_NEAR(buffer[1], -0.25f, 1e-5f);
}
