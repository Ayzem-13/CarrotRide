export module carrotRide.level;

import std;
import carrotRide.config;

export namespace carrotRide
{
    struct Obstacle
    {
        float x{};
        float y{};
        float width{};
        float height{};

        bool operator==(const Obstacle&) const = default;
    };

    class Level
    {
    public:
        void Update(float playerX);

        inline const std::vector<Obstacle>& GetObstacles() const { return obstacles; }

        explicit Level(unsigned int seed);

    private:
        void AddObstacle();

        std::mt19937 random;
        std::vector<Obstacle> obstacles{};
        float nextX{config::level::firstObstacleX};
    };
}
