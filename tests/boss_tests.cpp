#include <catch2/catch_all.hpp>

import std;
import carrotRide.boss;
import carrotRide.game;
import carrotRide.geometry;
import carrotRide.player;
import carrotRide.sprite;

using namespace carrotRide;

namespace
{
    constexpr auto timeStep = std::chrono::duration<float>{Game::timeStep}.count();
    constexpr auto playerX = Boss::fromX;

    void Wait(Boss& boss, const float seconds)
    {
        const auto steps = static_cast<int>(std::round(seconds / timeStep));
        for (auto step = 0; step < steps; ++step)
        {
            boss.Update(timeStep);
        }
    }

    float ScreenLeftOf(const Sprite& sprite)
    {
        return sprite.center.x - sprite.cell.width * Sprite::scale / 2.0f - (playerX - Player::startX);
    }
}

TEST_CASE("La rivale arrive a 800 m au compteur meme avec les metres bonus du live", "[Boss]")
{
    for (const auto bonusMetres : {0, 5, 135})
    {
        const auto trackMetres = (Boss::ArrivalX(bonusMetres) - Player::startX) / world::pixelsPerMeter;
        REQUIRE(static_cast<int>(trackMetres) + bonusMetres == 800);
    }
}

TEST_CASE("La rivale attend son heure, cachee", "[Boss]")
{
    auto boss = Boss{};
    Wait(boss, 10.0f);
    REQUIRE(boss.GetState() == BossState::WAITING);
    REQUIRE_FALSE(boss.GetSprite(playerX).has_value());
    REQUIRE_FALSE(boss.IsAnnouncing());
}

TEST_CASE("La rivale arrive par la droite de l'ecran puis plane face a la joueuse", "[Boss]")
{
    auto boss = Boss{};
    boss.Start();
    REQUIRE(boss.GetState() == BossState::ARRIVING);
    const auto entering = boss.GetSprite(playerX);
    REQUIRE(entering.has_value());
    REQUIRE(entering->sheet == Sheet::RIVAL);
    REQUIRE(ScreenLeftOf(*entering) >= world::width);
    Wait(boss, Boss::arriveSeconds / 2.0f);
    const auto halfway = boss.GetSprite(playerX);
    REQUIRE(ScreenLeftOf(*halfway) < world::width);
    REQUIRE(halfway->center.x < entering->center.x);
    Wait(boss, Boss::arriveSeconds / 2.0f + 0.1f);
    REQUIRE(boss.GetState() == BossState::HOVERING);
    auto lowest = 0.0f;
    auto highest = world::height;
    for (auto step = 0; step < 400; ++step)
    {
        boss.Update(timeStep);
        const auto sprite = boss.GetSprite(playerX);
        REQUIRE(sprite->center.x == playerX + Boss::hoverAhead);
        REQUIRE(sprite->center.y - sprite->cell.height * Sprite::scale / 2.0f >= Player::ceilingY);
        REQUIRE(sprite->center.y + sprite->cell.height * Sprite::scale / 2.0f <= Player::floorY + Player::height);
        lowest = std::max(lowest, sprite->center.y);
        highest = std::min(highest, sprite->center.y);
    }
    REQUIRE(lowest - highest > 20.0f);
}

TEST_CASE("BOSS ! s'affiche pendant l'arrivee de la rivale", "[Boss]")
{
    auto boss = Boss{};
    boss.Start();
    REQUIRE(boss.IsAnnouncing());
    Wait(boss, Boss::announceSeconds - 0.1f);
    REQUIRE(boss.IsAnnouncing());
    Wait(boss, 0.2f);
    REQUIRE_FALSE(boss.IsAnnouncing());
}

TEST_CASE("En partant, la rivale se retourne une seule fois et s'envole sans redescendre", "[Boss]")
{
    auto boss = Boss{};
    boss.Start();
    while (boss.GetState() != BossState::LEAVING)
    {
        boss.Update(timeStep);
    }
    auto columns = std::vector<int>{};
    auto heights = std::vector<float>{};
    while (boss.GetState() == BossState::LEAVING)
    {
        const auto sprite = boss.GetSprite(playerX);
        columns.push_back(static_cast<int>(sprite->cell.x / Boss::cell.x));
        heights.push_back(sprite->center.y);
        boss.Update(timeStep);
    }
    REQUIRE(columns.front() == 0);
    REQUIRE(columns.back() == 3);
    REQUIRE(std::ranges::is_sorted(columns));
    REQUIRE(std::ranges::is_sorted(heights, std::ranges::greater{}));
}

TEST_CASE("En attendant le combat, la rivale repart en haut a droite puis disparait", "[Boss]")
{
    auto boss = Boss{};
    boss.Start();
    Wait(boss, Boss::arriveSeconds + Boss::hoverSeconds + 0.1f);
    REQUIRE(boss.GetState() == BossState::LEAVING);
    const auto leaving = boss.GetSprite(playerX);
    REQUIRE(leaving->cell.y == 3.0f * Boss::cell.y);
    Wait(boss, Boss::leaveSeconds - 0.2f);
    const auto later = boss.GetSprite(playerX);
    REQUIRE(later->center.x > leaving->center.x);
    REQUIRE(later->center.y < leaving->center.y);
    Wait(boss, 0.3f);
    REQUIRE(boss.GetState() == BossState::GONE);
    REQUIRE_FALSE(boss.GetSprite(playerX).has_value());
}
