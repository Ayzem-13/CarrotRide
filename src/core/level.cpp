module carrotRide.level;

import std;
import carrotRide.generator;
import carrotRide.geometry;
import carrotRide.obstacle;
import carrotRide.player;

namespace carrotRide
{
    namespace
    {
        constexpr float lookAhead{2560.0f};
    }

    void Level::Update(const float deltaTime, const Box& player)
    {
        FillUntil(player.x + lookAhead);
        for (const auto& obstacle : obstacles)
        {
            obstacle->Update(deltaTime, player);
        }
        std::erase_if(obstacles, [&](const auto& obstacle)
        {
            const auto bounds = obstacle->GetBounds();
            return bounds.x + bounds.width < player.x - Player::startX;
        });
    }

    Level::Level(const unsigned int seed) : generator{seed}
    {
        FillUntil(Player::startX + lookAhead);
    }

    void Level::FillUntil(const float x)
    {
        while (generator.GetEndX() < x)
        {
            std::ranges::move(generator.Next(), std::back_inserter(obstacles));
        }
    }
}
