module carrotRide.level;

import std;
import carrotRide.config;
import carrotRide.generator;
import carrotRide.geometry;
import carrotRide.obstacle;

namespace carrotRide
{
    void Level::Update(const float deltaTime, const Box& player)
    {
        FillUntil(player.x + config::world::lookAhead);
        for (const auto& obstacle : obstacles)
        {
            obstacle->Update(deltaTime, player);
        }
        std::erase_if(obstacles, [&](const auto& obstacle)
        {
            const auto bounds = obstacle->GetBounds();
            return bounds.x + bounds.width < player.x - config::player::startX;
        });
    }

    Level::Level(const unsigned int seed) : generator{seed}
    {
        FillUntil(config::player::startX + config::world::lookAhead);
    }

    void Level::FillUntil(const float x)
    {
        while (generator.GetEndX() < x)
        {
            std::ranges::move(generator.Next(), std::back_inserter(obstacles));
        }
    }
}
