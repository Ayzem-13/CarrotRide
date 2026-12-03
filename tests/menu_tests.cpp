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

TEST_CASE("T ouvre l'ecran des touches et Echap le referme", "[Menu]")
{
    auto menu = Menu{};
    REQUIRE_FALSE(menu.IsShowingControls());
    menu.OpenControls();
    REQUIRE(menu.IsShowingControls());
    menu.CloseControls();
    REQUIRE_FALSE(menu.IsShowingControls());
}

TEST_CASE("Sur l'ecran des touches, les fleches et Entree ne font rien", "[Menu]")
{
    auto menu = Menu{};
    menu.OpenControls();
    menu.SelectNext();
    REQUIRE(menu.GetSelected() == Course::HIPPODROME);
    REQUIRE_FALSE(menu.Choose().has_value());
    menu.CloseControls();
    REQUIRE(menu.Choose() == Course::HIPPODROME);
}

TEST_CASE("Debloque, l'autre monde n'est pas encore jouable", "[Menu]")
{
    auto menu = Menu{};
    menu.Unlock(Course::MYSTERY);
    REQUIRE(menu.IsUnlocked(Course::MYSTERY));
    REQUIRE_FALSE(Menu::IsReady(Course::MYSTERY));
    REQUIRE(Menu::IsReady(Course::HIPPODROME));
    menu.SelectNext();
    REQUIRE_FALSE(menu.Choose().has_value());
}
