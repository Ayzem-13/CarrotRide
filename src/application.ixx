export module carrotRide.application;

import std;
import carrotRide.game;
import carrotRide.menu;
import carrotRide.progress;
import carrotRide.renderer;
import carrotRide.sound;
import carrotRide.sprite;
import carrotRide.window;

export namespace carrotRide
{
    class Application
    {
    public:
        void Run();

        Application();

    private:
        void StartGame(Course course);
        void ReadGameKeys();
        void UpdateGame(std::chrono::nanoseconds elapsed);
        void SaveProgress();

        Window window;
        const Renderer renderer;
        SoundEffects soundEffects{};
        const Masks masks;
        std::random_device randomDevice{};
        Menu menu{};
        PlayerProgress progress;
        std::optional<Game> game{};
        bool canUnlock{false};
        bool paused{false};
    };
}
