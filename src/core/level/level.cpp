module carrotRide.level;

import std;
import carrotRide.course;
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

    void Level::Remove(const Obstacle& obstacle)
    {
        std::erase_if(obstacles, [&](const auto& kept)
        {
            return kept.get() == &obstacle;
        });
    }

    void Level::StartLive(const float playerX)
    {
        ClearAhead(playerX);
        generator.StartLive(playerX);
        std::ranges::move(generator.Next(), std::back_inserter(obstacles));
        FillUntil(playerX + lookAhead);
    }

    void Level::EndLive(const float playerX)
    {
        ClearAhead(playerX);
        generator.Resume(playerX);
        FillUntil(playerX + lookAhead);
    }

    void Level::StopAt(const float x)
    {
        stopX = x;
    }

    bool Level::IsCleared(const float playerX) const
    {
        return stopX && generator.GetEndX() >= *stopX && playerX >= generator.GetEndX();
    }

    void Level::Restart(const float playerX)
    {
        stopX.reset();
        generator.Resume(playerX);
        FillUntil(playerX + lookAhead);
    }

    Level::Level(const unsigned int seed, const Course course) : generator{seed, course}
    {
        FillUntil(Player::startX + lookAhead);
    }

    void Level::FillUntil(const float x)
    {
        const auto until = stopX ? std::min(x, *stopX) : x;
        while (generator.GetEndX() < until)
        {
            std::ranges::move(generator.Next(), std::back_inserter(obstacles));
        }
    }

    void Level::ClearAhead(const float playerX)
    {
        std::erase_if(obstacles, [&](const auto& obstacle)
        {
            const auto bounds = obstacle->GetBounds();
            return bounds.x + bounds.width > playerX;
        });
    }
}
