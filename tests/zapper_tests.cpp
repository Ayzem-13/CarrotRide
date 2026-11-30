#include <catch2/catch_all.hpp>

import std;
import carrotRide.geometry;
import carrotRide.sprite;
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

TEST_CASE("Bouts ronds qui couvrent les bornes", "[Zapper]")
{
    const auto diagonal = Diagonal();
    REQUIRE(diagonal.Touches(Square(290.0f, 290.0f)));
    REQUIRE(diagonal.Touches(Square(329.0f, 329.0f)));
    REQUIRE_FALSE(diagonal.Touches(Square(330.0f, 330.0f)));

    const auto horizontal = Horizontal();
    REQUIRE(horizontal.Touches(Square(329.0f, 229.0f)));
    REQUIRE_FALSE(horizontal.Touches(Square(330.0f, 230.0f)));
}

TEST_CASE("Bords qui se touchent", "[Zapper]")
{
    const auto horizontal = Horizontal();
    REQUIRE_FALSE(horizontal.Touches(Square(8.0f, 160.0f)));
    REQUIRE_FALSE(horizontal.Touches(Square(342.0f, 160.0f)));
    REQUIRE_FALSE(horizontal.Touches(Square(150.0f, 135.0f)));
    REQUIRE_FALSE(horizontal.Touches(Square(150.0f, 215.0f)));

    const auto vertical = Vertical();
    REQUIRE_FALSE(vertical.Touches(Square(135.0f, 150.0f)));
    REQUIRE_FALSE(vertical.Touches(Square(215.0f, 150.0f)));
    REQUIRE_FALSE(vertical.Touches(Square(160.0f, 8.0f)));
    REQUIRE_FALSE(vertical.Touches(Square(160.0f, 342.0f)));
}

TEST_CASE("La boite englobante contient tout le dessin", "[Zapper]")
{
    for (const auto& bar : {Horizontal(), Vertical(), Diagonal()})
    {
        const auto bounds = bar.GetBounds();
        for (const auto& sprite : bar.GetSprites(0.0f))
        {
            const auto angle = sprite.rotation * std::numbers::pi_v<float> / 180.0f;
            const auto halfWidth = sprite.cell.width * Sprite::scale / 2.0f;
            const auto halfHeight = sprite.cell.height * Sprite::scale / 2.0f;
            const auto reachX = std::abs(halfWidth * std::cos(angle)) + std::abs(halfHeight * std::sin(angle));
            const auto reachY = std::abs(halfWidth * std::sin(angle)) + std::abs(halfHeight * std::cos(angle));
            REQUIRE(sprite.center.x - reachX >= Catch::Approx(bounds.x).margin(0.01f));
            REQUIRE(sprite.center.y - reachY >= Catch::Approx(bounds.y).margin(0.01f));
            REQUIRE(sprite.center.x + reachX <= Catch::Approx(bounds.x + bounds.width).margin(0.01f));
            REQUIRE(sprite.center.y + reachY <= Catch::Approx(bounds.y + bounds.height).margin(0.01f));
        }
    }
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
    REQUIRE_FALSE(bar.Touches(Square(115.0f, 50.0f)));
    REQUIRE_FALSE(bar.Touches(Square(50.0f, 115.0f)));
}
