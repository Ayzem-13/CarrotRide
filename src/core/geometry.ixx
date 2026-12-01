export module carrotRide.geometry;

import std;

export namespace carrotRide
{
    struct Point
    {
        float x{};
        float y{};

        bool operator==(const Point&) const = default;
    };

    struct Box
    {
        float x{};
        float y{};
        float width{};
        float height{};

        bool Overlaps(const Box& other) const
        {
            return x < other.x + other.width && other.x < x + width
                   && y < other.y + other.height && other.y < y + height;
        }

        bool operator==(const Box&) const = default;
    };

    struct Ramp
    {
        float easy{};
        float hard{};

        float At(const float difficulty) const
        {
            return std::lerp(easy, hard, difficulty);
        }
    };

    namespace world
    {
        constexpr float width{1280.0f};
        constexpr float height{720.0f};
        constexpr float wallThickness{40.0f};
        constexpr float pixelsPerMeter{50.0f};

        constexpr float MetresToPixels(const float metres)
        {
            return metres * pixelsPerMeter;
        }
    }
}
