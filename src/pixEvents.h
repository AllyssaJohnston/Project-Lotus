#pragma once

#include <stdint.h>

// CPU ranges for the Profile build. PIX timing captures show these on the CPU
// timeline. Other configurations keep the call sites and emit nothing.
// Colors match PIX_COLOR: 0xFF000000 | (r << 16) | (g << 8) | b.

namespace PixColors
{
	constexpr uint64_t Frame = 0xFFFFA040u;
	constexpr uint64_t PreTick = 0xFF408CFFu;
	constexpr uint64_t RenderClear = 0xFF8C8C8Cu;
	constexpr uint64_t Tick = 0xFF40C878u;
	constexpr uint64_t RenderPresent = 0xFFB450DCu;
	constexpr uint64_t PostTick = 0xFFE6C83Cu;
	constexpr uint64_t FrameLimit = 0xFF5A5A5Au;
	constexpr uint64_t LevelChunk = 0xFF20B2AAu;
	constexpr uint64_t Input = 0xFF3DDCFFu;
	constexpr uint64_t Movement = 0xFF7CFC00u;
	constexpr uint64_t Collisions = 0xFFE04040u;
	constexpr uint64_t Render = 0xFFFF70C0u;
	constexpr uint64_t PlayPost = 0xFFD4A017u;
	constexpr uint64_t MiniGameInput = 0xFF3DDCFFu;
	constexpr uint64_t MiniGameUpdate = 0xFF40C878u;
	constexpr uint64_t MiniGameRender = 0xFFFF70C0u;
	constexpr uint64_t MenuInput = 0xFF3DDCFFu;
	constexpr uint64_t MenuRender = 0xFFFF70C0u;
}

#if defined(USE_PIX)
#include <pix3.h>

class LotusPixEvent
{
public:
	LotusPixEvent(uint64_t color, const char* name)
	{
		PIXBeginEvent(color, "%s", name);
	}

	~LotusPixEvent()
	{
		PIXEndEvent();
	}

	LotusPixEvent(const LotusPixEvent&) = delete;
	LotusPixEvent& operator=(const LotusPixEvent&) = delete;
};

#define LOTUS_PIX_EVENT(color, name) [[maybe_unused]] LotusPixEvent lotusPixEvent_##__LINE__(color, name)
#else
#define LOTUS_PIX_EVENT(color, name) do { (void)sizeof(color); (void)sizeof(name); } while (0)
#endif
