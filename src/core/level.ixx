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
        float ChooseTop(float height, float difficulty);
        float ChooseLane(float top, float height);
        float NextPause(float difficulty);

        std::mt19937 random;
        std::vector<std::unique_ptr<Obstacle>> obstacles{};
        float laneY{config::player::floorY};
        float endX;
        Direction lastDirection{Direction::HORIZONTAL};
        int barsLeftInBurst{0};
    };
}
