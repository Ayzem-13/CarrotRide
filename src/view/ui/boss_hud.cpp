module carrotRide.bossHud;

import std;
import raylib;
import carrotRide.boss;
import carrotRide.geometry;
import carrotRide.qte;
import carrotRide.sprite;
import carrotRide.texture;

namespace carrotRide
{
    namespace
    {
        const std::string bannerFile{"ui/banner_boss.png"};
        const std::string unlockedBannerFile{"ui/banner_unlocked.png"};
        const std::string labelFile{"ui/label_rival.png"};
        const std::string healthFile{"ui/boss_health.png"};
        const std::string keysFile{"ui/qte_keys.png"};
        const std::string timerFile{"ui/qte_timer.png"};
        const std::string heartsFile{"ui/qte_hearts.png"};
        constexpr float bannerY{100.0f};
        constexpr float bannerBlink{0.2f};
        constexpr float barRight{632.0f};
        constexpr float barY{26.0f};
        constexpr float barHeight{8.0f};
        constexpr float barBorder{1.0f};
        constexpr float labelGap{6.0f};
        constexpr float labelDrop{2.0f};
        constexpr Point qteSize{.x = 90.0f, .y = 30.0f};
        constexpr float heroineGap{6.0f};
        constexpr Point keySize{.x = 21.0f, .y = 23.0f};
        constexpr float keyStep{23.0f};
        constexpr Box track{.width = 90.0f, .height = 5.0f};
        constexpr Point trackAt{.x = 0.0f, .y = 25.0f};
        constexpr Point fillAt{.x = 1.0f, .y = 26.0f};
        constexpr float fillWidth{88.0f};
        constexpr float fillHeight{3.0f};
        constexpr float fillY{6.0f};
        constexpr float urgentY{11.0f};
        constexpr float urgentShare{0.25f};
        constexpr Point heartSize{.x = 10.0f, .y = 9.0f};
        constexpr Point firstHeart{.x = 8.0f, .y = barY};
        constexpr float heartStep{11.0f};
        constexpr float screenWidth{world::width / Sprite::scale};

        enum class KeyLook
        {
            TO_TYPE,
            ACTIVE,
            DONE,
            WRONG
        };

        void DrawAt(const Texture& texture, const Box& source, const Point at)
        {
            texture.Draw(source, Box{.x = at.x * Sprite::scale, .y = at.y * Sprite::scale,
                                     .width = source.width * Sprite::scale, .height = source.height * Sprite::scale});
        }

        Point Offset(const Point corner, const Point offset)
        {
            return Point{.x = corner.x + offset.x, .y = corner.y + offset.y};
        }

        std::optional<int> ActiveSlot(const Qte& qte)
        {
            const auto slots = std::views::iota(0, Qte::length);
            const auto markedAs = [&qte](const ArrowMark mark)
            {
                return [&qte, mark](const int slot) { return qte.MarkOf(slot) == mark; };
            };
            if (std::ranges::any_of(slots, markedAs(ArrowMark::WRONG)))
            {
                return std::nullopt;
            }
            const auto active = std::ranges::find_if(slots, markedAs(ArrowMark::TO_TYPE));
            return active == slots.end() ? std::nullopt : std::optional{*active};
        }

        KeyLook LookOf(const Qte& qte, const int slot, const std::optional<int> active)
        {
            switch (qte.MarkOf(slot))
            {
            case ArrowMark::DONE:
                return KeyLook::DONE;
            case ArrowMark::WRONG:
                return KeyLook::WRONG;
            case ArrowMark::TO_TYPE:
                return slot == active ? KeyLook::ACTIVE : KeyLook::TO_TYPE;
            }
            std::unreachable();
        }
    }

