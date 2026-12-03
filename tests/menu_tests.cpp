#include <catch2/catch_all.hpp>

import std;
import carrotRide.menu;

using namespace carrotRide;

TEST_CASE("Le menu commence sur l'hippodrome, seul niveau debloque", "[Menu]")
{
    const auto menu = Menu{};
    REQUIRE(menu.GetSelected() == Course::HIPPODROME);
    REQUIRE(menu.IsUnlocked(Course::HIPPODROME));
    REQUIRE_FALSE(menu.IsUnlocked(Course::MYSTERY));
}

TEST_CASE("Les fleches passent d'une carte a l'autre sans sortir du menu", "[Menu]")
{
    auto menu = Menu{};
    menu.SelectPrevious();
    REQUIRE(menu.GetSelected() == Course::HIPPODROME);
    menu.SelectNext();
    REQUIRE(menu.GetSelected() == Course::MYSTERY);
    menu.SelectNext();
    REQUIRE(menu.GetSelected() == Course::MYSTERY);
    menu.SelectPrevious();
    REQUIRE(menu.GetSelected() == Course::HIPPODROME);
}

TEST_CASE("Entree lance seulement un niveau debloque", "[Menu]")
{
    auto menu = Menu{};
    REQUIRE(menu.Choose() == Course::HIPPODROME);
    menu.SelectNext();
    REQUIRE_FALSE(menu.Choose().has_value());
}
