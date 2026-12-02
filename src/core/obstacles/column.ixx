export module carrotRide.column;

import std;
import carrotRide.geometry;
import carrotRide.obstacle;
import carrotRide.sprite;

export namespace carrotRide
{
    struct ColumnKind
    {
        Sheet sheet{};
        float width{};
        float topEnd{};
        float middle{};
        float bottomEnd{};
        Animation animation{};

        constexpr float ShortestLength() const { return (topEnd + bottomEnd) * Sprite::scale; }
    };

    class Column : public Obstacle
    {
    public:
        static constexpr ColumnKind lightRig{
            .sheet = Sheet::LIGHT_RIG, .width = 24.0f, .topEnd = 8.0f, .middle = 16.0f, .bottomEnd = 22.0f,
            .animation = {.frameCount = 2, .frameTime = 0.25f}
        };

        void Update(float deltaTime, const Box& player) override;
        bool Touches(const Box& box) const override;
        Box GetBounds() const override;
        std::vector<Sprite> GetSprites(float time) const override;
        Effect GetEffect() const override;

        Column(const ColumnKind& kind, float centerX, float maxLength);

    private:
        ColumnKind kind;
        int middles;
        Box bounds;
    };
}
