#include <catch2/catch_all.hpp>

import std;
import carrotRide.config;
import carrotRide.geometry;
import carrotRide.zapper;
import carrotRide.player;

using namespace carrotRide;

namespace
{
    constexpr auto timeStep = std::chrono::duration<float>{config::game::timeStep}.count();

    int StepsToShift(const Player& start, const Jetpack first, const float height)
    {
        const auto second = first == Jetpack::ON ? Jetpack::OFF : Jetpack::ON;
        for (auto half = 1; half < 1000; ++half)
        {
            auto player = start;
            for (auto step = 0; step < 2 * half; ++step)
            {
                player.Update(timeStep, step < half ? first : second);
            }
            if (std::abs(player.GetY() - start.GetY()) >= height)
            {
                REQUIRE(player.GetVelocityY() == Catch::Approx(0.0f).margin(0.1f));
                return 2 * half;
            }
        }
        return 2000;
    }
}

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

TEST_CASE("Jetpack allume puis eteint", "[Player]")
{
    auto player = Player{};
    REQUIRE(player.GetJetpack() == Jetpack::OFF);
    player.Update(timeStep, Jetpack::ON);
    REQUIRE(player.GetJetpack() == Jetpack::ON);
    player.Update(timeStep, Jetpack::OFF);
    REQUIRE(player.GetJetpack() == Jetpack::OFF);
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

TEST_CASE("Rebonds puis glissade apres un choc", "[Player]")
{
    auto atCeiling = Player{};
    atCeiling.Update(10.0f, Jetpack::ON);
    for (auto player : {Player{}, atCeiling})
    {
        const auto crashX = player.GetX();
        player.Crash();
        auto bounces = 0;
        for (auto step = 0; step < 2000 && !player.IsStopped(); ++step)
        {
            const auto wasFalling = player.GetVelocityY() > 0.0f;
            player.Tumble(timeStep);
            if (wasFalling && player.GetVelocityY() < 0.0f)
            {
                ++bounces;
            }
        }
        REQUIRE(player.IsStopped());
        REQUIRE(bounces >= 2);
        REQUIRE(player.GetY() == config::player::floorY);
        REQUIRE(player.GetSpeed() == 0.0f);
        REQUIRE(player.GetX() > crashX);
    }
}

TEST_CASE("Temps pour changer de hauteur", "[Player]")
{
    auto atCeiling = Player{};
    atCeiling.Update(10.0f, Jetpack::ON);
    constexpr auto corridor = config::player::floorY - config::player::ceilingY;
    for (const auto height : {10.0f, 100.0f, 200.0f, 300.0f, 450.0f, corridor - 10.0f})
    {
        const auto risingTime = static_cast<float>(StepsToShift(Player{}, Jetpack::ON, height)) * timeStep;
        const auto fallingTime = static_cast<float>(StepsToShift(atCeiling, Jetpack::OFF, height)) * timeStep;
        REQUIRE(risingTime == Catch::Approx(TimeToShift(height)).margin(2.0f * timeStep));
        REQUIRE(fallingTime == Catch::Approx(TimeToShift(height)).margin(2.0f * timeStep));
    }
}

TEST_CASE("Vitesse selon la distance", "[Player]")
{
    auto player = Player{};
    for (auto step = 1; step <= 20000; ++step)
    {
        player.Update(timeStep, Jetpack::OFF);
        if (step % 1000 == 0)
        {
            REQUIRE(player.GetSpeed() == Catch::Approx(RunSpeedAt(player.GetX())).epsilon(0.001));
        }
    }
    REQUIRE(player.GetSpeed() == config::player::maxRunSpeed);
}

TEST_CASE("Contact", "[Player]")
{
    const auto player = Player{};
    const auto x = player.GetX();
    const auto y = player.GetY();
    const auto width = config::player::width;
    const auto height = config::player::height;
    const auto box = player.GetBox();
    REQUIRE(Zapper{Point{.x = x + 50.0f, .y = y - 35.0f}, Point{.x = x + 50.0f, .y = y + 65.0f}, 60.0f}.Touches(box));
    REQUIRE_FALSE(Zapper{Point{.x = x + width + 30.0f, .y = y - 35.0f},
                         Point{.x = x + width + 30.0f, .y = y + 65.0f}, 60.0f}.Touches(box));
    REQUIRE_FALSE(Zapper{Point{.x = x + 50.0f, .y = y + height + 30.0f},
                         Point{.x = x + 50.0f, .y = y + height + 130.0f}, 60.0f}.Touches(box));
}
