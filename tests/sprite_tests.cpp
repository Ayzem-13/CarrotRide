#include <catch2/catch_all.hpp>

import std;
import carrotRide.game;
import carrotRide.geometry;
import carrotRide.missile;
import carrotRide.player;
import carrotRide.sprite;
import carrotRide.zapper;

using namespace carrotRide;

namespace
{
    constexpr auto timeStep = std::chrono::duration<float>{Game::timeStep}.count();
    constexpr auto playerCell = 64.0f;

    float RowOf(const Player& player)
    {
        return player.GetSprite(0.0f).cell.y / playerCell;
    }
}

TEST_CASE("Image d'une animation selon le temps", "[Sprite]")
{
    constexpr auto animation = Animation{.row = 2, .firstFrame = 1, .frameCount = 3, .frameTime = 0.1f};
    constexpr auto cell = Point{.x = 64.0f, .y = 32.0f};
    REQUIRE(animation.CellAt(cell, 0.0f) == Box{.x = 64.0f, .y = 64.0f, .width = 64.0f, .height = 32.0f});
    REQUIRE(animation.CellAt(cell, 0.15f).x == 128.0f);
    REQUIRE(animation.CellAt(cell, 0.35f).x == 64.0f);
}

TEST_CASE("Animation de la joueuse selon son etat", "[Sprite]")
{
    auto player = Player{};
    player.Update(timeStep, Jetpack::OFF);
    REQUIRE(RowOf(player) == 0.0f);

    player.Update(0.3f, Jetpack::ON);
    REQUIRE(RowOf(player) == 2.0f);

    player.Update(timeStep, Jetpack::OFF);
    REQUIRE(RowOf(player) == 3.0f);

    player.Crash();
    player.Tumble(timeStep);
    REQUIRE(RowOf(player) == 6.0f);
    REQUIRE(player.GetSprite(0.0f).cell.x == 0.0f);
    REQUIRE(player.GetSprite(0.25f).cell.x == 2.0f * playerCell);

    for (auto step = 0; step < 2000 && !player.IsStopped(); ++step)
    {
        player.Tumble(timeStep);
    }
    REQUIRE(player.GetSprite(0.25f).cell.x == 3.0f * playerCell);
}

TEST_CASE("L'horloge du jeu avance par pas fixes", "[Sprite]")
{
    auto game = Game{42};
    REQUIRE(game.GetTime() == 0.0f);
    game.Update(std::chrono::milliseconds{12}, Jetpack::OFF);
    REQUIRE(game.GetTime() == Catch::Approx(2.0f * timeStep));
}

TEST_CASE("Sprites d'une barre", "[Sprite]")
{
    const auto zapper = Zapper{Point{.x = 100.0f, .y = 200.0f}, Point{.x = 300.0f, .y = 200.0f}, 30.0f};
    const auto sprites = zapper.GetSprites(0.0f);
    const auto posts = std::ranges::count(sprites, Sheet::POST, &Sprite::sheet);
    const auto beams = std::ranges::count(sprites, Sheet::BEAM, &Sprite::sheet);
    REQUIRE(posts == 2);
    REQUIRE(beams >= 7);
    for (const auto& sprite : sprites)
    {
        REQUIRE(sprite.center.y == 200.0f);
        REQUIRE(sprite.center.x >= 100.0f);
        REQUIRE(sprite.center.x <= 300.0f);
    }
    REQUIRE(sprites.back().center == Point{.x = 300.0f, .y = 200.0f});
}

TEST_CASE("Les bornes suivent une barre tournante", "[Sprite]")
{
    auto zapper = RotatingZapper{Point{.x = 100.0f, .y = 200.0f}, Point{.x = 300.0f, .y = 200.0f}, 30.0f, 1.0f};
    zapper.Update(0.5f, Box{});
    const auto sprites = zapper.GetSprites(0.0f);
    REQUIRE(sprites.back().center.x == Catch::Approx(zapper.GetEnd().x));
    REQUIRE(sprites.back().center.y == Catch::Approx(zapper.GetEnd().y));
}

TEST_CASE("Fer a cheval seulement en vol", "[Sprite]")
{
    auto missile = Missile{0.0f};
    REQUIRE(missile.GetSprites(0.0f).empty());
    for (auto step = 0; step < 400; ++step)
    {
        missile.Update(timeStep, Box{.x = 10.0f, .y = 300.0f, .width = 50.0f, .height = 100.0f});
    }
    REQUIRE(missile.GetState() == MissileState::FLYING);
    const auto sprites = missile.GetSprites(0.0f);
    REQUIRE(sprites.size() == 1);
    REQUIRE(sprites.front().sheet == Sheet::HORSESHOE);
    REQUIRE(sprites.front().center == missile.GetPosition());
}
