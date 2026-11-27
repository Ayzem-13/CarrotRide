#include <catch2/catch_all.hpp>

import std;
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

    Zapper Diagonal()
    {
        return Zapper{Point{.x = 0.0f, .y = 0.0f}, Point{.x = 300.0f, .y = 300.0f}, 30.0f};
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

TEST_CASE("Barre diagonale", "[Obstacle]")
{
    const auto bar = Diagonal();
    REQUIRE(bar.Touches(Square(130.0f, 130.0f)));
    REQUIRE(bar.Touches(Square(180.0f, 120.0f)));
    REQUIRE_FALSE(bar.Touches(Square(200.0f, 100.0f)));
}

TEST_CASE("Coins vides de la boite englobante", "[Obstacle]")
{
    const auto bar = Diagonal();
    REQUIRE_FALSE(bar.Touches(Square(250.0f, 0.0f)));
    REQUIRE_FALSE(bar.Touches(Square(0.0f, 250.0f)));
}

TEST_CASE("Bout plat", "[Obstacle]")
{
    const auto bar = Diagonal();
    REQUIRE(bar.Touches(Square(290.0f, 290.0f)));
    REQUIRE_FALSE(bar.Touches(Square(310.0f, 310.0f)));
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

    const auto diagonal = Diagonal().GetBounds();
    const auto overhang = 15.0f / std::sqrt(2.0f);
    REQUIRE(diagonal.x == Catch::Approx(-overhang));
    REQUIRE(diagonal.y == Catch::Approx(-overhang));
    REQUIRE(diagonal.width == Catch::Approx(300.0f + 2.0f * overhang));
    REQUIRE(diagonal.height == Catch::Approx(300.0f + 2.0f * overhang));
}
