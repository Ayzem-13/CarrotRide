export module carrotRide.item;

import std;
import carrotRide.geometry;
import carrotRide.obstacle;
import carrotRide.sprite;

export namespace carrotRide
{
    struct ItemKind
    {
        Sheet sheet{};
        Point size{};
        Animation animation{};
        Effect effect{};
    };

    class Item : public Obstacle
    {
    public:
        static constexpr ItemKind goldenCarrot{
            .sheet = Sheet::GOLDEN_CARROT, .size = {.x = 24.0f, .y = 24.0f},
            .animation = {.frameCount = 4, .frameTime = 0.12f}, .effect = Effect::START_LIVE
        };
        static constexpr ItemKind note{
            .sheet = Sheet::NOTE, .size = {.x = 20.0f, .y = 24.0f},
            .animation = {.frameCount = 1, .frameTime = 1.0f}, .effect = Effect::COLLECT
        };
        static constexpr ItemKind crowdSurfer{
            .sheet = Sheet::CROWD_SURFER, .size = {.x = 40.0f, .y = 24.0f},
            .animation = {.frameCount = 2, .frameTime = 0.22f}, .effect = Effect::END_LIVE
        };
        static constexpr ItemKind cameraDrone{
            .sheet = Sheet::CAMERA_DRONE, .size = {.x = 36.0f, .y = 27.0f},
            .animation = {.frameCount = 2, .frameTime = 0.1f}, .effect = Effect::END_LIVE
        };

        void Update(float deltaTime, const Box& player) override;
        bool Touches(const Box& box) const override;
        Box GetBounds() const override;
        std::vector<Sprite> GetSprites(float time) const override;
        Effect GetEffect() const override;

        Item(const ItemKind& kind, Point center);

    private:
        ItemKind kind;
        Point center;
    };
}
