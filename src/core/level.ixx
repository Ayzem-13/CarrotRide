export module carrotRide.level;

import std;
import carrotRide.config;
import carrotRide.obstacle;

namespace carrotRide
{
    enum class Direction
    {
        HORIZONTAL,
        VERTICAL,
        RISING,
        FALLING
    };

    enum class Pause
    {
        SHORT,
        REST,
        CALM
    };
}

export namespace carrotRide
{
    class Level
    {
    public:
        void Update(float playerX);

        inline const std::vector<std::unique_ptr<Obstacle>>& GetObstacles() const { return obstacles; }

        explicit Level(unsigned int seed);

    private:
        void AddObstacle();
        void AddFrame(const Box& route, Direction nextDirection, float difficulty);
        Direction ChooseDirection(Direction before, Direction after);
        float ChooseTop(float height, float chanceToAim);
        float ChooseLane(float top, float height);
        Pause NextPause(float difficulty);

        std::mt19937 random;
        std::vector<std::unique_ptr<Obstacle>> obstacles{};
        float laneY{config::player::floorY};
        float endX;
        Direction lastDirection{Direction::HORIZONTAL};
        int barsLeftInBurst{0};
        int burstsLeftBeforeCalm{0};
    };
}
