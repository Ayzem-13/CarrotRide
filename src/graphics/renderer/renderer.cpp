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
        constexpr float skyScroll{0.12f};
        constexpr float stadiumScroll{0.38f};
        constexpr float hillsScroll{0.72f};
        constexpr float groundScroll{1.0f};
        constexpr float groundY{588.0f};

        Scenery SceneryIn(const std::string& folder)
        {
            return Scenery{
                .sky = {.file = folder + "/sky.png", .scroll = skyScroll},
                .stadium = {.file = folder + "/stadium.png", .scroll = stadiumScroll},
                .hills = {.file = folder + "/hills.png", .scroll = hillsScroll},
                .ground = {.file = folder + "/ground.png", .scroll = groundScroll, .y = groundY}
            };
        }

        constexpr float ceilingShade{0.5f};

        namespace message
        {
            constexpr int distanceY{5};
            constexpr int distanceFontSize{30};
            constexpr float lostShade{0.4f};
        }
    }

    Renderer::Renderer() : daytime{SceneryIn("background/day")}, night{SceneryIn("background/night")}
    {
    }

    void Renderer::Draw(const Game& game, const int record) const
    {
        const auto& player = game.GetPlayer();
        const auto time = game.GetTime();
        const auto frame = Frame{raylib::rayWhite};
        daytime.Draw(player.GetX());
        night.Draw(player.GetX(), game.GetNightfall());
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
