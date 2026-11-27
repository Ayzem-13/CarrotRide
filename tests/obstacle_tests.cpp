#include <catch2/catch_all.hpp>

import carrotRide.obstacle;

using namespace carrotRide;

namespace
{
    Box Square(const float x, const float y)
    {
        return Box{.x = x, .y = y, .width = 50.0f, .height = 50.0f};
    }

    Zapper Horizontal()
    {
        return Zapper{Point{.x = 100.0f, .y = 200.0f}, Point{.x = 300.0f, .y = 200.0f}, 30.0f};
    }

    Zapper Vertical()
    {
        return Zapper{Point{.x = 200.0f, .y = 100.0f}, Point{.x = 200.0f, .y = 300.0f}, 30.0f};
    }
}

TEST_CASE("Barre horizontale", "[Obstacle]")
{
    const auto bar = Horizontal();
    REQUIRE(bar.Touches(Square(150.0f, 160.0f)));
    REQUIRE_FALSE(bar.Touches(Square(150.0f, 300.0f)));
}

TEST_CASE("Barre verticale", "[Obstacle]")
{
    const auto bar = Vertical();
    REQUIRE(bar.Touches(Square(160.0f, 150.0f)));
    REQUIRE_FALSE(bar.Touches(Square(300.0f, 150.0f)));
}

TEST_CASE("Bords qui se touchent", "[Obstacle]")
{
    const auto horizontal = Horizontal();
    REQUIRE_FALSE(horizontal.Touches(Square(50.0f, 160.0f)));
    REQUIRE_FALSE(horizontal.Touches(Square(300.0f, 160.0f)));
    REQUIRE_FALSE(horizontal.Touches(Square(150.0f, 135.0f)));
    REQUIRE_FALSE(horizontal.Touches(Square(150.0f, 215.0f)));

    const auto vertical = Vertical();
    REQUIRE_FALSE(vertical.Touches(Square(135.0f, 150.0f)));
    REQUIRE_FALSE(vertical.Touches(Square(215.0f, 150.0f)));
    REQUIRE_FALSE(vertical.Touches(Square(160.0f, 50.0f)));
    REQUIRE_FALSE(vertical.Touches(Square(160.0f, 300.0f)));
}

TEST_CASE("Boite englobante", "[Obstacle]")
{
    REQUIRE(Horizontal().GetBounds() == Box{.x = 100.0f, .y = 185.0f, .width = 200.0f, .height = 30.0f});
    REQUIRE(Vertical().GetBounds() == Box{.x = 185.0f, .y = 100.0f, .width = 30.0f, .height = 200.0f});
}
