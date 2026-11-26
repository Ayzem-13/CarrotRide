#include <catch2/catch_all.hpp>

import carrotRide.config;
import carrotRide.level;

using namespace carrotRide;

TEST_CASE("Obstacles", "[Level]")
{
    for (const auto& obstacle : level::obstacles)
    {
        REQUIRE(obstacle.y >= config::player::ceilingY);
        REQUIRE(obstacle.y + obstacle.height <= config::player::floorY + config::player::size);
        REQUIRE(obstacle.x > config::player::startX + config::player::size);
    }
}
