#include <catch2/catch_all.hpp>

import std;
import carrotRide.course;
import carrotRide.game;
import carrotRide.geometry;
import carrotRide.zapper;
import carrotRide.player;
import carrotRide.sprite;
import carrotRide.theme;

using namespace carrotRide;

namespace
{
    constexpr auto timeStep = std::chrono::duration<float>{Game::timeStep}.count();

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
    REQUIRE(Player{}.GetY() == Player::floorY);
}

TEST_CASE("Course", "[Player]")
{
    auto player = Player{};
    player.Update(2.0f, Jetpack::OFF);
    REQUIRE(player.GetX() == Player::startX + 2.0f * Player::runSpeed);
}

TEST_CASE("Acceleration", "[Player]")
{
    auto player = Player{};
    player.Update(10.0f, Jetpack::OFF);
    REQUIRE(player.GetSpeed() > Player::runSpeed);
}

TEST_CASE("Vitesse max", "[Player]")
{
    auto player = Player{};
    player.Update(1000.0f, Jetpack::OFF);
    REQUIRE(player.GetSpeed() == Player::maxRunSpeed);
}

TEST_CASE("Course acceleree", "[Player]")
{
    auto player = Player{};
    for (auto step = 0; step < 1000; ++step)
    {
        player.Update(0.01f, Jetpack::OFF);
    }
    REQUIRE(player.GetX() > Player::startX + 10.0f * Player::runSpeed);
}

TEST_CASE("Sol", "[Player]")
{
    auto player = Player{};
    player.Update(10.0f, Jetpack::OFF);
    REQUIRE(player.GetY() == Player::floorY);
}

TEST_CASE("Jetpack", "[Player]")
{
    auto player = Player{};
    player.Update(0.1f, Jetpack::ON);
    REQUIRE(player.GetY() < Player::floorY);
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
    REQUIRE(player.GetY() == Player::ceilingY);
}

TEST_CASE("Chute apres le plafond", "[Player]")
{
    auto player = Player{};
    player.Update(10.0f, Jetpack::ON);
    player.Update(0.1f, Jetpack::OFF);
    REQUIRE(player.GetY() > Player::ceilingY);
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
        REQUIRE(player.GetY() == Player::floorY);
        REQUIRE(player.GetSpeed() == 0.0f);
        REQUIRE(player.GetX() > crashX);
    }
}

TEST_CASE("Temps pour changer de hauteur", "[Player]")
{
    auto atCeiling = Player{};
    atCeiling.Update(10.0f, Jetpack::ON);
    constexpr auto corridor = Player::floorY - Player::ceilingY;
    for (const auto height : {10.0f, 100.0f, 200.0f, 300.0f, 450.0f, corridor - 10.0f})
    {
        const auto risingTime = static_cast<float>(StepsToShift(Player{}, Jetpack::ON, height)) * timeStep;
        const auto fallingTime = static_cast<float>(StepsToShift(atCeiling, Jetpack::OFF, height)) * timeStep;
        REQUIRE(risingTime == Catch::Approx(TimeToShift(height, Player::earthGravity)).margin(2.0f * timeStep));
        REQUIRE(fallingTime == Catch::Approx(TimeToShift(height, Player::earthGravity)).margin(2.0f * timeStep));
    }
}

