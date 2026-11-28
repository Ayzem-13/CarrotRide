export module carrotRide.geometry;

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

        bool operator==(const Box&) const = default;
    };
}
