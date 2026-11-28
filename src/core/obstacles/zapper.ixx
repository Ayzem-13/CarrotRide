export module carrotRide.zapper;

import carrotRide.geometry;
import carrotRide.obstacle;

export namespace carrotRide
{
    class Zapper : public Obstacle
    {
    public:
        void Update(float deltaTime, const Box& player) override;
        bool Touches(const Box& box) const override;
        Box GetBounds() const override;

        inline Point GetStart() const { return start; }
        inline Point GetEnd() const { return end; }
        inline float GetThickness() const { return thickness; }

        Zapper(Point start, Point end, float thickness);

    protected:
        Point start;
        Point end;
        float thickness;
    };

    class RotatingZapper : public Zapper
    {
    public:
        void Update(float deltaTime, const Box& player) override;
        Box GetBounds() const override;

        inline Point GetCenter() const { return center; }

        RotatingZapper(Point start, Point end, float thickness, float angularSpeed);

    private:
        Point center;
        float halfLength;
        float angle;
        float angularSpeed;
    };
}
