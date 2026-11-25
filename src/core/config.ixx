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

    namespace player
    {
        inline constexpr int size{50};
        inline constexpr int startX{200};
        inline constexpr int startY{(window::height - size) / 2};
    }
}
