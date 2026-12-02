export module carrotRide.glowstick;

import std;
import carrotRide.geometry;
import carrotRide.obstacle;
import carrotRide.sprite;

export namespace carrotRide
{
    struct Throw
    {
        Point from{};
        Point velocity{};
        float gravity{};
    };

    class Glowstick : public Obstacle
    {
    public:
        static constexpr Point size{.x = 8.0f, .y = 24.0f};
        static constexpr int colours{3};
        static constexpr float reach{size.y * Sprite::scale / 2.0f};
        static constexpr float spinSpeed{540.0f};

        void Update(float deltaTime, const Box& player) override;
        bool Touches(const Box& box) const override;
        Box GetBounds() const override;
        std::vector<Sprite> GetSprites(float time) const override;
        Effect GetEffect() const override;

        inline bool IsFlying() const { return flying; }
        inline Point GetPosition() const { return position; }

        Glowstick(float triggerX, const Throw& path, int colour);

    private:
        float triggerX;
        Throw path;
        int colour;
        bool flying{false};
        float flightTime{0.0f};
        Point position;
    };
}
