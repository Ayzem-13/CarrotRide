export module carrotRide.obstacle;

export namespace carrotRide
{
    struct Point
    {
        float x{};
        float y{};

        bool operator==(const Point&) const = default;
    };

    struct Box
    {
        float x{};
        float y{};
        float width{};
        float height{};

        bool operator==(const Box&) const = default;
    };

    class Obstacle
    {
    public:
        virtual bool Touches(const Box& box) const = 0;
        virtual Box GetBounds() const = 0;

        virtual ~Obstacle() = default;
    };

    class Zapper : public Obstacle
    {
    public:
        bool Touches(const Box& box) const override;
        Box GetBounds() const override;

        inline Point GetStart() const { return start; }
        inline Point GetEnd() const { return end; }
        inline float GetThickness() const { return thickness; }

        Zapper(Point start, Point end, float thickness);

    private:
        Point start;
        Point end;
        float thickness;
    };
}
