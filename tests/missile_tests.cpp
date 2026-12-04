#include <catch2/catch_all.hpp>

import std;
import carrotRide.course;
import carrotRide.game;
import carrotRide.geometry;
import carrotRide.missile;
import carrotRide.player;
import carrotRide.theme;

using namespace carrotRide;

namespace
{
    constexpr auto timeStep = std::chrono::duration<float>{Game::timeStep}.count();
    constexpr auto triggerX = 1000.0f;
    constexpr auto halfHeight = Player::height / 2.0f;

    Box PlayerAt(const float x, const float y)
    {
        return Box{.x = x, .y = y, .width = Player::width, .height = Player::height};
    }

    void Wait(Missile& missile, const float seconds, const Box& player)
    {
        const auto steps = static_cast<int>(seconds / timeStep);
        for (auto step = 0; step < steps; ++step)
        {
            missile.Update(timeStep, player);
        }
    }

    Player RunningAtMaxSpeed()
    {
        auto player = Player{};
        while (player.GetSpeed() < Player::maxRunSpeed)
        {
            player.Update(timeStep, Jetpack::OFF);
        }
        return player;
    }

    float DodgeY(const float cruiseY, const Missile& missile)
    {
        constexpr auto margin = 10.0f;
        const auto rocket = missile.GetBounds();
        const auto locked = missile.GetState() == MissileState::LOCKED || missile.GetState() == MissileState::FLYING;
        const auto onCruise = rocket.y < cruiseY + Player::height + margin
                              && rocket.y + rocket.height > cruiseY - margin;
        if (!locked || !onCruise)
        {
            return cruiseY;
        }
        const auto above = rocket.y - Player::height - margin;
        return above >= Player::ceilingY ? above : rocket.y + rocket.height + margin;
    }

    bool SurvivesMissile(const float cruiseY, const bool dodges)
    {
        auto player = RunningAtMaxSpeed();
        auto missile = Missile{player.GetX() + 2.0f * Player::maxRunSpeed};
        auto touched = false;
        auto passed = false;
        for (auto step = 0; step < 2000 && !touched && !passed; ++step)
        {
            const auto targetY = dodges ? DodgeY(cruiseY, missile) : cruiseY;
            const auto belowTarget = player.GetY() + 0.1f * player.GetVelocityY() > targetY;
            player.Update(timeStep, belowTarget ? Jetpack::ON : Jetpack::OFF);
            missile.Update(timeStep, player.GetBox());
            touched = missile.Touches(player.GetBox());
            const auto rocket = missile.GetBounds();
            passed = missile.GetState() == MissileState::FLYING && rocket.x + rocket.width < player.GetX();
        }
        return passed && !touched;
    }
}

TEST_CASE("Missile en attente", "[Missile]")
{
    auto missile = Missile{triggerX};
    const auto player = PlayerAt(triggerX - 1.0f, 300.0f);
    Wait(missile, 5.0f, player);
    REQUIRE(missile.GetState() == MissileState::WAITING);
    REQUIRE_FALSE(missile.Touches(missile.GetBounds()));
    REQUIRE(missile.GetBounds().x > player.x + player.width);
}

TEST_CASE("Avertissement a la hauteur du joueur", "[Missile]")
{
    auto missile = Missile{triggerX};
    missile.Update(timeStep, PlayerAt(triggerX, 300.0f));
    REQUIRE(missile.GetState() == MissileState::WARNING);
    REQUIRE(missile.GetPosition() == Point{.x = triggerX + Missile::warningAhead, .y = 300.0f + halfHeight});

    missile.Update(timeStep, PlayerAt(triggerX + 4.0f, 100.0f));
    REQUIRE(missile.GetPosition() == Point{.x = triggerX + 4.0f + Missile::warningAhead,
                                           .y = 100.0f + halfHeight});

    Wait(missile, Missile::warningTime - 0.05f, PlayerAt(triggerX, 300.0f));
    REQUIRE(missile.GetState() == MissileState::WARNING);
    Wait(missile, 0.1f, PlayerAt(triggerX, 300.0f));
    REQUIRE(missile.GetState() == MissileState::LOCKED);
}

TEST_CASE("Hauteur bloquee", "[Missile]")
{
    auto missile = Missile{triggerX};
    Wait(missile, Missile::warningTime + 0.05f, PlayerAt(triggerX, 300.0f));
    REQUIRE(missile.GetState() == MissileState::LOCKED);

    missile.Update(timeStep, PlayerAt(triggerX + 10.0f, 100.0f));
    REQUIRE(missile.GetPosition() == Point{.x = triggerX + 10.0f + Missile::warningAhead,
                                           .y = 300.0f + halfHeight});

    Wait(missile, Missile::lockTime - 0.05f, PlayerAt(triggerX, 300.0f));
    REQUIRE(missile.GetState() == MissileState::LOCKED);
    Wait(missile, 0.1f, PlayerAt(triggerX, 300.0f));
    REQUIRE(missile.GetState() == MissileState::FLYING);
}

