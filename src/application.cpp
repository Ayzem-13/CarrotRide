module carrotRide.application;

import std;
import carrotRide.config;
import carrotRide.game;
import carrotRide.player;
import carrotRide.renderer;
import carrotRide.window;

namespace carrotRide
{
    void RunApplication()
    {
        const auto window = Window{
            config::window::width, config::window::height,
            config::window::title, config::window::targetFps
        };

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
            game.Update(std::min<std::chrono::nanoseconds>(currentTime - previousTime, config::game::maxFrameTime),
                        jetpack);
            previousTime = currentTime;

            DrawGame(game);
        }
    }
}
