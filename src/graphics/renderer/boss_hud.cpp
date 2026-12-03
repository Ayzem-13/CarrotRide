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
        const std::string arrowsFile{"ui/qte_arrows.png"};
        const std::string timerFile{"ui/qte_timer.png"};
        const std::string heartsFile{"ui/heroine_hearts.png"};
        constexpr float bannerY{100.0f};
        constexpr float bannerBlink{0.2f};
        constexpr float barRight{632.0f};
        constexpr float barY{26.0f};
        constexpr float barHeight{8.0f};
        constexpr float barBorder{1.0f};
        constexpr float labelGap{6.0f};
        constexpr float labelDrop{2.0f};
        constexpr float arrowSize{24.0f};
        constexpr float arrowGap{4.0f};
        constexpr float timerGap{4.0f};
        constexpr float timerHeight{4.0f};
        constexpr float heroineGap{6.0f};
        constexpr float rowWidth{arrowSize * Qte::length + arrowGap * (Qte::length - 1)};
        constexpr float qteHeight{arrowSize + timerGap + timerHeight};
        constexpr float timerBorder{1.0f};
        constexpr float heartSize{16.0f};
        constexpr float heartSpacing{14.0f};
        constexpr float heartsGap{4.0f};
        constexpr float screenWidth{world::width / Sprite::scale};

        void DrawAt(const Texture& texture, const Box& source, const Point at)
        {
            texture.Draw(source, Box{.x = at.x * Sprite::scale, .y = at.y * Sprite::scale,
                                     .width = source.width * Sprite::scale, .height = source.height * Sprite::scale});
        }
    }

    Box QteArea(const Box& heroine)
    {
        constexpr auto width = rowWidth * Sprite::scale;
        constexpr auto height = qteHeight * Sprite::scale;
        constexpr auto gap = heroineGap * Sprite::scale;
        const auto above = heroine.y - gap - height;
        const auto y = above >= world::wallThickness ? above : heroine.y + heroine.height + gap;
        const auto onCanvas = [](const float pixels) { return std::round(pixels / Sprite::scale) * Sprite::scale; };
        return Box{.x = onCanvas(heroine.x + (heroine.width - width) / 2.0f), .y = onCanvas(y),
                   .width = width, .height = height};
    }

    BossHud::BossHud() : banner{bannerFile}, label{labelFile}, health{healthFile}, arrows{arrowsFile},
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
            DrawQte(boss.GetQte(), area);
            DrawHearts(boss.GetHeroineLives(), area);
        }
        if (boss.IsAnnouncing() && shown)
        {
            const auto bannerX = (screenWidth - banner.GetWidth()) / 2.0f;
            DrawAt(banner, banner.GetBounds(), Point{.x = bannerX, .y = bannerY});
        }
    }

    void BossHud::DrawHearts(const int lives, const Box& area) const
    {
        const auto heartsX = (area.x + area.width) / Sprite::scale + heartsGap;
        const auto heartsY = area.y / Sprite::scale + (arrowSize - heartSize) / 2.0f;
        for (const auto heart : std::views::iota(0, Boss::heroineLives))
        {
            const auto cell = Box{.x = heart < lives ? 0.0f : heartSize, .width = heartSize, .height = heartSize};
            DrawAt(hearts, cell, Point{.x = heartsX + heartSpacing * static_cast<float>(heart), .y = heartsY});
        }
    }

    void BossHud::DrawQte(const Qte& qte, const Box& area) const
    {
        const auto arrowsX = area.x / Sprite::scale;
        const auto arrowsY = area.y / Sprite::scale;
        for (const auto slot : std::views::iota(0, Qte::length))
        {
            const auto arrow = Box{.x = arrowSize * static_cast<float>(std::to_underlying(qte.GetArrows().at(slot))),
                                   .y = arrowSize * static_cast<float>(std::to_underlying(qte.MarkOf(slot))),
                                   .width = arrowSize, .height = arrowSize};
            DrawAt(arrows, arrow, Point{.x = arrowsX + (arrowSize + arrowGap) * static_cast<float>(slot), .y = arrowsY});
        }
        const auto timerX = arrowsX + std::round((rowWidth - timer.GetWidth()) / 2.0f);
        const auto timerY = arrowsY + arrowSize + timerGap;
        DrawAt(timer, Box{.width = timer.GetWidth(), .height = timerHeight}, Point{.x = timerX, .y = timerY});
        const auto filled = std::round((timer.GetWidth() - 2.0f * timerBorder) * qte.GetTimeShare());
        DrawAt(timer, Box{.x = timerBorder, .y = timerHeight + timerBorder, .width = filled,
                          .height = timerHeight - 2.0f * timerBorder},
               Point{.x = timerX + timerBorder, .y = timerY + timerBorder});
    }
}
