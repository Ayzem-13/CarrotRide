#include <catch2/catch_all.hpp>

import std;
import carrotRide.game;
import carrotRide.player;

using namespace carrotRide;

namespace
{
    float FinalY(const std::chrono::milliseconds frameTime)
    {
        auto game = Game{42};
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
    auto game = Game{42};
    game.Update(std::chrono::seconds{1}, Jetpack::OFF);
    REQUIRE(game.GetState() == GameState::PLAYING);
}

TEST_CASE("Collision", "[Game]")
{
    auto game = Game{42};
    game.Update(std::chrono::minutes{5}, Jetpack::OFF);
    REQUIRE(game.GetState() == GameState::LOST);
}

TEST_CASE("Distance", "[Game]")
{
    auto game = Game{42};
    game.Update(std::chrono::seconds{1}, Jetpack::OFF);
    REQUIRE(game.GetDistance() == 8);
}
