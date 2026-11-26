#include <catch2/catch_all.hpp>

import carrotRide.config;
import carrotRide.level;
import carrotRide.player;

using namespace carrotRide;

TEST_CASE("Course", "[Player]")
{
    auto player = Player{};
    player.Update(2.0f, Jetpack::OFF);
    REQUIRE(player.GetX() == config::player::startX + 2.0f * config::player::runSpeed);
}

TEST_CASE("Sol", "[Player]")
{
    auto player = Player{};
    player.Update(10.0f, Jetpack::OFF);
    REQUIRE(player.GetY() == config::player::floorY);
}

TEST_CASE("Jetpack", "[Player]")
{
    auto player = Player{};
    player.Update(0.1f, Jetpack::ON);
    REQUIRE(player.GetY() < config::player::startY);
}

TEST_CASE("Plafond", "[Player]")
{
    auto player = Player{};
    player.Update(10.0f, Jetpack::ON);
    REQUIRE(player.GetY() == config::player::ceilingY);
}

TEST_CASE("Chute apres le plafond", "[Player]")
{
    auto player = Player{};
    player.Update(10.0f, Jetpack::ON);
    player.Update(0.1f, Jetpack::OFF);
    REQUIRE(player.GetY() > config::player::ceilingY);
}

TEST_CASE("Contact", "[Player]")
{
    const auto player = Player{};
    REQUIRE(player.Touches(Obstacle{.x = 220.0f, .y = 300.0f, .width = 60.0f, .height = 100.0f}));
    REQUIRE_FALSE(player.Touches(Obstacle{.x = 250.0f, .y = 300.0f, .width = 60.0f, .height = 100.0f}));
    REQUIRE_FALSE(player.Touches(Obstacle{.x = 220.0f, .y = 385.0f, .width = 60.0f, .height = 100.0f}));
}
