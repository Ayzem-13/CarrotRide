#include <catch2/catch_all.hpp>

import carrotRide.config;
import carrotRide.obstacle;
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

TEST_CASE("Acceleration", "[Player]")
{
    auto player = Player{};
    player.Update(10.0f, Jetpack::OFF);
    REQUIRE(player.GetSpeed() > config::player::runSpeed);
}

TEST_CASE("Vitesse max", "[Player]")
{
    auto player = Player{};
    player.Update(1000.0f, Jetpack::OFF);
    REQUIRE(player.GetSpeed() == config::player::maxRunSpeed);
}

TEST_CASE("Course acceleree", "[Player]")
{
    auto player = Player{};
    for (auto step = 0; step < 1000; ++step)
    {
        player.Update(0.01f, Jetpack::OFF);
    }
    REQUIRE(player.GetX() > config::player::startX + 10.0f * config::player::runSpeed);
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
    REQUIRE(player.Touches(Zapper{Point{.x = x + 50.0f, .y = y - 35.0f}, Point{.x = x + 50.0f, .y = y + 65.0f}, 60.0f}));
    REQUIRE_FALSE(player.Touches(Zapper{Point{.x = x + size + 30.0f, .y = y - 35.0f},
                                        Point{.x = x + size + 30.0f, .y = y + 65.0f}, 60.0f}));
    REQUIRE_FALSE(player.Touches(Zapper{Point{.x = x + 50.0f, .y = y + size},
                                        Point{.x = x + 50.0f, .y = y + size + 100.0f}, 60.0f}));
}
