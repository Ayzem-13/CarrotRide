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
        virtual void Update(float deltaTime) = 0;
        virtual bool Touches(const Box& box) const = 0;
        virtual Box GetBounds() const = 0;

        virtual ~Obstacle() = default;
    };

    class Zapper : public Obstacle
    {
    public:
        void Update(float deltaTime) override;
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
        void Update(float deltaTime) override;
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
