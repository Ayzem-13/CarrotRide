#include <catch2/catch_all.hpp>

import std;
import carrotRide.geometry;
import carrotRide.player;
import carrotRide.shot;
import carrotRide.sprite;

using namespace carrotRide;

namespace
{
    constexpr float timeStep{0.005f};
    constexpr Point hand{.x = 114.0f, .y = 300.0f};
    constexpr Point rival{.x = 834.0f, .y = 320.0f};

    float Distance(const Point from, const Point to)
    {
        return std::hypot(to.x - from.x, to.y - from.y);
    }

    void Wait(Shot& shot, const float seconds, const Point target)
    {
        const auto steps = static_cast<int>(std::round(seconds / timeStep));
        for (auto step = 0; step < steps; ++step)
        {
            shot.Update(timeStep, target);
        }
    }
}

TEST_CASE("La carotte file sur la rivale, meme quand elle bouge, et la touche vite", "[Shot]")
{
    auto shot = Shot{ShotKind::CARROT, Sheet::CARROT_SHOT, hand, rival, 12};
    REQUIRE(shot.IsFlying());
    REQUIRE(shot.GetSprite(1000.0f).sheet == Sheet::CARROT_SHOT);
    auto target = rival;
    auto steps = 0;
    while (!shot.HasArrived() && steps < 1000)
    {
        target.y += 0.2f;
        shot.Update(timeStep, target);
        ++steps;
    }
    REQUIRE(shot.HasArrived());
    REQUIRE(Distance(shot.GetOffset(), target) < 1.0f);
    REQUIRE(static_cast<float>(steps) * timeStep < 0.5f);
    REQUIRE(shot.GetDamage() == 12);
}

TEST_CASE("Le fer a cheval file tout droit vers la place de la joueuse au lancer", "[Shot]")
{
    auto shot = Shot{ShotKind::HORSESHOE, Sheet::HORSESHOE, rival, hand};
    REQUIRE(shot.GetSprite(0.0f).sheet == Sheet::HORSESHOE);
    Wait(shot, 0.1f, Point{});
    const auto moved = shot.GetOffset();
    REQUIRE(Distance(rival, moved) == Catch::Approx(Shot::horseshoeSpeed * 0.1f).epsilon(0.01));
    const auto aim = Point{.x = hand.x - rival.x, .y = hand.y - rival.y};
    const auto path = Point{.x = moved.x - rival.x, .y = moved.y - rival.y};
    REQUIRE(aim.x * path.y - aim.y * path.x == Catch::Approx(0.0f).margin(1.0f));
    REQUIRE(aim.x * path.x + aim.y * path.y > 0.0f);
    REQUIRE_FALSE(shot.HasArrived());
}

TEST_CASE("En orbite, la rivale lance des meteorites a la place des fers", "[Shot]")
{
    const auto meteor = Shot{ShotKind::HORSESHOE, Sheet::METEOR, rival, hand};
    REQUIRE(meteor.GetSprite(0.0f).sheet == Sheet::METEOR);
}

TEST_CASE("Le fer a cheval laisse le temps de l'esquiver", "[Shot]")
{
    REQUIRE(Distance(rival, hand) / Shot::horseshoeSpeed > 0.6f);
}

TEST_CASE("Un tir qui touche eclate sur place puis disparait", "[Shot]")
{
    auto shot = Shot{ShotKind::HORSESHOE, Sheet::HORSESHOE, rival, hand};
    Wait(shot, 0.1f, Point{});
    shot.Burst();
    const auto where = shot.GetOffset();
    REQUIRE_FALSE(shot.IsFlying());
    REQUIRE(shot.GetSprite(0.0f).sheet == Sheet::IMPACT);
    Wait(shot, Shot::burstSeconds - 0.05f, Point{});
    REQUIRE(shot.GetOffset().x == where.x);
    REQUIRE_FALSE(shot.IsOver());
    Wait(shot, 0.1f, Point{});
    REQUIRE(shot.IsOver());
}

TEST_CASE("Un fer a cheval esquive disparait une fois sorti de l'ecran a gauche", "[Shot]")
{
    auto shot = Shot{ShotKind::HORSESHOE, Sheet::HORSESHOE, rival, Point{.x = hand.x, .y = rival.y}};
    auto steps = 0;
    while (!shot.IsOver() && steps < 2000)
    {
        shot.Update(timeStep, Point{});
        ++steps;
    }
    REQUIRE(shot.IsOver());
    REQUIRE(shot.GetOffset().x < -Player::startX);
}
