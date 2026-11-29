module carrotRide.renderer;

import std;
import raylib;
import carrotRide.config;
import carrotRide.game;
import carrotRide.geometry;
import carrotRide.obstacle;
import carrotRide.missile;
import carrotRide.player;
import carrotRide.zapper;
import carrotRide.texture;
import carrotRide.window;

namespace carrotRide
{
    namespace
    {
        void DrawLayer(const Texture& texture, const config::Layer& layer, const float cameraX)
        {
            const auto width = texture.GetWidth() * config::sprite::scale;
            const auto height = texture.GetHeight() * config::sprite::scale;
            const auto left = -std::fmod(cameraX * layer.scroll, width);
            const auto source = Box{.width = texture.GetWidth(), .height = texture.GetHeight()};
            texture.Draw(source, Box{.x = left, .y = layer.y, .width = width, .height = height});
            texture.Draw(source, Box{.x = left + width, .y = layer.y, .width = width, .height = height});
        }

        const config::Animation& ChooseAnimation(const Game& game)
        {
            const auto& player = game.GetPlayer();
            if (game.GetState() == GameState::LOST)
            {
                return config::sprite::hit;
            }
            if (player.GetJetpack() == Jetpack::ON)
            {
                return config::sprite::fly;
            }
            if (player.GetY() >= config::player::floorY)
            {
                return config::sprite::run;
            }
            return config::sprite::fall;
        }

        Box FrameOf(const config::Animation& animation, const Point cell)
        {
            const auto step = static_cast<int>(raylib::GetTime() / animation.frameTime);
            const auto column = animation.firstFrame + step % animation.frameCount;
            return Box{.x = static_cast<float>(column) * cell.x, .y = static_cast<float>(animation.row) * cell.y,
                       .width = cell.x, .height = cell.y};
        }

        void DrawPlayer(const Texture& sheet, const Game& game)
        {
            constexpr auto cell = config::sprite::playerCell;
            constexpr auto torso = config::sprite::playerTorso;
            constexpr auto scale = config::sprite::scale;
            const auto box = game.GetPlayer().GetBox();
            sheet.Draw(FrameOf(ChooseAnimation(game), cell),
                       Box{.x = box.x + box.width / 2.0f - torso.x * scale,
                           .y = box.y + box.height / 2.0f - torso.y * scale,
                           .width = cell.x * scale, .height = cell.y * scale});
        }

        void DrawZapper(const Frame& frame, const Zapper& zapper)
        {
            const auto start = zapper.GetStart();
            const auto end = zapper.GetEnd();
            const auto radius = zapper.GetThickness() / 2.0f;
            frame.DrawLine(start.x, start.y, end.x, end.y, zapper.GetThickness(), raylib::gold);
            frame.DrawCircle(start.x, start.y, radius, raylib::darkGray);
            frame.DrawCircle(end.x, end.y, radius, raylib::darkGray);
            if (const auto* rotating = dynamic_cast<const RotatingZapper*>(&zapper))
            {
                const auto center = rotating->GetCenter();
                frame.DrawCircle(center.x, center.y, radius, raylib::darkGray);
            }
        }

        void DrawMissile(const Frame& frame, const Missile& missile)
        {
            const auto position = missile.GetPosition();
            const auto rocket = missile.GetBounds();
            switch (missile.GetState())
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

        void DrawLabel(const Frame& frame, const config::Label& label, const raylib::Color color)
        {
            frame.DrawCenteredText(label.text, label.y, label.fontSize, color);
        }
    }

    void Renderer::Draw(const Game& game) const
    {
        constexpr auto screenWidth = static_cast<float>(config::window::width);
        constexpr auto wallThickness = config::world::wallThickness;

        const auto& player = game.GetPlayer();
        const auto frame = Frame{raylib::rayWhite};
        DrawLayer(sky, config::background::sky, player.GetX());
        DrawLayer(stadium, config::background::stadium, player.GetX());
        DrawLayer(hills, config::background::hills, player.GetX());
        DrawLayer(ground, config::background::ground, player.GetX());
        frame.DrawRectangle(0.0f, 0.0f, screenWidth, wallThickness,
                            raylib::Fade(raylib::black, config::background::ceilingShade));
        {
            const auto camera = Camera{player.GetX(), config::player::startX};
            for (const auto& obstacle : game.GetLevel().GetObstacles())
            {
                if (const auto* zapper = dynamic_cast<const Zapper*>(obstacle.get()))
                {
                    DrawZapper(frame, *zapper);
                }
                else if (const auto* missile = dynamic_cast<const Missile*>(obstacle.get()))
                {
                    DrawMissile(frame, *missile);
                }
            }
            DrawPlayer(playerSheet, game);
        }
        frame.DrawCenteredText(std::format("{} m", game.GetDistance()), config::message::distanceY,
                               config::message::distanceFontSize, raylib::rayWhite);
        if (game.GetState() == GameState::LOST)
        {
            frame.DrawRectangle(0.0f, 0.0f, screenWidth, config::world::height,
                                raylib::Fade(raylib::black, config::message::lostShade));
            DrawLabel(frame, config::message::lost, raylib::red);
            DrawLabel(frame, config::message::restart, raylib::rayWhite);
        }
    }
}
