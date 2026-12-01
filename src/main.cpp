import std;
import carrotRide.game;
import carrotRide.geometry;
import carrotRide.player;
import carrotRide.renderer;
import carrotRide.sound;
import carrotRide.texture;
import carrotRide.window;

namespace
{
    constexpr int targetFps{60};
    const std::string title{"CarrotRide"};

    void RunGame()
    {
        using namespace carrotRide;

        const auto window = Window{
            static_cast<int>(world::width), static_cast<int>(world::height),
            title, targetFps
        };
        const auto renderer = Renderer{};
        auto soundEffects = SoundEffects{};
        const auto masks = LoadMasks();

        auto randomDevice = std::random_device{};
        auto game = Game{randomDevice(), masks};
        auto previousTime = std::chrono::steady_clock::now();
        auto record = 0;

        while (window.IsOpen())
        {
            if (game.GetState() == GameState::LOST && window.IsEnterPressed())
            {
                game = Game{randomDevice(), masks};
            }

            const auto currentTime = std::chrono::steady_clock::now();
            const auto jetpack = window.IsSpaceDown() ? Jetpack::ON : Jetpack::OFF;
            const auto wasPlaying = game.GetState() == GameState::PLAYING;
            game.Update(std::min<std::chrono::nanoseconds>(currentTime - previousTime, Game::maxFrameTime),
                        jetpack);
            previousTime = currentTime;
            if (wasPlaying && game.GetState() == GameState::CRASHING)
            {
                soundEffects.PlayScream();
            }

            if (game.GetState() == GameState::LOST)
            {
                record = std::max(record, game.GetDistance());
            }
            renderer.Draw(game, record);
        }
    }
}

int main()
{
    try
    {
        RunGame();
    }
    catch (const std::exception& error)
    {
        std::println(std::cerr, "CarrotRide : {}", error.what());
        return 1;
    }
    return 0;
}
