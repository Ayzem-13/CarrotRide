export module carrotRide.application;

import std;
import raylib;
import carrotRide.config;
import carrotRide.game;
import carrotRide.player;
import carrotRide.window;

export namespace carrotRide
{
    class Application
    {
    public:
        Application()
        {
            const auto window = Window{
                config::window::width, config::window::height,
                config::window::title, config::window::targetFps
            };

            auto game = Game{};
            auto previousTime = std::chrono::steady_clock::now();

            while (window.IsOpen())
            {
                const auto currentTime = std::chrono::steady_clock::now();
                const auto jetpack = window.IsSpaceDown() ? Jetpack::ON : Jetpack::OFF;
                game.Update(currentTime - previousTime, jetpack);
                previousTime = currentTime;

                const auto& player = game.GetPlayer();
                const auto frame = Frame{raylib::rayWhite};
                raylib::DrawRectangleV(
                    raylib::Vector2{.x = player.GetX(), .y = player.GetY()},
                    raylib::Vector2{.x = config::player::size, .y = config::player::size},
                    raylib::orange);
            }
        }
    };
}
