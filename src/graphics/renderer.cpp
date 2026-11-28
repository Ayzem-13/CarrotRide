module carrotRide.renderer;

import std;
import raylib;
import carrotRide.config;
import carrotRide.game;
import carrotRide.obstacle;
import carrotRide.missile;
import carrotRide.zapper;
import carrotRide.window;

namespace carrotRide
{
    void DrawGame(const Game& game)
    {
        constexpr auto screenWidth = static_cast<float>(config::window::width);
        constexpr auto wallThickness = config::world::wallThickness;

        const auto& player = game.GetPlayer();
        const auto frame = Frame{raylib::rayWhite};
        frame.DrawRectangle(0.0f, 0.0f, screenWidth, wallThickness, raylib::gray);
        frame.DrawRectangle(0.0f, config::world::height - wallThickness, screenWidth, wallThickness, raylib::gray);
        {
            const auto camera = Camera{player.GetX(), config::player::startX};
            for (const auto& obstacle : game.GetLevel().GetObstacles())
            {
                if (const auto* zapper = dynamic_cast<const Zapper*>(obstacle.get()))
                {
                    const auto start = zapper->GetStart();
                    const auto end = zapper->GetEnd();
                    const auto radius = zapper->GetThickness() / 2.0f;
                    frame.DrawLine(start.x, start.y, end.x, end.y, zapper->GetThickness(), raylib::gold);
                    frame.DrawCircle(start.x, start.y, radius, raylib::darkGray);
                    frame.DrawCircle(end.x, end.y, radius, raylib::darkGray);
                    if (const auto* rotating = dynamic_cast<const RotatingZapper*>(zapper))
                    {
                        const auto center = rotating->GetCenter();
                        frame.DrawCircle(center.x, center.y, radius, raylib::darkGray);
                    }
                }
                else if (const auto* missile = dynamic_cast<const Missile*>(obstacle.get()))
                {
                    const auto position = missile->GetPosition();
                    const auto rocket = missile->GetBounds();
                    switch (missile->GetState())
                    {
                    case MissileState::WAITING:
                        break;
                    case MissileState::WARNING:
                        frame.DrawCircle(position.x, position.y, config::missile::signRadius, raylib::orange);
                        break;
                    case MissileState::LOCKED:
                        frame.DrawCircle(position.x, position.y, config::missile::signRadius, raylib::red);
                        break;
                    case MissileState::FLYING:
                        frame.DrawRectangle(rocket.x, rocket.y, rocket.width, rocket.height, raylib::red);
                        frame.DrawCircle(rocket.x + rocket.width - config::missile::flameRadius, position.y,
                                         config::missile::flameRadius, raylib::orange);
                        break;
                    }
                }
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
