export module carrotRide.level;

import std;
import carrotRide.generator;
import carrotRide.obstacle;

export namespace carrotRide
{
    class Level
    {
    public:
        void Update(float playerX, float deltaTime);

        inline const std::vector<std::unique_ptr<Obstacle>>& GetObstacles() const { return obstacles; }

        explicit Level(unsigned int seed);

    private:
        void FillUntil(float x);

        Generator generator;
        std::vector<std::unique_ptr<Obstacle>> obstacles{};
    };
}
