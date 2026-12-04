module carrotRide.menuScreen;

import std;
import carrotRide.geometry;
import carrotRide.menu;
import carrotRide.progress;
import carrotRide.sprite;
import carrotRide.texture;

namespace carrotRide
{
    namespace
    {
        namespace files
        {
            const std::string logo{"ui/title_logo.png"};
            const std::string cards{"ui/level_cards.png"};
            const std::string orbitCard{"ui/level_card_orbit.png"};
            const std::string hint{"ui/menu_hint.png"};
            const std::string recordLabel{"ui/label_record.png"};
            const std::string digits{"ui/digits.png"};
        }

        namespace layout
        {
            constexpr float logoY{14.0f};
            constexpr float cardsY{84.0f};
            constexpr Point card{.x = 144.0f, .y = 168.0f};
            constexpr float cardGap{32.0f};
            constexpr float recordY{260.0f};
            constexpr float hintY{284.0f};
            constexpr float labelDrop{4.0f};
            constexpr float labelGap{6.0f};
            constexpr Point digitCell{.x = 10.0f, .y = 14.0f};
            constexpr int unitGlyph{10};
        }

        constexpr float screenWidth{world::width / Sprite::scale};

        void DrawOnScreen(const Texture& texture, const Box& source, const Point position)
        {
            texture.Draw(source, Box{
                             .x = position.x * Sprite::scale, .y = position.y * Sprite::scale,
                             .width = source.width * Sprite::scale,
                             .height = source.height * Sprite::scale
                         });
        }

        float CenteredX(const float width)
        {
            return (screenWidth - width) / 2.0f;
        }

        Box Glyph(const int index)
        {
            return Box{
                .x = static_cast<float>(index) * layout::digitCell.x, .width = layout::digitCell.x,
                .height = layout::digitCell.y
            };
        }
    }

    MenuScreen::MenuScreen()
        : logo{files::logo}, cards{files::cards}, orbitCard{files::orbitCard}, hint{files::hint},
          recordLabel{files::recordLabel},
          digits{files::digits}
    {
    }

    void MenuScreen::Draw(const Menu& menu, const PlayerProgress& progress) const
    {
        DrawOnScreen(logo, logo.GetBounds(), Point{.x = CenteredX(logo.GetWidth()), .y = layout::logoY});
        DrawCards(menu, progress);
        DrawOnScreen(hint, hint.GetBounds(), Point{.x = CenteredX(hint.GetWidth()), .y = layout::hintY});
        if (const auto course = menu.GetSelected(); progress.IsUnlocked(course))
        {
            DrawRecord(progress.GetRecord(course));
        }
    }

    void MenuScreen::DrawCards(const Menu& menu, const PlayerProgress& progress) const
    {
        const auto count = static_cast<float>(Menu::courses.size());
        auto x = CenteredX(count * layout::card.x + (count - 1.0f) * layout::cardGap);
        for (auto row = std::size_t{0}; row < Menu::courses.size(); ++row)
        {
            const auto course = Menu::courses[row];
            const auto orbitOpen = course == Course::ORBIT && progress.IsUnlocked(course);
            const auto column = course == menu.GetSelected() ? 1.0f : 0.0f;
            const auto cell = Box{
                .x = column * layout::card.x,
                .y = orbitOpen ? 0.0f : static_cast<float>(row) * layout::card.y,
                .width = layout::card.x, .height = layout::card.y
            };
            DrawOnScreen(orbitOpen ? orbitCard : cards, cell, Point{.x = x, .y = layout::cardsY});
            x += layout::card.x + layout::cardGap;
        }
    }

    void MenuScreen::DrawRecord(const int record) const
    {
        const auto text = std::to_string(record);
        const auto numberWidth = layout::digitCell.x * static_cast<float>(text.size() + 1);
        auto x = CenteredX(recordLabel.GetWidth() + layout::labelGap + numberWidth);
        DrawOnScreen(recordLabel, recordLabel.GetBounds(), Point{.x = x, .y = layout::recordY + layout::labelDrop});
        x += recordLabel.GetWidth() + layout::labelGap;
        for (const auto digit : text)
        {
            DrawOnScreen(digits, Glyph(digit - '0'), Point{.x = x, .y = layout::recordY});
            x += layout::digitCell.x;
        }
        DrawOnScreen(digits, Glyph(layout::unitGlyph), Point{.x = x, .y = layout::recordY});
    }
}
