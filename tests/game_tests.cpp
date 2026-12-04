#include <catch2/catch_all.hpp>

import std;
import carrotRide.course;
import carrotRide.game;
import carrotRide.geometry;
import carrotRide.level;
import carrotRide.obstacle;
import carrotRide.player;
import carrotRide.sprite;
import carrotRide.texture;

using namespace carrotRide;

namespace
{
    const Masks& TestMasks()
    {
        static const auto masks = LoadMasks();
        return masks;
    }

    float FinalY(const std::chrono::milliseconds frameTime)
    {
        auto game = Game{42, TestMasks()};
        const auto frames = static_cast<int>(std::chrono::milliseconds{500} / frameTime);
        for (auto frame = 0; frame < frames; ++frame)
        {
            game.Update(frameTime, Jetpack::ON);
        }
        for (auto frame = 0; frame < frames; ++frame)
        {
            game.Update(frameTime, Jetpack::OFF);
        }
        return game.GetPlayer().GetY();
    }
}

TEST_CASE("FPS", "[Game]")
{
    const auto at100Fps = FinalY(std::chrono::milliseconds{10});
    REQUIRE(FinalY(std::chrono::milliseconds{50}) == at100Fps);
    REQUIRE(FinalY(std::chrono::milliseconds{500}) == at100Fps);
}

TEST_CASE("En jeu", "[Game]")
{
    auto game = Game{42, TestMasks()};
    game.Update(std::chrono::seconds{1}, Jetpack::OFF);
    REQUIRE(game.GetState() == GameState::PLAYING);
}

TEST_CASE("En orbite, l'heroine court en combinaison spatiale", "[Game]")
{
    const auto hippodrome = Game{42, TestMasks()};
    const auto orbit = Game{42, TestMasks(), Course::ORBIT};
    REQUIRE(hippodrome.GetPlayer().GetSprite(0.0f).sheet == Sheet::PLAYER);
    REQUIRE(orbit.GetPlayer().GetSprite(0.0f).sheet == Sheet::PLAYER_SPACESUIT);
    REQUIRE(orbit.GetCourse() == Course::ORBIT);
}

TEST_CASE("Collision", "[Game]")
{
    auto game = Game{42, TestMasks()};
    game.Update(std::chrono::minutes{5}, Jetpack::OFF);
    REQUIRE(game.GetState() == GameState::LOST);
}

TEST_CASE("Rester au sol ou au plafond fait perdre", "[Game]")
{
    for (const auto jetpack : {Jetpack::OFF, Jetpack::ON})
    {
        for (const auto seed : {1u, 2u, 3u, 4u, 5u, 42u})
        {
            auto game = Game{seed, TestMasks()};
            game.Update(std::chrono::minutes{3}, jetpack);
            REQUIRE(game.GetState() == GameState::LOST);
            REQUIRE(game.GetDistance() < 400);
        }
    }
}

TEST_CASE("Rester au milieu fait perdre", "[Game]")
{
    constexpr auto middleY = (Player::ceilingY + Player::floorY) / 2.0f;
    for (const auto seed : {1u, 2u, 3u, 4u, 5u, 42u})
    {
        auto game = Game{seed, TestMasks()};
        while (game.GetState() == GameState::PLAYING && game.GetDistance() < 400)
        {
            const auto& player = game.GetPlayer();
            const auto belowMiddle = player.GetY() + 0.1f * player.GetVelocityY() > middleY;
            game.Update(Game::timeStep, belowMiddle ? Jetpack::ON : Jetpack::OFF);
        }
        REQUIRE(game.GetState() == GameState::CRASHING);
    }
}

TEST_CASE("Rebonds avant de perdre", "[Game]")
{
    auto game = Game{42, TestMasks()};
    while (game.GetState() == GameState::PLAYING)
    {
        game.Update(Game::timeStep, Jetpack::OFF);
    }
    REQUIRE(game.GetState() == GameState::CRASHING);
    const auto crashDistance = game.GetDistance();
    auto highest = game.GetPlayer().GetY();
    for (auto step = 0; step < 2000 && game.GetState() == GameState::CRASHING; ++step)
    {
        game.Update(Game::timeStep, Jetpack::ON);
        highest = std::min(highest, game.GetPlayer().GetY());
    }
    REQUIRE(highest < Player::floorY - 50.0f);
    REQUIRE(game.GetState() == GameState::LOST);
    REQUIRE(game.GetDistance() > crashDistance);
    REQUIRE(game.GetPlayer().GetY() == Player::floorY);
}

TEST_CASE("Distance", "[Game]")
{
    auto game = Game{42, TestMasks()};
    game.Update(std::chrono::seconds{1}, Jetpack::OFF);
    REQUIRE(game.GetDistance() == 8);
}

TEST_CASE("Ce qui est dessine ne chevauche jamais un obstacle en jeu", "[Game]")
{
    const auto& masks = TestMasks();
    for (auto seed = 1u; seed <= 100u; ++seed)
    {
        auto game = Game{seed, masks};
        auto random = std::mt19937{seed};
        auto jetpack = Jetpack::OFF;
        for (auto step = 0; step < 4000 && game.GetState() == GameState::PLAYING; ++step)
        {
            if (step % 10 == 0)
            {
                jetpack = std::bernoulli_distribution{0.5}(random) ? Jetpack::ON : Jetpack::OFF;
            }
            game.Update(Game::timeStep, jetpack);
            const auto time = game.GetTime();
            const auto player = game.GetPlayer().GetSprite(time);
            const auto cameraX = game.GetPlayer().GetX() - Player::startX;
            const auto screenPixels = Point{.x = cameraX - std::floor(cameraX)};
            const auto drawnOverlap = std::ranges::any_of(game.GetLevel().GetObstacles(), [&](const auto& obstacle)
            {
                return std::ranges::any_of(obstacle->GetSprites(time), [&](const Sprite& part)
                {
                    return FindContact(player, masks.Of(player.sheet), part, masks.Of(part.sheet), screenPixels)
                        .has_value();
                });
            });
            REQUIRE_FALSE((game.GetState() == GameState::PLAYING && drawnOverlap));
        }
    }
}
