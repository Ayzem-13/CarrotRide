export module carrotRide.prop;

import std;
import carrotRide.geometry;
import carrotRide.obstacle;
import carrotRide.sprite;

export namespace carrotRide
{
    enum class Anchor
    {
        TRACK,
        CEILING
    };

    struct PropKind
    {
        Sheet sheet{};
        Point size{};
        Anchor anchor{};
    };

    class Prop : public Obstacle
    {
    public:
        static constexpr std::array kinds{
            PropKind{.sheet = Sheet::HURDLE, .size = {.x = 76.0f, .y = 51.0f}, .anchor = Anchor::TRACK},
            PropKind{.sheet = Sheet::WATER_JUMP, .size = {.x = 96.0f, .y = 22.0f}, .anchor = Anchor::TRACK},
            PropKind{.sheet = Sheet::HAY_BALES, .size = {.x = 56.0f, .y = 40.0f}, .anchor = Anchor::TRACK},
            PropKind{.sheet = Sheet::BANNER, .size = {.x = 64.0f, .y = 60.0f}, .anchor = Anchor::CEILING},
            PropKind{.sheet = Sheet::LANTERNS, .size = {.x = 90.0f, .y = 44.0f}, .anchor = Anchor::CEILING}
        };

        void Update(float deltaTime, const Box& player) override;
        bool Touches(const Box& box) const override;
        Box GetBounds() const override;
        std::vector<Sprite> GetSprites(float time) const override;

        Prop(const PropKind& kind, float left);

    private:
        PropKind kind;
        Box bounds;
    };
}
