export module carrotRide.obstacle;

import std;
import carrotRide.geometry;
import carrotRide.sprite;

export namespace carrotRide
{
    class Obstacle
    {
    public:
        virtual void Update(float deltaTime, const Box& player) = 0;
        virtual bool Touches(const Box& box) const = 0;
        virtual Box GetBounds() const = 0;
        virtual std::vector<Sprite> GetSprites(float time) const = 0;

        virtual ~Obstacle() = default;
    };
}
