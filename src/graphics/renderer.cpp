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

        namespace art
        {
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
            constexpr int distanceY{5};
            constexpr int distanceFontSize{30};
            constexpr float lostShade{0.4f};
        }

        namespace board
        {
            const std::string panelFile{"ui/panel.png"};
            const std::string titleFile{"ui/title_lost.png"};
            const std::string distanceLabelFile{"ui/label_distance.png"};
            const std::string recordLabelFile{"ui/label_record.png"};
            const std::string digitsFile{"ui/digits.png"};
            const std::string buttonFile{"ui/button_retry.png"};
            constexpr Point title{.x = 30.0f, .y = 23.0f};
            constexpr Point distanceLabel{.x = 28.0f, .y = 64.0f};
            constexpr Point recordLabel{.x = 28.0f, .y = 82.0f};
            constexpr float distanceRow{60.0f};
            constexpr float recordRow{78.0f};
            constexpr float unitX{182.0f};
            constexpr float unitGap{3.0f};
            constexpr Point digitCell{.x = 10.0f, .y = 14.0f};
            constexpr int unitGlyph{10};
            constexpr Point button{.x = 46.0f, .y = 101.0f};
            constexpr Point buttonCell{.x = 128.0f, .y = 28.0f};
            constexpr float buttonBlink{0.5f};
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

        void DrawOnBoard(const Texture& texture, const Box& source, const Point origin, const Point position)
        {
            texture.Draw(source, Box{.x = origin.x + position.x * Sprite::scale,
                                     .y = origin.y + position.y * Sprite::scale,
                                     .width = source.width * Sprite::scale,
                                     .height = source.height * Sprite::scale});
        }

        Box Whole(const Texture& texture)
        {
            return Box{.width = texture.GetWidth(), .height = texture.GetHeight()};
        }

        void DrawNumber(const Texture& digits, const int value, const Point origin, const float row)
        {
            const auto text = std::to_string(value);
            const auto left = board::unitX - board::unitGap - board::digitCell.x * static_cast<float>(text.size());
            const auto glyph = [&](const int index)
            {
                return Box{.x = static_cast<float>(index) * board::digitCell.x, .width = board::digitCell.x,
                           .height = board::digitCell.y};
            };
            for (auto index = std::size_t{0}; index < text.size(); ++index)
            {
                const auto x = left + board::digitCell.x * static_cast<float>(index);
                DrawOnBoard(digits, glyph(text[index] - '0'), origin, Point{.x = x, .y = row});
            }
            DrawOnBoard(digits, glyph(board::unitGlyph), origin, Point{.x = board::unitX, .y = row});
        }
    }

    Renderer::Renderer()
        : sky{background::sky.file}, stadium{background::stadium.file}, hills{background::hills.file},
          ground{background::ground.file}, playerSheet{SheetFile(Sheet::PLAYER)}, post{SheetFile(Sheet::POST)},
          beam{SheetFile(Sheet::BEAM)}, horseshoe{SheetFile(Sheet::HORSESHOE)}, speedLines{art::speedLinesFile},
          warning{art::warningFile}, panel{board::panelFile}, titleLost{board::titleFile},
          labelDistance{board::distanceLabelFile}, labelRecord{board::recordLabelFile}, digits{board::digitsFile},
          retryButton{board::buttonFile}
    {
    }

    void Renderer::Draw(const Game& game, const int record) const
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
            DrawResultBoard(game.GetDistance(), record);
        }
    }

    void Renderer::DrawResultBoard(const int distance, const int record) const
    {
        const auto origin = Point{.x = (world::width - panel.GetWidth() * Sprite::scale) / 2.0f,
                                  .y = (world::height - panel.GetHeight() * Sprite::scale) / 2.0f};
        DrawOnBoard(panel, Whole(panel), origin, Point{});
        DrawOnBoard(titleLost, Whole(titleLost), origin, board::title);
        DrawOnBoard(labelDistance, Whole(labelDistance), origin, board::distanceLabel);
        DrawOnBoard(labelRecord, Whole(labelRecord), origin, board::recordLabel);
        DrawNumber(digits, distance, origin, board::distanceRow);
        DrawNumber(digits, record, origin, board::recordRow);
        const auto highlighted = static_cast<int>(raylib::GetTime() / board::buttonBlink) % 2;
        const auto buttonFrame = Box{.y = static_cast<float>(highlighted) * board::buttonCell.y,
                                     .width = board::buttonCell.x, .height = board::buttonCell.y};
        DrawOnBoard(retryButton, buttonFrame, origin, board::button);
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
