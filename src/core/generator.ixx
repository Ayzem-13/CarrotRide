export module carrotRide.generator;

import std;
import carrotRide.config;
import carrotRide.geometry;
import carrotRide.obstacle;

namespace carrotRide
{
    enum class Direction
    {
        HORIZONTAL,
        VERTICAL,
        RISING,
        FALLING,
        ROTATING
    };

    enum class Pause
    {
        SHORT,
        REST,
        CALM
    };

    struct BarPlan
    {
        Direction direction{};
        float longest{};
        float chanceToAim{};
    };
}

export namespace carrotRide
{
    class Generator
    {
    public:
        void FillUntil(float x, std::vector<std::unique_ptr<Obstacle>>& obstacles);

        explicit Generator(unsigned int seed);

    private:
        void AddObstacle(std::vector<std::unique_ptr<Obstacle>>& obstacles);
        void AddFrame(const Box& route, Direction nextDirection, float difficulty,
                      std::vector<std::unique_ptr<Obstacle>>& obstacles);
        std::unique_ptr<Obstacle> MakeBar(Direction direction, float length, Point middle);
        BarPlan PlanBar(Pause pause, float difficulty);
        Direction ChooseDirection(Direction before, Direction after);
        float ChooseTop(float height, float chanceToAim);
        float ChooseLane(float top, float height);
        Pause NextPause(float difficulty);

        std::mt19937 random;
        float laneY{config::player::floorY};
        float endX{config::player::startX};
        Direction lastDirection{Direction::HORIZONTAL};
        int barsLeftInBurst{0};
        int burstsLeftBeforeCalm{0};
    };
}
