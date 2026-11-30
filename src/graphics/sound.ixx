export module carrotRide.sound;

import std;
import raylib;
import carrotRide.config;

export namespace carrotRide
{
    class AudioDeviceError : public std::exception
    {
    public:
        const char* what() const noexcept override;
    };

    class SoundLoadError : public std::runtime_error
    {
    public:
        explicit SoundLoadError(const std::string& file);
    };

    class AudioDevice
    {
    public:
        explicit AudioDevice(float volume);
        ~AudioDevice();

        AudioDevice(const AudioDevice&) = delete;
        AudioDevice& operator=(const AudioDevice&) = delete;
        AudioDevice(AudioDevice&&) = delete;
        AudioDevice& operator=(AudioDevice&&) = delete;
    };

    class Sound
    {
    public:
        void Play() const;

        explicit Sound(const std::string& file);
        ~Sound();

        Sound(const Sound&) = delete;
        Sound& operator=(const Sound&) = delete;
        Sound(Sound&&) = delete;
        Sound& operator=(Sound&&) = delete;

    private:
        raylib::Sound sound;
    };

    class SoundEffects
    {
    public:
        void PlayScream();

        SoundEffects();

    private:
        AudioDevice device{config::sound::volume};
        std::vector<std::unique_ptr<Sound>> screams{};
        std::mt19937 random{std::random_device{}()};
    };
}
