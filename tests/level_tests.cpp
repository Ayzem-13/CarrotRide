#include <catch2/catch_all.hpp>

import carrotRide.config;
import carrotRide.level;

using namespace carrotRide;

TEST_CASE("Obstacles", "[Level]")
{
    for (const auto& obstacle : level::obstacles)
    {
        REQUIRE(obstacle.y >= 0.0f);
        REQUIRE(obstacle.y + obstacle.height <= config::world::height);
        REQUIRE(obstacle.x > config::player::startX + config::player::size);
    }
}
