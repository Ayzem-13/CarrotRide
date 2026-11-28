module carrotRide.level;

import std;
import carrotRide.config;
import carrotRide.generator;
import carrotRide.obstacle;

namespace carrotRide
{
    namespace
    {
        constexpr float lookAhead{2560.0f};
    }

    void Level::Update(const float playerX, const float deltaTime)
    {
        generator.FillUntil(playerX + lookAhead, obstacles);
        for (const auto& obstacle : obstacles)
        {
            obstacle->Update(deltaTime);
        }
        std::erase_if(obstacles, [&](const auto& obstacle)
        {
            const auto bounds = obstacle->GetBounds();
            return bounds.x + bounds.width < playerX - config::player::startX;
        });
    }

    Level::Level(const unsigned int seed) : generator{seed}
    {
        generator.FillUntil(config::player::startX + lookAhead, obstacles);
    }
}
