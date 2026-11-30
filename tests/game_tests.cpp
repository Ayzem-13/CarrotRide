#include <catch2/catch_all.hpp>

import std;
import carrotRide.game;
import carrotRide.player;
import carrotRide.sprite;
import carrotRide.texture;

using namespace carrotRide;

namespace
{
    const Masks& TestMasks()
    {
        static const auto masks = LoadMasks();
        return masks;
    }

    float FinalY(const std::chrono::milliseconds frameTime)
    {
        auto game = Game{42, TestMasks()};
        const auto frames = static_cast<int>(std::chrono::milliseconds{500} / frameTime);
        for (auto frame = 0; frame < frames; ++frame)
        {
            game.Update(frameTime, Jetpack::ON);
        }
        for (auto frame = 0; frame < frames; ++frame)
        {
            game.Update(frameTime, Jetpack::OFF);
        }
        return game.GetPlayer().GetY();
    }
}

TEST_CASE("FPS", "[Game]")
{
    const auto at100Fps = FinalY(std::chrono::milliseconds{10});
    REQUIRE(FinalY(std::chrono::milliseconds{50}) == at100Fps);
    REQUIRE(FinalY(std::chrono::milliseconds{500}) == at100Fps);
}

TEST_CASE("En jeu", "[Game]")
{
    auto game = Game{42, TestMasks()};
    game.Update(std::chrono::seconds{1}, Jetpack::OFF);
    REQUIRE(game.GetState() == GameState::PLAYING);
}

TEST_CASE("Collision", "[Game]")
{
    auto game = Game{42, TestMasks()};
    game.Update(std::chrono::minutes{5}, Jetpack::OFF);
    REQUIRE(game.GetState() == GameState::LOST);
}

TEST_CASE("Rester au sol ou au plafond fait perdre", "[Game]")
{
    for (const auto jetpack : {Jetpack::OFF, Jetpack::ON})
    {
        for (const auto seed : {1u, 2u, 3u, 4u, 5u, 42u})
        {
            auto game = Game{seed, TestMasks()};
            game.Update(std::chrono::minutes{3}, jetpack);
            REQUIRE(game.GetState() == GameState::LOST);
            REQUIRE(game.GetDistance() < 400);
        }
    }
}

TEST_CASE("Rester au milieu fait perdre", "[Game]")
{
    constexpr auto middleY = (Player::ceilingY + Player::floorY) / 2.0f;
    for (const auto seed : {1u, 2u, 3u, 4u, 5u, 42u})
    {
        auto game = Game{seed, TestMasks()};
        while (game.GetState() == GameState::PLAYING && game.GetDistance() < 400)
        {
            const auto& player = game.GetPlayer();
            const auto belowMiddle = player.GetY() + 0.1f * player.GetVelocityY() > middleY;
            game.Update(Game::timeStep, belowMiddle ? Jetpack::ON : Jetpack::OFF);
        }
        REQUIRE(game.GetState() == GameState::CRASHING);
    }
}

TEST_CASE("Rebonds avant de perdre", "[Game]")
{
    auto game = Game{42, TestMasks()};
    while (game.GetState() == GameState::PLAYING)
    {
        game.Update(Game::timeStep, Jetpack::OFF);
    }
    REQUIRE(game.GetState() == GameState::CRASHING);
    const auto crashDistance = game.GetDistance();
    auto highest = game.GetPlayer().GetY();
    for (auto step = 0; step < 2000 && game.GetState() == GameState::CRASHING; ++step)
    {
        game.Update(Game::timeStep, Jetpack::ON);
        highest = std::min(highest, game.GetPlayer().GetY());
    }
    REQUIRE(highest < Player::floorY - 50.0f);
    REQUIRE(game.GetState() == GameState::LOST);
    REQUIRE(game.GetDistance() > crashDistance);
    REQUIRE(game.GetPlayer().GetY() == Player::floorY);
}

TEST_CASE("Distance", "[Game]")
{
    auto game = Game{42, TestMasks()};
    game.Update(std::chrono::seconds{1}, Jetpack::OFF);
    REQUIRE(game.GetDistance() == 8);
}