TEST_CASE("En orbite, la gravite plus faible fait monter plus vite et retomber moins vite", "[Player]")
{
    const auto orbitGravity = ThemeOf(Course::ORBIT).gravity;
    REQUIRE(orbitGravity < ThemeOf(Course::HIPPODROME).gravity);
    auto earth = Player{};
    auto orbit = Player{Sheet::PLAYER_SPACESUIT, orbitGravity};
    for (auto step = 0; step < 40; ++step)
    {
        earth.Update(timeStep, Jetpack::ON);
        orbit.Update(timeStep, Jetpack::ON);
    }
    REQUIRE(orbit.GetY() < earth.GetY());
    earth.Update(10.0f, Jetpack::ON);
    orbit.Update(10.0f, Jetpack::ON);
    for (auto step = 0; step < 40; ++step)
    {
        earth.Update(timeStep, Jetpack::OFF);
        orbit.Update(timeStep, Jetpack::OFF);
    }
    REQUIRE(orbit.GetY() < earth.GetY());
    REQUIRE(TimeToShift(200.0f, orbitGravity) > TimeToShift(200.0f, Player::earthGravity));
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
    REQUIRE(player.GetSpeed() == Player::maxRunSpeed);
}

TEST_CASE("Contact", "[Player]")
{
    const auto player = Player{};
    const auto x = player.GetX();
    const auto y = player.GetY();
    const auto width = Player::width;
    const auto height = Player::height;
    const auto box = player.GetBox();
    REQUIRE(Zapper{Point{.x = x + 50.0f, .y = y - 35.0f}, Point{.x = x + 50.0f, .y = y + 65.0f}, 60.0f}.Touches(box));
    REQUIRE_FALSE(Zapper{Point{.x = x + width + 45.0f, .y = y - 35.0f},
                         Point{.x = x + width + 45.0f, .y = y + 65.0f}, 60.0f}.Touches(box));
    REQUIRE_FALSE(Zapper{Point{.x = x + 50.0f, .y = y + height + 45.0f},
                         Point{.x = x + 50.0f, .y = y + height + 145.0f}, 60.0f}.Touches(box));
}

TEST_CASE("En attaquant, la joueuse joue une fois sa ligne de lancer puis reprend son vol", "[Player]")
{
    auto player = Player{};
    player.Update(timeStep, Jetpack::ON);
    player.Attack();
    constexpr auto attackRow = 7.0f * 64.0f;
    REQUIRE(player.GetSprite(0.0f).cell.y == attackRow);
    auto columns = std::vector<float>{};
    while (player.GetSprite(0.0f).cell.y == attackRow)
    {
        columns.push_back(player.GetSprite(0.0f).cell.x);
        player.Update(timeStep, Jetpack::ON);
    }
    REQUIRE(std::ranges::is_sorted(columns));
    REQUIRE(columns.back() == 4.0f * 64.0f);
    REQUIRE(static_cast<float>(columns.size()) * timeStep > Player::throwRelease);
    REQUIRE(player.GetSprite(0.0f).cell.y == 2.0f * 64.0f);
}

TEST_CASE("La main qui lance est devant la joueuse", "[Player]")
{
    const auto player = Player{};
    const auto hand = player.GetHand();
    const auto center = player.GetSprite(0.0f).center;
    REQUIRE(hand.x > center.x);
    REQUIRE(std::abs(hand.y - center.y) < Player::height / 2.0f);
}

TEST_CASE("Touchee par un fer, la joueuse recule puis reste sonnee 1 s sans tomber", "[Player]")
{
    auto player = Player{};
    player.Update(timeStep, Jetpack::ON);
    player.Recoil();
    REQUIRE(player.IsStunned());
    REQUIRE(player.GetSprite(0.0f).cell.y == 6.0f * 64.0f);
    REQUIRE(player.GetSprite(0.0f).cell.x == 0.0f);
    for (auto step = 0; step < static_cast<int>(0.4f / timeStep); ++step)
    {
        player.Update(timeStep, Jetpack::ON);
    }
    REQUIRE(player.GetSprite(0.0f).cell.y == 2.0f * 64.0f);
    REQUIRE(player.IsStunned());
    for (auto step = 0; step < static_cast<int>((Player::stunSeconds - 0.4f) / timeStep) + 2; ++step)
    {
        player.Update(timeStep, Jetpack::ON);
    }
    REQUIRE_FALSE(player.IsStunned());
    REQUIRE_FALSE(player.IsStopped());
}
