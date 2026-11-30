module carrotRide.sound;

import std;
import raylib;
import carrotRide.window;

namespace carrotRide
{
    namespace
    {
        constexpr float volume{0.8f};
        const std::array<std::string, 3> screamFiles{
            "sounds/scream_1.mp3", "sounds/scream_2.mp3", "sounds/scream_3.mp3"
        };
    }

    const char* AudioDeviceError::what() const noexcept
    {
        return "Le son du jeu n'a pas pu etre active";
    }

    SoundLoadError::SoundLoadError(const std::string& file)
        : std::runtime_error{std::format("Le son {} n'a pas pu etre charge", file)}
    {
    }

    AudioDevice::AudioDevice(const float volume)
    {
        raylib::InitAudioDevice();
        if (!raylib::IsAudioDeviceReady())
        {
            throw AudioDeviceError{};
        }
        raylib::SetMasterVolume(volume);
    }

    AudioDevice::~AudioDevice()
    {
        raylib::CloseAudioDevice();
    }

    void Sound::Play() const
    {
        raylib::PlaySound(sound);
    }

    Sound::Sound(const std::string& file) : sound{raylib::LoadSound(AssetPath(file).c_str())}
    {
        if (!raylib::IsSoundValid(sound))
        {
            throw SoundLoadError{file};
        }
    }

    Sound::~Sound()
    {
        raylib::UnloadSound(sound);
    }

    void SoundEffects::PlayScream()
    {
        auto pick = std::uniform_int_distribution<std::size_t>{0, screams.size() - 1};
        screams[pick(random)]->Play();
    }

    SoundEffects::SoundEffects() : device{volume}
    {
        for (const auto& file : screamFiles)
        {
            screams.push_back(std::make_unique<Sound>(file));
        }
    }
}
