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

        constexpr auto screenWidth = static_cast<float>(config::window::width);
        constexpr auto wallThickness = config::world::wallThickness;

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
            game.Update(currentTime - previousTime, jetpack);
            previousTime = currentTime;

            const auto& player = game.GetPlayer();
            const auto frame = Frame{raylib::rayWhite};
            frame.DrawRectangle(0.0f, 0.0f, screenWidth, wallThickness, raylib::gray);
            frame.DrawRectangle(0.0f, config::world::height - wallThickness, screenWidth, wallThickness, raylib::gray);
            {
                const auto camera = Camera{player.GetX(), config::player::startX};
                for (const auto& obstacle : game.GetLevel().GetObstacles())
                {
                    const auto thickness = std::min(obstacle.width, obstacle.height);
                    frame.DrawRectangle(obstacle.x, obstacle.y, obstacle.width, obstacle.height, raylib::gold);
                    frame.DrawRectangle(obstacle.x, obstacle.y, thickness, thickness, raylib::darkGray);
                    const auto endX = obstacle.x + obstacle.width - thickness;
                    const auto endY = obstacle.y + obstacle.height - thickness;
                    frame.DrawRectangle(endX, endY, thickness, thickness, raylib::darkGray);
                }
                frame.DrawRectangle(player.GetX(), player.GetY(), config::player::size, config::player::size,
                                    raylib::orange);
            }
            frame.DrawCenteredText(std::format("{} m", game.GetDistance()), config::message::distanceY,
                                   config::message::distanceFontSize, raylib::rayWhite);
            if (game.GetState() == GameState::LOST)
            {
                frame.DrawCenteredText(config::message::lost, config::message::lostY, config::message::lostFontSize,
                                       raylib::red);
                frame.DrawCenteredText(config::message::restart, config::message::restartY,
                                       config::message::restartFontSize, raylib::darkGray);
            }
        }
    }
}
