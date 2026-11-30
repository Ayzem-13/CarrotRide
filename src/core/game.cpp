module carrotRide.game;

import std;
import carrotRide.geometry;
import carrotRide.level;
import carrotRide.obstacle;
import carrotRide.player;

namespace carrotRide
{
    namespace
    {
        constexpr auto stepSeconds = std::chrono::duration<float>{Game::timeStep}.count();
    }

    void Game::Update(const std::chrono::nanoseconds elapsed, const Jetpack jetpack)
    {
        pendingTime += elapsed;
        while (state != GameState::LOST && pendingTime >= timeStep)
        {
            if (state == GameState::PLAYING)
            {
                StepPlaying(jetpack);
            }
            else
            {
                StepCrashing();
            }
            pendingTime -= timeStep;
            ++steps;
        }
    }

    int Game::GetDistance() const
    {
        return static_cast<int>((player.GetX() - Player::startX) / world::pixelsPerMeter);
    }

    float Game::GetTime() const
    {
        return static_cast<float>(steps) * stepSeconds;
    }

    Game::Game(const unsigned int seed) : level{seed}
    {
    }

    void Game::StepPlaying(const Jetpack jetpack)
    {
        player.Update(stepSeconds, jetpack);
        level.Update(stepSeconds, player.GetBox());

        const auto touchesObstacle = std::ranges::any_of(level.GetObstacles(), [&](const auto& obstacle)
        {
            return obstacle->Touches(player.GetBox());
        });
        if (touchesObstacle)
        {
            player.Crash();
            state = GameState::CRASHING;
        }
    }

    void Game::StepCrashing()
    {
        player.Tumble(stepSeconds);
        level.Update(stepSeconds, player.GetBox());
        if (player.IsStopped())
        {
            state = GameState::LOST;
        }
    }
}
