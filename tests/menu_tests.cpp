#include <catch2/catch_all.hpp>

import std;
import carrotRide.menu;

using namespace carrotRide;

TEST_CASE("Le menu commence sur l'hippodrome", "[Menu]")
{
    const auto menu = Menu{};
    REQUIRE(menu.GetSelected() == Course::HIPPODROME);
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

TEST_CASE("Entree ne lance qu'un niveau pret a jouer", "[Menu]")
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

TEST_CASE("L'autre monde n'est pas encore jouable", "[Menu]")
{
    REQUIRE_FALSE(Menu::IsReady(Course::MYSTERY));
    REQUIRE(Menu::IsReady(Course::HIPPODROME));
    auto menu = Menu{};
    menu.SelectNext();
    REQUIRE_FALSE(menu.Choose().has_value());
}
