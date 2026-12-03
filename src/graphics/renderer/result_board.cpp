module carrotRide.resultBoard;

import std;
import raylib;
import carrotRide.geometry;
import carrotRide.sprite;
import carrotRide.texture;

namespace carrotRide
{
    namespace
    {
        namespace files
        {
            const std::string panel{"ui/panel.png"};
            const std::string title{"ui/title_lost.png"};
            const std::string distanceLabel{"ui/label_distance.png"};
            const std::string recordLabel{"ui/label_record.png"};
            const std::string digits{"ui/digits.png"};
            const std::string retryButton{"ui/button_retry.png"};
            const std::string menuLabel{"ui/label_menu.png"};
            const std::string unlockedBanner{"ui/banner_unlocked.png"};
        }

        namespace layout
        {
            constexpr Point title{.x = 30.0f, .y = 23.0f};
            constexpr Point distanceLabel{.x = 28.0f, .y = 64.0f};
            constexpr Point recordLabel{.x = 28.0f, .y = 82.0f};
            constexpr float distanceRow{60.0f};
            constexpr float recordRow{78.0f};
            constexpr float unitX{182.0f};
            constexpr float unitGap{3.0f};
            constexpr Point digitCell{.x = 10.0f, .y = 14.0f};
            constexpr int unitGlyph{10};
            constexpr Point retryButton{.x = 46.0f, .y = 101.0f};
            constexpr Point buttonCell{.x = 128.0f, .y = 28.0f};
            constexpr float menuLabelY{132.0f};
            constexpr float unlockedBannerY{74.0f};
        }

        constexpr float buttonBlink{0.5f};

        void DrawOnBoard(const Texture& texture, const Box& source, const Point origin, const Point position)
        {
            texture.Draw(source, Box{.x = origin.x + position.x * Sprite::scale,
                                     .y = origin.y + position.y * Sprite::scale,
                                     .width = source.width * Sprite::scale,
                                     .height = source.height * Sprite::scale});
        }

        void DrawNumber(const Texture& digits, const int value, const Point origin, const float row)
        {
            const auto text = std::to_string(value);
            const auto left = layout::unitX - layout::unitGap - layout::digitCell.x * static_cast<float>(text.size());
            const auto glyph = [&](const int index)
            {
                return Box{.x = static_cast<float>(index) * layout::digitCell.x, .width = layout::digitCell.x,
                           .height = layout::digitCell.y};
            };
            for (auto index = std::size_t{0}; index < text.size(); ++index)
            {
                const auto x = left + layout::digitCell.x * static_cast<float>(index);
                DrawOnBoard(digits, glyph(text[index] - '0'), origin, Point{.x = x, .y = row});
            }
            DrawOnBoard(digits, glyph(layout::unitGlyph), origin, Point{.x = layout::unitX, .y = row});
        }
    }

    ResultBoard::ResultBoard()
        : panel{files::panel}, title{files::title}, distanceLabel{files::distanceLabel},
          recordLabel{files::recordLabel}, digits{files::digits}, retryButton{files::retryButton},
          menuLabel{files::menuLabel}, unlockedBanner{files::unlockedBanner}
    {
    }

    void ResultBoard::Draw(const int distance, const int record, const bool unlocked) const
    {
        const auto origin = Point{.x = (world::width - panel.GetWidth() * Sprite::scale) / 2.0f,
                                  .y = (world::height - panel.GetHeight() * Sprite::scale) / 2.0f};
        DrawOnBoard(panel, panel.GetBounds(), origin, Point{});
        DrawOnBoard(title, title.GetBounds(), origin, layout::title);
        DrawOnBoard(distanceLabel, distanceLabel.GetBounds(), origin, layout::distanceLabel);
        DrawOnBoard(recordLabel, recordLabel.GetBounds(), origin, layout::recordLabel);
        DrawNumber(digits, distance, origin, layout::distanceRow);
        DrawNumber(digits, record, origin, layout::recordRow);
        const auto highlighted = static_cast<int>(raylib::GetTime() / buttonBlink) % 2;
        const auto buttonFrame = Box{.y = static_cast<float>(highlighted) * layout::buttonCell.y,
                                     .width = layout::buttonCell.x, .height = layout::buttonCell.y};
        DrawOnBoard(retryButton, buttonFrame, origin, layout::retryButton);
        const auto menuLabelX = layout::retryButton.x + (layout::buttonCell.x - menuLabel.GetWidth()) / 2.0f;
        DrawOnBoard(menuLabel, menuLabel.GetBounds(), origin, Point{.x = menuLabelX, .y = layout::menuLabelY});
        if (unlocked)
        {
            const auto bannerX = (world::width / Sprite::scale - unlockedBanner.GetWidth()) / 2.0f;
            DrawOnBoard(unlockedBanner, unlockedBanner.GetBounds(), Point{},
                        Point{.x = bannerX, .y = layout::unlockedBannerY});
        }
    }
}
