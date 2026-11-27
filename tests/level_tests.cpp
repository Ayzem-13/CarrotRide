#include <catch2/catch_all.hpp>

import std;
import carrotRide.config;
import carrotRide.level;

using namespace carrotRide;

namespace
{
    bool HasPassage(const std::vector<Obstacle>& obstacles, const float x)
    {
        auto blocked = std::vector<std::pair<float, float>>{};
        for (const auto& obstacle : obstacles)
        {
            if (obstacle.x < x + config::player::size && x < obstacle.x + obstacle.width)
            {
                blocked.emplace_back(obstacle.y, obstacle.y + obstacle.height);
            }
        }
        std::ranges::sort(blocked);

        auto freeFrom = config::player::ceilingY;
        for (const auto& [top, bottom] : blocked)
        {
            if (top - freeFrom >= config::player::size)
            {
                return true;
            }
            freeFrom = std::max(freeFrom, bottom);
        }
        return config::player::floorY >= freeFrom;
    }
}

TEST_CASE("Obstacles", "[Level]")
{
    auto level = Level{42};
    for (auto playerX = config::player::startX; playerX < 50000.0f; playerX += 500.0f)
    {
        level.Update(playerX);
        for (const auto& obstacle : level.GetObstacles())
        {
            REQUIRE(obstacle.y > config::world::wallThickness);
            REQUIRE(obstacle.y + obstacle.height < config::world::height - config::world::wallThickness);
            REQUIRE(obstacle.x > config::player::startX + config::player::size);
        }
    }
}

TEST_CASE("Franchissable", "[Level]")
{
    auto level = Level{42};
    for (auto playerX = config::player::startX; playerX < 50000.0f; playerX += 1000.0f)
    {
        level.Update(playerX);
        const auto& obstacles = level.GetObstacles();
        auto edges = std::vector<float>{};
        for (const auto& obstacle : obstacles)
        {
            edges.push_back(obstacle.x - config::player::size);
            edges.push_back(obstacle.x + obstacle.width);
        }
        std::ranges::sort(edges);
        for (auto index = std::size_t{1}; index < edges.size(); ++index)
        {
            REQUIRE(HasPassage(obstacles, (edges[index - 1] + edges[index]) / 2.0f));
        }
    }
}

TEST_CASE("Difficulte", "[Level]")
{
    const auto gaps = [](const float fromX, const float toX)
    {
        auto level = Level{42};
        auto result = std::vector<float>{};
        for (auto playerX = fromX; playerX <= toX; playerX += 1000.0f)
        {
            level.Update(playerX);
            const auto& obstacles = level.GetObstacles();
            for (auto index = std::size_t{1}; index < obstacles.size(); ++index)
            {
                result.push_back(obstacles[index].x - (obstacles[index - 1].x + obstacles[index - 1].width));
            }
        }
        return result;
    };
    REQUIRE(std::ranges::min(gaps(config::player::startX, config::player::startX)) > config::level::endMaxGap);
    REQUIRE(std::ranges::max(gaps(1000000.0f, 1050000.0f)) <= config::level::endMaxGap);
}

TEST_CASE("Sans fin", "[Level]")
{
    auto level = Level{42};
    level.Update(1000000.0f);
    REQUIRE(std::ranges::any_of(level.GetObstacles(), [](const Obstacle& obstacle)
    {
        return obstacle.x > 1000000.0f;
    }));
}

TEST_CASE("Obstacles depasses supprimes", "[Level]")
{
    auto level = Level{42};
    level.Update(10000.0f);
    REQUIRE(std::ranges::all_of(level.GetObstacles(), [](const Obstacle& obstacle)
    {
        return obstacle.x + obstacle.width >= 10000.0f - config::player::startX;
    }));
}

TEST_CASE("Graine", "[Level]")
{
    auto first = Level{7};
    auto second = Level{7};
    auto other = Level{8};
    first.Update(20000.0f);
    second.Update(20000.0f);
    other.Update(20000.0f);
    REQUIRE(first.GetObstacles() == second.GetObstacles());
    REQUIRE(first.GetObstacles() != other.GetObstacles());
}
