export module carrotRide.level;

import std;

export namespace carrotRide
{
    struct Obstacle
    {
        float x{};
        float y{};
        float width{};
        float height{};
    };

    namespace level
    {
        inline constexpr std::array obstacles{
            Obstacle{.x = 700.0f, .y = 470.0f, .width = 60.0f, .height = 250.0f},
            Obstacle{.x = 1100.0f, .y = 0.0f, .width = 60.0f, .height = 280.0f},
            Obstacle{.x = 1600.0f, .y = 250.0f, .width = 60.0f, .height = 220.0f},
            Obstacle{.x = 2100.0f, .y = 420.0f, .width = 60.0f, .height = 300.0f},
            Obstacle{.x = 2600.0f, .y = 0.0f, .width = 60.0f, .height = 400.0f},
            Obstacle{.x = 3100.0f, .y = 320.0f, .width = 60.0f, .height = 400.0f},
            Obstacle{.x = 3600.0f, .y = 0.0f, .width = 60.0f, .height = 240.0f},
            Obstacle{.x = 3600.0f, .y = 480.0f, .width = 60.0f, .height = 240.0f},
            Obstacle{.x = 4200.0f, .y = 200.0f, .width = 60.0f, .height = 300.0f},
            Obstacle{.x = 4800.0f, .y = 0.0f, .width = 60.0f, .height = 350.0f}
        };
    }
}
