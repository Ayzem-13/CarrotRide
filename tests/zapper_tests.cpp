#include <catch2/catch_all.hpp>

import std;
import carrotRide.geometry;
import carrotRide.zapper;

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

    RotatingZapper Turning(const float angularSpeed)
    {
        return RotatingZapper{Point{.x = -100.0f, .y = 0.0f}, Point{.x = 100.0f, .y = 0.0f}, 30.0f, angularSpeed};
    }
}

TEST_CASE("Barre horizontale", "[Zapper]")
{
    const auto bar = Horizontal();
    REQUIRE(bar.Touches(Square(150.0f, 160.0f)));
    REQUIRE_FALSE(bar.Touches(Square(150.0f, 300.0f)));
}

TEST_CASE("Barre verticale", "[Zapper]")
{
    const auto bar = Vertical();
    REQUIRE(bar.Touches(Square(160.0f, 150.0f)));
    REQUIRE_FALSE(bar.Touches(Square(300.0f, 150.0f)));
}

TEST_CASE("Barre diagonale", "[Zapper]")
{
    const auto bar = Diagonal();
    REQUIRE(bar.Touches(Square(130.0f, 130.0f)));
    REQUIRE(bar.Touches(Square(180.0f, 120.0f)));
    REQUIRE_FALSE(bar.Touches(Square(200.0f, 100.0f)));
}

TEST_CASE("Coins vides de la boite englobante", "[Zapper]")
{
    const auto bar = Diagonal();
    REQUIRE_FALSE(bar.Touches(Square(250.0f, 0.0f)));
    REQUIRE_FALSE(bar.Touches(Square(0.0f, 250.0f)));
}

TEST_CASE("Bout rond", "[Zapper]")
{
    const auto diagonal = Diagonal();
    REQUIRE(diagonal.Touches(Square(290.0f, 290.0f)));
    REQUIRE(diagonal.Touches(Square(310.0f, 310.0f)));
    REQUIRE_FALSE(diagonal.Touches(Square(311.0f, 311.0f)));

    const auto horizontal = Horizontal();
    REQUIRE(horizontal.Touches(Square(310.0f, 175.0f)));
    REQUIRE_FALSE(horizontal.Touches(Square(311.0f, 211.0f)));
}

TEST_CASE("Bords qui se touchent", "[Zapper]")
{
    const auto horizontal = Horizontal();
    REQUIRE_FALSE(horizontal.Touches(Square(35.0f, 160.0f)));
    REQUIRE_FALSE(horizontal.Touches(Square(315.0f, 160.0f)));
    REQUIRE_FALSE(horizontal.Touches(Square(150.0f, 135.0f)));
    REQUIRE_FALSE(horizontal.Touches(Square(150.0f, 215.0f)));

    const auto vertical = Vertical();
    REQUIRE_FALSE(vertical.Touches(Square(135.0f, 150.0f)));
    REQUIRE_FALSE(vertical.Touches(Square(215.0f, 150.0f)));
    REQUIRE_FALSE(vertical.Touches(Square(160.0f, 35.0f)));
    REQUIRE_FALSE(vertical.Touches(Square(160.0f, 315.0f)));
}

TEST_CASE("Boite englobante", "[Zapper]")
{
    REQUIRE(Horizontal().GetBounds() == Box{.x = 85.0f, .y = 185.0f, .width = 230.0f, .height = 30.0f});
    REQUIRE(Vertical().GetBounds() == Box{.x = 185.0f, .y = 85.0f, .width = 30.0f, .height = 230.0f});
    REQUIRE(Diagonal().GetBounds() == Box{.x = -15.0f, .y = -15.0f, .width = 330.0f, .height = 330.0f});
}

TEST_CASE("Barre tournante", "[Zapper]")
{
    auto bar = Turning(std::numbers::pi_v<float> / 2.0f);
    REQUIRE_FALSE(bar.Touches(Square(-25.0f, 60.0f)));
    bar.Update(1.0f, Box{});
    REQUIRE(bar.GetStart().x == Catch::Approx(0.0f).margin(0.01f));
    REQUIRE(bar.GetStart().y == Catch::Approx(-100.0f));
    REQUIRE(bar.GetEnd().x == Catch::Approx(0.0f).margin(0.01f));
    REQUIRE(bar.GetEnd().y == Catch::Approx(100.0f));
    REQUIRE(bar.Touches(Square(-25.0f, 60.0f)));
}

TEST_CASE("Boite balayee par une barre tournante", "[Zapper]")
{
    auto bar = Turning(1.0f);
    const auto swept = bar.GetBounds();
    for (auto step = 0; step < 64; ++step)
    {
        bar.Update(0.1f, Box{});
        const auto own = Zapper{bar.GetStart(), bar.GetEnd(), bar.GetThickness()}.GetBounds();
        REQUIRE(bar.GetBounds() == swept);
        REQUIRE(own.x >= swept.x);
        REQUIRE(own.y >= swept.y);
        REQUIRE(own.x + own.width <= swept.x + swept.width);
        REQUIRE(own.y + own.height <= swept.y + swept.height);
    }
}

TEST_CASE("Barre tournante en biais", "[Zapper]")
{
    auto bar = Turning(std::numbers::pi_v<float> / 4.0f);
    bar.Update(1.0f, Box{});
    REQUIRE(bar.Touches(Square(40.0f, 40.0f)));
    REQUIRE_FALSE(bar.Touches(Square(86.0f, 50.0f)));
    REQUIRE_FALSE(bar.Touches(Square(50.0f, 86.0f)));
}
