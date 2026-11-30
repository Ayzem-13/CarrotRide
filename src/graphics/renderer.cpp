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
            if (game.GetState() != GameState::PLAYING)
            {
                return player.IsOnFloor() ? config::sprite::stunned : config::sprite::tumble;
            }
            if (player.GetJetpack() == Jetpack::ON)
            {
                return config::sprite::fly;
            }
            if (player.IsOnFloor())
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

        Box Around(const Point center, const float width, const float height)
        {
            return Box{.x = center.x - width / 2.0f, .y = center.y - height / 2.0f, .width = width, .height = height};
        }

        void DrawZapper(const Texture& post, const Texture& beam, const Zapper& zapper)
        {
            constexpr auto scale = config::sprite::scale;
            constexpr auto cell = config::sprite::beamCell;
            const auto start = zapper.GetStart();
            const auto end = zapper.GetEnd();
            const auto length = std::hypot(end.x - start.x, end.y - start.y);
            const auto direction = Point{.x = (end.x - start.x) / length, .y = (end.y - start.y) / length};
            const auto rotation = std::atan2(direction.y, direction.x) * 180.0f / std::numbers::pi_v<float> - 90.0f;
            const auto tileLength = (cell.y - config::sprite::beamOverlap) * scale;
            const auto tiles = static_cast<int>(std::ceil(length / tileLength));
            const auto first = (length - static_cast<float>(tiles - 1) * tileLength) / 2.0f;
            const auto source = FrameOf(config::sprite::beam, cell);
            for (auto i = 0; i < tiles; ++i)
            {
                const auto distance = first + static_cast<float>(i) * tileLength;
                const auto center = Point{.x = start.x + direction.x * distance, .y = start.y + direction.y * distance};
                beam.Draw(source, Around(center, cell.x * scale, cell.y * scale), rotation);
            }
            const auto whole = Box{.width = post.GetWidth(), .height = post.GetHeight()};
            const auto width = post.GetWidth() * scale;
            const auto height = post.GetHeight() * scale;
            post.Draw(whole, Around(start, width, height), rotation);
            post.Draw(whole, Around(end, width, height), rotation + 180.0f);
        }

        void DrawMissile(const Texture& warning, const Texture& horseshoe, const Texture& speedLines,
                         const Missile& missile)
        {
            constexpr auto scale = config::sprite::scale;
            constexpr auto signCell = config::sprite::warningCell;
            constexpr auto horseshoeCell = config::sprite::horseshoeCell;
            const auto position = missile.GetPosition();
            const auto sign = Around(position, signCell.x * scale, signCell.y * scale);
            switch (missile.GetState())
            {
            case MissileState::WAITING:
                break;
            case MissileState::WARNING:
                warning.Draw(FrameOf(config::sprite::warning, signCell), sign);
                break;
            case MissileState::LOCKED:
                warning.Draw(FrameOf(config::sprite::locked, signCell), sign);
                break;
            case MissileState::FLYING:
            {
                const auto width = speedLines.GetWidth() * scale;
                const auto height = speedLines.GetHeight() * scale;
                speedLines.Draw(Box{.width = speedLines.GetWidth(), .height = speedLines.GetHeight()},
                                Box{.x = position.x, .y = position.y - height / 2.0f, .width = width, .height = height});
                horseshoe.Draw(FrameOf(config::sprite::horseshoe, horseshoeCell),
                               Around(position, horseshoeCell.x * scale, horseshoeCell.y * scale));
                break;
            }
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
                    DrawZapper(post, beam, *zapper);
                }
                else if (const auto* missile = dynamic_cast<const Missile*>(obstacle.get()))
                {
                    DrawMissile(warning, horseshoe, speedLines, *missile);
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