    Box QteArea(const Box& heroine)
    {
        constexpr auto width = qteSize.x * Sprite::scale;
        constexpr auto height = qteSize.y * Sprite::scale;
        constexpr auto gap = heroineGap * Sprite::scale;
        const auto above = heroine.y - gap - height;
        const auto y = above >= world::wallThickness ? above : heroine.y + heroine.height + gap;
        const auto onCanvas = [](const float pixels) { return std::round(pixels / Sprite::scale) * Sprite::scale; };
        return Box{.x = onCanvas(heroine.x + (heroine.width - width) / 2.0f), .y = onCanvas(y),
                   .width = width, .height = height};
    }

    BossHud::BossHud() : banner{bannerFile}, label{labelFile}, health{healthFile}, keys{keysFile},
                         timer{timerFile}, hearts{heartsFile}, unlockedBanner{unlockedBannerFile}
    {
    }

    void BossHud::Draw(const Boss& boss, const Box& heroine, const bool canUnlock) const
    {
        const auto shown = static_cast<int>(raylib::GetTime() / bannerBlink) % 2 == 0;
        if (canUnlock && boss.IsAnnouncingDefeat() && shown)
        {
            const auto unlockedX = (screenWidth - unlockedBanner.GetWidth()) / 2.0f;
            DrawAt(unlockedBanner, unlockedBanner.GetBounds(), Point{.x = unlockedX, .y = bannerY});
        }
        if (!boss.IsPresent())
        {
            return;
        }
        const auto barX = barRight - health.GetWidth();
        DrawAt(label, label.GetBounds(), Point{.x = barX - labelGap - label.GetWidth(), .y = barY + labelDrop});
        DrawAt(health, Box{.width = health.GetWidth(), .height = barHeight}, Point{.x = barX, .y = barY});
        const auto inner = health.GetWidth() - 2.0f * barBorder;
        const auto drawShare = [&](const float share, const float band)
        {
            const auto width = std::round(inner * share / static_cast<float>(Boss::maxHealth));
            DrawAt(health, Box{.x = barBorder, .y = band * barHeight + barBorder, .width = width,
                               .height = barHeight - 2.0f * barBorder},
                   Point{.x = barX + barBorder, .y = barY + barBorder});
        };
        drawShare(boss.GetTrail(), 2.0f);
        drawShare(static_cast<float>(boss.GetHealth()), 1.0f);
        if (boss.IsFighting())
        {
            const auto area = QteArea(heroine);
            DrawQte(boss.GetQte(), Point{.x = area.x / Sprite::scale, .y = area.y / Sprite::scale});
            DrawHearts(boss.GetHeroineLives());
        }
        if (boss.IsAnnouncing() && shown)
        {
            const auto bannerX = (screenWidth - banner.GetWidth()) / 2.0f;
            DrawAt(banner, banner.GetBounds(), Point{.x = bannerX, .y = bannerY});
        }
    }

    void BossHud::DrawHearts(const int lives) const
    {
        for (const auto heart : std::views::iota(0, Boss::heroineLives))
        {
            const auto cell = Box{.x = heart < lives ? 0.0f : heartSize.x, .width = heartSize.x, .height = heartSize.y};
            DrawAt(hearts, cell, Point{.x = firstHeart.x + heartStep * static_cast<float>(heart), .y = firstHeart.y});
        }
    }

    void BossHud::DrawQte(const Qte& qte, const Point corner) const
    {
        const auto active = ActiveSlot(qte);
        for (const auto slot : std::views::iota(0, Qte::length))
        {
            const auto key = Box{.x = keySize.x * static_cast<float>(std::to_underlying(qte.GetArrows().at(slot))),
                                 .y = keySize.y * static_cast<float>(std::to_underlying(LookOf(qte, slot, active))),
                                 .width = keySize.x, .height = keySize.y};
            DrawAt(keys, key, Offset(corner, Point{.x = keyStep * static_cast<float>(slot)}));
        }
        DrawAt(timer, track, Offset(corner, trackAt));
        const auto share = qte.GetTimeShare();
        const auto fill = Box{.x = 1.0f, .y = share <= urgentShare ? urgentY : fillY,
                              .width = std::round(fillWidth * share), .height = fillHeight};
        DrawAt(timer, fill, Offset(corner, fillAt));
    }
}
