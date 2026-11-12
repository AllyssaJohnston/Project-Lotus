#include <SDL3/SDL.h>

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