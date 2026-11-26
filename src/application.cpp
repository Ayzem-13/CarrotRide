module carrotRide.application;

import std;
import raylib;
import carrotRide.config;
import carrotRide.game;
import carrotRide.level;
import carrotRide.player;
import carrotRide.window;

namespace carrotRide
{
    Application::Application()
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
            const auto camera = Camera{player.GetX(), config::player::startX};
            for (const auto& obstacle : level::obstacles)
            {
                raylib::DrawRectangleV(
                    raylib::Vector2{.x = obstacle.x, .y = obstacle.y},
                    raylib::Vector2{.x = obstacle.width, .y = obstacle.height},
                    raylib::darkGray);
            }
            raylib::DrawRectangleV(
                raylib::Vector2{.x = player.GetX(), .y = player.GetY()},
                raylib::Vector2{.x = config::player::size, .y = config::player::size},
                raylib::orange);
        }
    }
}
