module carrotRide.sound;

import std;
import raylib;
import carrotRide.config;
import carrotRide.window;

namespace carrotRide
{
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

    SoundEffects::SoundEffects()
    {
        for (const auto& file : config::sound::screamFiles)
        {
            screams.push_back(std::make_unique<Sound>(file));
        }
    }
}
