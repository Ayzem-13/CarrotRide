module carrotRide.controlsScreen;

import std;
import carrotRide.geometry;
import carrotRide.sprite;
import carrotRide.texture;

namespace carrotRide
{
    namespace
    {
        const std::string titleFile{"ui/title_controls.png"};
        const std::string boardFile{"ui/controls_board.png"};
        const std::string hintFile{"ui/controls_hint.png"};
        constexpr Point titleAt{.x = 240.0f, .y = 51.0f};
        constexpr Point boardAt{.x = 100.0f, .y = 90.0f};
        constexpr Point hintAt{.x = 287.0f, .y = 284.0f};

        void DrawAt(const Texture& texture, const Point at)
        {
            texture.Draw(texture.GetBounds(), Box{.x = at.x * Sprite::scale, .y = at.y * Sprite::scale,
                                                  .width = texture.GetWidth() * Sprite::scale,
                                                  .height = texture.GetHeight() * Sprite::scale});
        }
    }

    ControlsScreen::ControlsScreen() : title{titleFile}, board{boardFile}, hint{hintFile}
    {
    }

    void ControlsScreen::Draw() const
    {
        DrawAt(title, titleAt);
        DrawAt(board, boardAt);
        DrawAt(hint, hintAt);
    }
}
