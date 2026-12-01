module carrotRide.renderer;

import std;
import raylib;
import carrotRide.backdrop;
import carrotRide.game;
import carrotRide.geometry;
import carrotRide.missile;
import carrotRide.player;
import carrotRide.window;

namespace carrotRide
{
    namespace
    {
        const Scenery daytime{
            .sky = {.file = "background/sky.png", .scroll = 0.12f},
            .stadium = {.file = "background/stadium.png", .scroll = 0.38f},
            .hills = {.file = "background/hills.png", .scroll = 0.72f},
            .ground = {.file = "background/ground.png", .scroll = 1.0f, .y = 588.0f}
        };
        constexpr float ceilingShade{0.5f};

        namespace message
        {
            constexpr int distanceY{5};
            constexpr int distanceFontSize{30};
            constexpr float lostShade{0.4f};
        }
    }

    Renderer::Renderer() : backdrop{daytime}
    {
    }

    void Renderer::Draw(const Game& game, const int record) const
    {
        const auto& player = game.GetPlayer();
        const auto time = game.GetTime();
        const auto frame = Frame{raylib::rayWhite};
        backdrop.Draw(player.GetX());
        frame.DrawRectangle(0.0f, 0.0f, world::width, world::wallThickness, raylib::Fade(raylib::black, ceilingShade));
        {
            const auto camera = Camera{player.GetX(), Player::startX};
            for (const auto& obstacle : game.GetLevel().GetObstacles())
            {
                if (const auto* missile = dynamic_cast<const Missile*>(obstacle.get()))
                {
                    missileEffects.Draw(*missile);
                }
                for (const auto& sprite : obstacle->GetSprites(time))
                {
                    sheets.Draw(sprite);
                }
            }
            sheets.Draw(player.GetSprite(time));
        }
        frame.DrawCenteredText(std::format("{} m", game.GetDistance()), message::distanceY,
                               message::distanceFontSize, raylib::rayWhite);
        if (game.GetState() == GameState::LOST)
        {
            frame.DrawRectangle(0.0f, 0.0f, world::width, world::height, raylib::Fade(raylib::black, message::lostShade));
            resultBoard.Draw(game.GetDistance(), record);
        }
    }
}
