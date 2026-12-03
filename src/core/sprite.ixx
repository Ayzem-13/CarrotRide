export module carrotRide.sprite;

import std;
import carrotRide.geometry;

export namespace carrotRide
{
    enum class Sheet
    {
        PLAYER,
        POST,
        BEAM,
        HORSESHOE,
        HURDLE,
        WATER_JUMP,
        HAY_BALES,
        BANNER,
        LANTERNS,
        GOLDEN_CARROT,
        NOTE,
        CAMERA_DRONE,
        LIGHT_RIG,
        GLOWSTICK,
        RIVAL,
        CARROT_SHOT,
        IMPACT
    };

    struct Animation
    {
        int row{};
        int firstFrame{};
        int frameCount{};
        float frameTime{};
        bool loops{true};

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

    class Mask
    {
    public:
        bool IsSolid(int x, int y) const;

        inline int GetWidth() const { return width; }
        inline int GetHeight() const { return height; }

        Mask(int width, int height, std::vector<std::uint8_t> alpha);

    private:
        int width;
        int height;
        std::vector<std::uint8_t> alpha;
    };

    struct Masks
    {
        Mask player;
        Mask post;
        Mask beam;
        Mask horseshoe;
        Mask hurdle;
        Mask waterJump;
        Mask hayBales;
        Mask banner;
        Mask lanterns;
        Mask goldenCarrot;
        Mask note;
        Mask cameraDrone;
        Mask lightRig;
        Mask glowstick;
        Mask rival;
        Mask carrotShot;
        Mask impact;

        const Mask& Of(Sheet sheet) const;
    };

    std::optional<Point> FindContact(const Sprite& first, const Mask& firstMask,
                                     const Sprite& second, const Mask& secondMask, Point pixelGrid = {});
}
