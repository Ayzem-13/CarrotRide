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
        IMPACT,
        PLAYER_SPACESUIT,
        RIVAL_SPACESUIT,
        LASER_POST,
        LASER_BEAM,
        METEOR,
        CARGO_CRATES,
        SOLAR_COLLECTOR,
        FUEL_TANK,
        ROBOT_ARM,
        CABLE_LIGHTS
    };

    constexpr std::array allSheets{
        Sheet::PLAYER, Sheet::POST, Sheet::BEAM, Sheet::HORSESHOE, Sheet::HURDLE, Sheet::WATER_JUMP, Sheet::HAY_BALES,
        Sheet::BANNER, Sheet::LANTERNS, Sheet::GOLDEN_CARROT, Sheet::NOTE, Sheet::CAMERA_DRONE, Sheet::LIGHT_RIG,
        Sheet::GLOWSTICK, Sheet::RIVAL, Sheet::CARROT_SHOT, Sheet::IMPACT, Sheet::PLAYER_SPACESUIT,
        Sheet::RIVAL_SPACESUIT, Sheet::LASER_POST, Sheet::LASER_BEAM, Sheet::METEOR, Sheet::CARGO_CRATES,
        Sheet::SOLAR_COLLECTOR, Sheet::FUEL_TANK, Sheet::ROBOT_ARM, Sheet::CABLE_LIGHTS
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

    class Masks
    {
    public:
        const Mask& Of(Sheet sheet) const;

        explicit Masks(std::map<Sheet, Mask> masks);

    private:
        std::map<Sheet, Mask> masks;
    };

    std::optional<Point> FindContact(const Sprite& first, const Mask& firstMask,
                                     const Sprite& second, const Mask& secondMask, Point pixelGrid = {});
}
