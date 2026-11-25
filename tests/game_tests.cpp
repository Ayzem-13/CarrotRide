#include <catch2/catch_all.hpp>

import std;
import carrotRide.game;
import carrotRide.player;

using namespace carrotRide;

namespace
{
    float FinalY(const std::chrono::milliseconds frameTime)
    {
        auto game = Game{};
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
