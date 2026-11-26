#include <catch2/catch_all.hpp>

import carrotRide.config;
import carrotRide.level;
import carrotRide.player;

using namespace carrotRide;

TEST_CASE("Depart au sol", "[Player]")
{
    REQUIRE(Player{}.GetY() == config::player::floorY);
}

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
    REQUIRE(player.GetY() < config::player::floorY);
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
    const auto x = player.GetX();
    const auto y = player.GetY();
    const auto size = config::player::size;
    REQUIRE(player.Touches(Obstacle{.x = x + 20.0f, .y = y - 35.0f, .width = 60.0f, .height = 100.0f}));
    REQUIRE_FALSE(player.Touches(Obstacle{.x = x + size, .y = y - 35.0f, .width = 60.0f, .height = 100.0f}));
    REQUIRE_FALSE(player.Touches(Obstacle{.x = x + 20.0f, .y = y + size, .width = 60.0f, .height = 100.0f}));
}
