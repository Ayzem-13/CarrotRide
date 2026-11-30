export module carrotRide.sprite;

import carrotRide.geometry;

export namespace carrotRide
{
    enum class Sheet
    {
        PLAYER,
        POST,
        BEAM,
        HORSESHOE
    };

    struct Animation
    {
        int row{};
        int firstFrame{};
        int frameCount{};
        float frameTime{};

        Box CellAt(Point cellSize, float time) const;
    };

    struct Sprite
    {
        static constexpr float scale{2.0f};

        Sheet sheet{};
        Box cell{};
        Point center{};
        float rotation{};
    };
}
