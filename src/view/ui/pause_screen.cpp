module carrotRide.pauseScreen;

import std;
import carrotRide.geometry;
import carrotRide.sprite;
import carrotRide.texture;

namespace carrotRide
{
    namespace
    {
        const std::string titleFile{"ui/title_pause.png"};
        const std::string hintFile{"ui/pause_hint.png"};
        constexpr float titleY{140.0f};
        constexpr float hintY{184.0f};

        void DrawCentered(const Texture& texture, const float y)
        {
            const auto width = texture.GetWidth() * Sprite::scale;
            texture.Draw(texture.GetBounds(), Box{.x = (world::width - width) / 2.0f, .y = y * Sprite::scale,
                                                  .width = width, .height = texture.GetHeight() * Sprite::scale});
        }
    }

    PauseScreen::PauseScreen() : title{titleFile}, hint{hintFile}
    {
    }

    void PauseScreen::Draw() const
    {
        DrawCentered(title, titleY);
        DrawCentered(hint, hintY);
    }
}