TEST_CASE("Vol vers la gauche", "[Missile]")
{
    auto missile = Missile{triggerX};
    const auto player = PlayerAt(triggerX, 300.0f);
    Wait(missile, Missile::warningTime + Missile::lockTime + 0.1f, player);
    REQUIRE(missile.GetState() == MissileState::FLYING);

    const auto start = missile.GetPosition();
    missile.Update(0.5f, PlayerAt(triggerX, 100.0f));
    REQUIRE(missile.GetPosition() == Point{.x = start.x - 0.5f * Missile::speed, .y = 300.0f + halfHeight});

    const auto rocket = missile.GetBounds();
    REQUIRE(rocket == Box{
        .x = start.x - 0.5f * Missile::speed - Missile::width / 2.0f,
        .y = 300.0f + halfHeight - Missile::height / 2.0f,
        .width = Missile::width,
        .height = Missile::height
    });
    REQUIRE(missile.Touches(PlayerAt(rocket.x, 300.0f)));
    REQUIRE_FALSE(missile.Touches(PlayerAt(rocket.x, rocket.y - Player::height)));
    REQUIRE(missile.Touches(PlayerAt(rocket.x, rocket.y - Player::height + 1.0f)));
}

TEST_CASE("Ne touche qu'en vol", "[Missile]")
{
    auto missile = Missile{triggerX};
    const auto player = PlayerAt(triggerX, 300.0f);
    auto states = std::set<MissileState>{};
    for (auto step = 0; step < 1000 && missile.GetState() != MissileState::FLYING; ++step)
    {
        states.insert(missile.GetState());
        REQUIRE_FALSE(missile.Touches(missile.GetBounds()));
        missile.Update(timeStep, player);
    }
    REQUIRE(states == std::set{MissileState::WAITING, MissileState::WARNING, MissileState::LOCKED});
    REQUIRE(missile.Touches(missile.GetBounds()));
}

TEST_CASE("Missile dans le couloir", "[Missile]")
{
    for (const auto playerY : {Player::ceilingY, Player::floorY})
    {
        auto missile = Missile{triggerX};
        for (auto step = 0; step < 1000; ++step)
        {
            const auto bounds = missile.GetBounds();
            REQUIRE(bounds.y > world::wallThickness);
            REQUIRE(bounds.y + bounds.height < world::height - world::wallThickness);
            missile.Update(timeStep, PlayerAt(triggerX, playerY));
        }
    }
}

TEST_CASE("Assez de temps pour esquiver", "[Missile]")
{
    auto missile = Missile{triggerX};
    auto player = PlayerAt(triggerX, 300.0f);
    for (auto step = 0; step < 1000 && missile.GetState() != MissileState::LOCKED; ++step)
    {
        missile.Update(timeStep, player);
        player.x += Player::maxRunSpeed * timeStep;
    }
    auto secondsBeforeHit = 0.0f;
    for (auto step = 0; step < 1000 && !missile.Touches(player); ++step)
    {
        missile.Update(timeStep, player);
        player.x += Player::maxRunSpeed * timeStep;
        secondsBeforeHit += timeStep;
    }
    REQUIRE(missile.Touches(player));
    for (const auto course : {Course::HIPPODROME, Course::ORBIT})
    {
        REQUIRE(secondsBeforeHit > TimeToShift((Missile::height + Player::height) / 2.0f, ThemeOf(course).gravity));
    }
}

TEST_CASE("Esquivable a toute hauteur a vitesse max", "[Missile]")
{
    constexpr auto middleY = (Player::ceilingY + Player::floorY) / 2.0f;
    for (const auto cruiseY : {Player::ceilingY, Player::ceilingY + 30.0f, middleY,
                               Player::floorY - 30.0f, Player::floorY})
    {
        REQUIRE(SurvivesMissile(cruiseY, true));
        REQUIRE_FALSE(SurvivesMissile(cruiseY, false));
    }
}

TEST_CASE("Alerte visible meme quand une image rame", "[Missile]")
{
    constexpr auto stepsPerFrame = static_cast<int>(Game::maxFrameTime / Game::timeStep);
    auto missile = Missile{triggerX};
    auto framesIn = std::map<MissileState, int>{};
    for (auto frame = 0; frame < 100; ++frame)
    {
        for (auto step = 0; step < stepsPerFrame; ++step)
        {
            missile.Update(timeStep, PlayerAt(triggerX, 300.0f));
        }
        ++framesIn[missile.GetState()];
    }
    REQUIRE(framesIn[MissileState::WARNING] >= 2);
    REQUIRE(framesIn[MissileState::LOCKED] >= 2);
}
