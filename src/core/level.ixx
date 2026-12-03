export module carrotRide.level;

import std;
import carrotRide.generator;
import carrotRide.geometry;
import carrotRide.obstacle;

export namespace carrotRide
{
    class Level
    {
    public:
        void Update(float deltaTime, const Box& player);
        void Remove(const Obstacle& obstacle);
        void StartLive(float playerX);
        void EndLive(float playerX);
        void StopAt(float x);
        bool IsCleared(float playerX) const;
        void Restart(float playerX);

        inline const std::vector<std::unique_ptr<Obstacle>>& GetObstacles() const { return obstacles; }

        explicit Level(unsigned int seed);

    private:
        void FillUntil(float x);
        void ClearAhead(float playerX);

        Generator generator;
        std::vector<std::unique_ptr<Obstacle>> obstacles{};
        std::optional<float> stopX{};
    };
}
