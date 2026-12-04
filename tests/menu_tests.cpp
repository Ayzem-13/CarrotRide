#include <catch2/catch_all.hpp>

import std;
import carrotRide.menu;
import carrotRide.progress;

using namespace carrotRide;

namespace
{
    PlayerProgress FirstLaunch()
    {
        const auto folder = std::filesystem::temp_directory_path() / "carrotRide_menu_tests";
        std::filesystem::remove_all(folder);
        std::filesystem::create_directories(folder);
        return PlayerProgress{folder / "save.txt"};
    }
}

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
    REQUIRE(menu.GetSelected() == Course::ORBIT);
    menu.SelectNext();
    REQUIRE(menu.GetSelected() == Course::ORBIT);
    menu.SelectPrevious();
    REQUIRE(menu.GetSelected() == Course::HIPPODROME);
}

TEST_CASE("Entree ne lance qu'un monde debloque", "[Menu]")
{
    auto progress = FirstLaunch();
    auto menu = Menu{};
    REQUIRE(menu.Choose(progress) == Course::HIPPODROME);
    menu.SelectNext();
    REQUIRE_FALSE(menu.Choose(progress).has_value());
    progress.Unlock(Course::ORBIT);
    REQUIRE(menu.Choose(progress) == Course::ORBIT);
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
    const auto progress = FirstLaunch();
    auto menu = Menu{};
    menu.OpenControls();
    menu.SelectNext();
    REQUIRE(menu.GetSelected() == Course::HIPPODROME);
    REQUIRE_FALSE(menu.Choose(progress).has_value());
    menu.CloseControls();
    REQUIRE(menu.Choose(progress) == Course::HIPPODROME);
}
