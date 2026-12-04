module carrotRide.missileEffects;

import std;
import raylib;
import carrotRide.geometry;
import carrotRide.missile;
import carrotRide.sprite;
import carrotRide.texture;

namespace carrotRide
{
    namespace
    {
        const std::string speedLinesFile{"sprites/common/speed_lines.png"};
        constexpr Point warningCell{.x = 26.0f, .y = 26.0f};
        constexpr Animation blinking{.frameCount = 2, .frameTime = 0.15f};
        constexpr Animation locked{.frameCount = 1, .frameTime = 1.0f};
    }

    MissileEffects::MissileEffects(const std::string& warningFile) : warning{warningFile}, speedLines{speedLinesFile}
    {
    }

    void MissileEffects::Draw(const Missile& missile) const
    {
        const auto time = static_cast<float>(raylib::GetTime());
        const auto position = missile.GetPosition();
        switch (missile.GetState())
        {
        case MissileState::WAITING:
            break;
        case MissileState::WARNING:
            warning.DrawCentered(blinking.CellAt(warningCell, time), position);
            break;
        case MissileState::LOCKED:
            warning.DrawCentered(locked.CellAt(warningCell, time), position);
            break;
        case MissileState::FLYING:
            {
                const auto width = speedLines.GetWidth() * Sprite::scale;
                const auto height = speedLines.GetHeight() * Sprite::scale;
                speedLines.Draw(speedLines.GetBounds(),
                                Box{
                                    .x = position.x, .y = position.y - height / 2.0f, .width = width, .height = height
                                });
                break;
            }
        }
    }
}
