export module carrotRide.config;

import std;

export namespace carrotRide::config
{
    namespace window
    {
        inline constexpr int width{1280};
        inline constexpr int height{720};
        inline constexpr int targetFps{60};
        inline const std::string title{"CarrotRide"};
    }

    namespace game
    {
        inline constexpr std::chrono::milliseconds timeStep{5};
    }

    namespace player
    {
        inline constexpr float size{50.0f};
        inline constexpr float startX{200.0f};
        inline constexpr float ceilingY{0.0f};
        inline constexpr float floorY{static_cast<float>(window::height) - size};
        inline constexpr float startY{floorY / 2.0f};
        inline constexpr float gravity{1800.0f};
        inline constexpr float jetpackThrust{3600.0f};
    }
}
