module carrotRide.renderer;

import std;
import raylib;
import carrotRide.game;
import carrotRide.geometry;
import carrotRide.obstacle;
import carrotRide.missile;
import carrotRide.player;
import carrotRide.sprite;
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

        struct Label
        {
            std::string text{};
            int y{};
            int fontSize{};
        };

        namespace art
        {
            const std::string playerFile{"sprites/player.png"};
            const std::string postFile{"sprites/barrier_post.png"};
            const std::string beamFile{"sprites/barrier_beam.png"};
            const std::string horseshoeFile{"sprites/horseshoe.png"};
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

        Box Around(const Point center, const float width, const float height)
        {
            return Box{.x = center.x - width / 2.0f, .y = center.y - height / 2.0f, .width = width, .height = height};
        }

        void DrawLayer(const Texture& texture, const Layer& layer, const float cameraX)
        {
            const auto width = texture.GetWidth() * Sprite::scale;
            const auto height = texture.GetHeight() * Sprite::scale;
            const auto left = -std::fmod(cameraX * layer.scroll, width);
            const auto source = Box{.width = texture.GetWidth(), .height = texture.GetHeight()};
            texture.Draw(source, Box{.x = left, .y = layer.y, .width = width, .height = height});
            texture.Draw(source, Box{.x = left + width, .y = layer.y, .width = width, .height = height});
        }

        void DrawSprite(const Texture& texture, const Sprite& sprite)
        {
            texture.Draw(sprite.cell,
                         Around(sprite.center, sprite.cell.width * Sprite::scale, sprite.cell.height * Sprite::scale),
                         sprite.rotation);
        }

        void DrawMissileEffects(const Texture& warning, const Texture& speedLines, const Missile& missile)
        {
            constexpr auto signCell = art::warningCell;
            const auto time = static_cast<float>(raylib::GetTime());
            const auto position = missile.GetPosition();
            const auto sign = Around(position, signCell.x * Sprite::scale, signCell.y * Sprite::scale);
            switch (missile.GetState())
            {
            case MissileState::WAITING:
                break;
            case MissileState::WARNING:
                warning.Draw(art::warning.CellAt(signCell, time), sign);
                break;
            case MissileState::LOCKED:
                warning.Draw(art::locked.CellAt(signCell, time), sign);
                break;
            case MissileState::FLYING:
            {
                const auto width = speedLines.GetWidth() * Sprite::scale;
                const auto height = speedLines.GetHeight() * Sprite::scale;
                speedLines.Draw(Box{.width = speedLines.GetWidth(), .height = speedLines.GetHeight()},
                                Box{.x = position.x, .y = position.y - height / 2.0f, .width = width, .height = height});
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
          ground{background::ground.file}, playerSheet{art::playerFile}, post{art::postFile},
          beam{art::beamFile}, horseshoe{art::horseshoeFile}, speedLines{art::speedLinesFile},
          warning{art::warningFile}
    {
    }

    void Renderer::Draw(const Game& game) const
    {
        constexpr auto screenWidth = world::width;
        constexpr auto wallThickness = world::wallThickness;

        const auto& player = game.GetPlayer();
        const auto time = game.GetTime();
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
                if (const auto* missile = dynamic_cast<const Missile*>(obstacle.get()))
                {
                    DrawMissileEffects(warning, speedLines, *missile);
                }
                for (const auto& sprite : obstacle->GetSprites(time))
                {
                    DrawSprite(TextureOf(sprite.sheet), sprite);
                }
            }
            const auto playerSprite = player.GetSprite(time);
            DrawSprite(TextureOf(playerSprite.sheet), playerSprite);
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

    const Texture& Renderer::TextureOf(const Sheet sheet) const
    {
        switch (sheet)
        {
        case Sheet::PLAYER:
            return playerSheet;
        case Sheet::POST:
            return post;
        case Sheet::BEAM:
            return beam;
        case Sheet::HORSESHOE:
            return horseshoe;
        }
        std::unreachable();
    }
}
