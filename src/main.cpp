import std;
import carrotRide.config;
import carrotRide.game;
import carrotRide.player;
import carrotRide.renderer;
import carrotRide.sound;
import carrotRide.window;

namespace
{
    void RunGame()
    {
        using namespace carrotRide;

        const auto window = Window{
            config::window::width, config::window::height,
            config::window::title, config::window::targetFps
        };
        const auto renderer = Renderer{};
        auto soundEffects = SoundEffects{};

        auto randomDevice = std::random_device{};
        auto game = Game{randomDevice()};
        auto previousTime = std::chrono::steady_clock::now();

        while (window.IsOpen())
        {
            if (game.GetState() == GameState::LOST && window.IsEnterPressed())
            {
                game = Game{randomDevice()};
            }

            const auto currentTime = std::chrono::steady_clock::now();
            const auto jetpack = window.IsSpaceDown() ? Jetpack::ON : Jetpack::OFF;
            const auto wasPlaying = game.GetState() == GameState::PLAYING;
            game.Update(std::min<std::chrono::nanoseconds>(currentTime - previousTime, config::game::maxFrameTime),
                        jetpack);
            previousTime = currentTime;
            if (wasPlaying && game.GetState() == GameState::CRASHING)
            {
                soundEffects.PlayScream();
            }

            renderer.Draw(game);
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
