#include <catch2/catch_all.hpp>

import std;
import carrotRide.config;
import carrotRide.level;
import carrotRide.obstacle;

using namespace carrotRide;

namespace
{
    std::vector<Box> GetBoxes(const Level& level)
    {
        auto boxes = std::vector<Box>{};
        for (const auto& obstacle : level.GetObstacles())
        {
            boxes.push_back(obstacle->GetBounds());
        }
        return boxes;
    }

    bool HasPassage(const std::vector<Box>& boxes, const float x)
    {
        auto blocked = std::vector<std::pair<float, float>>{};
        for (const auto& box : boxes)
        {
            if (box.x < x + config::player::size && x < box.x + box.width)
            {
                blocked.emplace_back(box.y, box.y + box.height);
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
        for (const auto& box : GetBoxes(level))
        {
            REQUIRE(box.y > config::world::wallThickness);
            REQUIRE(box.y + box.height < config::world::height - config::world::wallThickness);
            REQUIRE(box.x > config::player::startX + config::player::size);
        }
    }
}

TEST_CASE("Franchissable", "[Level]")
{
    auto level = Level{42};
    for (auto playerX = config::player::startX; playerX < 50000.0f; playerX += 1000.0f)
    {
        level.Update(playerX);
        const auto boxes = GetBoxes(level);
        auto edges = std::vector<float>{};
        for (const auto& box : boxes)
        {
            edges.push_back(box.x - config::player::size);
            edges.push_back(box.x + box.width);
        }
        std::ranges::sort(edges);
        for (auto index = std::size_t{1}; index < edges.size(); ++index)
        {
            REQUIRE(HasPassage(boxes, (edges[index - 1] + edges[index]) / 2.0f));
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
            const auto boxes = GetBoxes(level);
            for (auto index = std::size_t{1}; index < boxes.size(); ++index)
            {
                result.push_back(boxes[index].x - (boxes[index - 1].x + boxes[index - 1].width));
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
    REQUIRE(std::ranges::any_of(GetBoxes(level), [](const Box& box)
    {
        return box.x > 1000000.0f;
    }));
}

TEST_CASE("Obstacles depasses supprimes", "[Level]")
{
    auto level = Level{42};
    level.Update(10000.0f);
    REQUIRE(std::ranges::all_of(GetBoxes(level), [](const Box& box)
    {
        return box.x + box.width >= 10000.0f - config::player::startX;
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
    REQUIRE(GetBoxes(first) == GetBoxes(second));
    REQUIRE(GetBoxes(first) != GetBoxes(other));
}
