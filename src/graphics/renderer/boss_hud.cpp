module carrotRide.bossHud;

import std;
import raylib;
import carrotRide.boss;
import carrotRide.geometry;
import carrotRide.sprite;
import carrotRide.texture;

namespace carrotRide
{
    namespace
    {
        const std::string bannerFile{"ui/banner_boss.png"};
        constexpr float bannerY{100.0f};
        constexpr float bannerBlink{0.2f};
    }

    BossHud::BossHud() : banner{bannerFile}
    {
    }

    void BossHud::Draw(const Boss& boss) const
    {
        const auto shown = static_cast<int>(raylib::GetTime() / bannerBlink) % 2 == 0;
        if (!boss.IsAnnouncing() || !shown)
        {
            return;
        }
        const auto width = banner.GetWidth() * Sprite::scale;
        banner.Draw(banner.GetBounds(), Box{.x = (world::width - width) / 2.0f, .y = bannerY * Sprite::scale,
                                           .width = width, .height = banner.GetHeight() * Sprite::scale});
    }
}
