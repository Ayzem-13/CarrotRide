module carrotRide.renderer;

import std;
import raylib;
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
        struct Layer
        {
            std::string file{};
            float scroll{};
            float y{};
        };

        struct Animation
        {
            int row{};
            int firstFrame{};
            int frameCount{};
            float frameTime{};
        };

        struct Label
        {
            std::string text{};
            int y{};
            int fontSize{};
        };

        namespace sprite
        {
            constexpr float scale{2.0f};
            const std::string playerFile{"sprites/player.png"};
            constexpr Point playerCell{.x = 64.0f, .y = 64.0f};
            constexpr Point playerTorso{.x = 41.5f, .y = 32.0f};
            constexpr Animation run{.row = 0, .frameCount = 8, .frameTime = 0.08f};
            constexpr Animation fly{.row = 2, .frameCount = 8, .frameTime = 0.08f};
            constexpr Animation fall{.row = 3, .frameCount = 4, .frameTime = 0.1f};
            constexpr Animation tumble{.row = 6, .frameCount = 3, .frameTime = 0.1f};
            constexpr Animation stunned{.row = 6, .firstFrame = 3, .frameCount = 1, .frameTime = 1.0f};
            const std::string postFile{"sprites/barrier_post.png"};
            const std::string beamFile{"sprites/barrier_beam.png"};
            constexpr Point beamCell{.x = 22.0f, .y = 16.0f};
            constexpr Animation beam{.frameCount = 3, .frameTime = 0.1f};
            constexpr float beamOverlap{1.0f};
            const std::string horseshoeFile{"sprites/horseshoe.png"};
            constexpr Point horseshoeCell{.x = 34.0f, .y = 34.0f};
            constexpr Animation horseshoe{.frameCount = 4, .frameTime = 0.07f};
            const std::string speedLinesFile{"sprites/speed_lines.png"};
            const std::string warningFile{"sprites/warning.png"};
            constexpr Point warningCell{.x = 26.0f, .y = 26.0f};
            constexpr Animation warning{.frameCount = 2, .frameTime = 0.15f};
            constexpr Animation locked{.frameCount = 1, .frameTime = 1.0f};
        }

        namespace background
        {
            const Layer sky{.file = "background/sky.png", .scroll = 0.12f};
            const Layer stadium{.file = "background/stadium.png", .scroll = 0.38f};
            const Layer hills{.file = "background/hills.png", .scroll = 0.72f};
            const Layer ground{.file = "background/ground.png", .scroll = 1.0f, .y = 588.0f};
            constexpr float ceilingShade{0.5f};
        }

        namespace message
        {
            const Label lost{.text = "Perdu !", .y = 280, .fontSize = 80};
            const Label restart{.text = "Appuie sur Entrée pour rejouer", .y = 380, .fontSize = 30};
            constexpr int distanceY{5};
            constexpr int distanceFontSize{30};
            constexpr float lostShade{0.4f};
        }

        void DrawLayer(const Texture& texture, const Layer& layer, const float cameraX)
        {
            const auto width = texture.GetWidth() * sprite::scale;
            const auto height = texture.GetHeight() * sprite::scale;
            const auto left = -std::fmod(cameraX * layer.scroll, width);
            const auto source = Box{.width = texture.GetWidth(), .height = texture.GetHeight()};
            texture.Draw(source, Box{.x = left, .y = layer.y, .width = width, .height = height});
            texture.Draw(source, Box{.x = left + width, .y = layer.y, .width = width, .height = height});
        }

        const Animation& ChooseAnimation(const Game& game)
        {
            const auto& player = game.GetPlayer();
            if (game.GetState() != GameState::PLAYING)
            {
                return player.IsOnFloor() ? sprite::stunned : sprite::tumble;
            }
            if (player.GetJetpack() == Jetpack::ON)
            {
                return sprite::fly;
            }
            if (player.IsOnFloor())
            {
                return sprite::run;
            }
            return sprite::fall;
        }

        Box FrameOf(const Animation& animation, const Point cell)
        {
            const auto step = static_cast<int>(raylib::GetTime() / animation.frameTime);
            const auto column = animation.firstFrame + step % animation.frameCount;
            return Box{.x = static_cast<float>(column) * cell.x, .y = static_cast<float>(animation.row) * cell.y,
                       .width = cell.x, .height = cell.y};
        }

        void DrawPlayer(const Texture& sheet, const Game& game)
        {
            constexpr auto cell = sprite::playerCell;
            constexpr auto torso = sprite::playerTorso;
            constexpr auto scale = sprite::scale;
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
            constexpr auto scale = sprite::scale;
            constexpr auto cell = sprite::beamCell;
            const auto start = zapper.GetStart();
            const auto end = zapper.GetEnd();
            const auto length = std::hypot(end.x - start.x, end.y - start.y);
            const auto direction = Point{.x = (end.x - start.x) / length, .y = (end.y - start.y) / length};
            const auto rotation = std::atan2(direction.y, direction.x) * 180.0f / std::numbers::pi_v<float> - 90.0f;
            const auto tileLength = (cell.y - sprite::beamOverlap) * scale;
            const auto tiles = static_cast<int>(std::ceil(length / tileLength));
            const auto first = (length - static_cast<float>(tiles - 1) * tileLength) / 2.0f;
            const auto source = FrameOf(sprite::beam, cell);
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
            constexpr auto scale = sprite::scale;
            constexpr auto signCell = sprite::warningCell;
            constexpr auto horseshoeCell = sprite::horseshoeCell;
            const auto position = missile.GetPosition();
            const auto sign = Around(position, signCell.x * scale, signCell.y * scale);
            switch (missile.GetState())
            {
            case MissileState::WAITING:
                break;
            case MissileState::WARNING:
                warning.Draw(FrameOf(sprite::warning, signCell), sign);
                break;
            case MissileState::LOCKED:
                warning.Draw(FrameOf(sprite::locked, signCell), sign);
                break;
            case MissileState::FLYING:
            {
                const auto width = speedLines.GetWidth() * scale;
                const auto height = speedLines.GetHeight() * scale;
                speedLines.Draw(Box{.width = speedLines.GetWidth(), .height = speedLines.GetHeight()},
                                Box{.x = position.x, .y = position.y - height / 2.0f, .width = width, .height = height});
                horseshoe.Draw(FrameOf(sprite::horseshoe, horseshoeCell),
                               Around(position, horseshoeCell.x * scale, horseshoeCell.y * scale));
                break;
            }
            }
        }

        void DrawLabel(const Frame& frame, const Label& label, const raylib::Color color)
        {
            frame.DrawCenteredText(label.text, label.y, label.fontSize, color);
        }
    }

    Renderer::Renderer()
        : sky{background::sky.file}, stadium{background::stadium.file}, hills{background::hills.file},
          ground{background::ground.file}, playerSheet{sprite::playerFile}, post{sprite::postFile},
          beam{sprite::beamFile}, horseshoe{sprite::horseshoeFile}, speedLines{sprite::speedLinesFile},
          warning{sprite::warningFile}
    {
    }

    void Renderer::Draw(const Game& game) const
    {
        constexpr auto screenWidth = world::width;
        constexpr auto wallThickness = world::wallThickness;

        const auto& player = game.GetPlayer();
        const auto frame = Frame{raylib::rayWhite};
        DrawLayer(sky, background::sky, player.GetX());
        DrawLayer(stadium, background::stadium, player.GetX());
        DrawLayer(hills, background::hills, player.GetX());
        DrawLayer(ground, background::ground, player.GetX());
        frame.DrawRectangle(0.0f, 0.0f, screenWidth, wallThickness,
                            raylib::Fade(raylib::black, background::ceilingShade));
        {
            const auto camera = Camera{player.GetX(), Player::startX};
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
        frame.DrawCenteredText(std::format("{} m", game.GetDistance()), message::distanceY,
                               message::distanceFontSize, raylib::rayWhite);
        if (game.GetState() == GameState::LOST)
        {
            frame.DrawRectangle(0.0f, 0.0f, screenWidth, world::height,
                                raylib::Fade(raylib::black, message::lostShade));
            DrawLabel(frame, message::lost, raylib::red);
            DrawLabel(frame, message::restart, raylib::rayWhite);
        }
    }
}
