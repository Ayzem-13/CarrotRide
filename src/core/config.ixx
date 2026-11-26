export module carrotRide.config;

import std;

export namespace carrotRide::config
{
    namespace window
    {
        constexpr int width{1280};
        constexpr int height{720};
        constexpr int targetFps{60};
        const std::string title{"CarrotRide"};
    }

    namespace game
    {
        constexpr std::chrono::milliseconds timeStep{5};
    }

    namespace player
    {
        constexpr float size{50.0f};
        constexpr float startX{200.0f};
        constexpr float ceilingY{0.0f};
        constexpr float floorY{static_cast<float>(window::height) - size};
        constexpr float startY{floorY / 2.0f};
        constexpr float gravity{1800.0f};
        constexpr float jetpackThrust{3600.0f};
    }
}
