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
