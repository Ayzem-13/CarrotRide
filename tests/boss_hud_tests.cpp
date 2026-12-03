#include <catch2/catch_all.hpp>

import std;
import carrotRide.bossHud;
import carrotRide.geometry;
import carrotRide.player;

using namespace carrotRide;

namespace
{
    Box HeroineAt(const float y)
    {
        return Box{.x = Player::startX, .y = y, .width = Player::width, .height = Player::height};
    }

    bool Overlaps(const Box& first, const Box& second)
    {
        return first.x < second.x + second.width && second.x < first.x + first.width
               && first.y < second.y + second.height && second.y < first.y + first.height;
    }

    float CenterX(const Box& box)
    {
        return box.x + box.width / 2.0f;
    }
}

TEST_CASE("Le QTE suit l'heroine, juste au-dessus de sa tete", "[BossHud]")
{
    const auto heroine = HeroineAt(Player::floorY);
    const auto area = QteArea(heroine);
    REQUIRE(area.y + area.height <= heroine.y);
    REQUIRE(heroine.y - (area.y + area.height) < 20.0f);
    REQUIRE(CenterX(area) == Catch::Approx(CenterX(heroine)).margin(2.0f));
    const auto higher = QteArea(HeroineAt(Player::floorY - 200.0f));
    REQUIRE(higher.y == Catch::Approx(area.y - 200.0f).margin(2.0f));
}

TEST_CASE("Collee au plafond, l'heroine a son QTE sous les pieds", "[BossHud]")
{
    const auto heroine = HeroineAt(Player::ceilingY);
    const auto area = QteArea(heroine);
    REQUIRE(area.y >= heroine.y + heroine.height);
    REQUIRE(area.y - (heroine.y + heroine.height) < 20.0f);
}

TEST_CASE("Le QTE ne cache jamais l'heroine et reste dans le terrain", "[BossHud]")
{
    for (auto y = Player::ceilingY; y <= Player::floorY; y += 1.0f)
    {
        const auto heroine = HeroineAt(y);
        const auto area = QteArea(heroine);
        REQUIRE_FALSE(Overlaps(area, heroine));
        REQUIRE(area.y >= world::wallThickness);
        REQUIRE(area.y + area.height <= world::height - world::wallThickness);
    }
}
