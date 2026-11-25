#include <catch2/catch_all.hpp>

import carrotRide.config;
import carrotRide.player;

using namespace carrotRide;

TEST_CASE("Sol", "[Player]")
{
    auto player = Player{};
    player.Update(10.0f);
    REQUIRE(player.GetY() == config::player::floorY);
}
