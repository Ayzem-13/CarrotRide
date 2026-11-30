module carrotRide.game;

import std;
import carrotRide.config;
import carrotRide.level;
import carrotRide.obstacle;
import carrotRide.player;

namespace carrotRide
{
    namespace
    {
        constexpr auto timeStep = std::chrono::duration<float>{config::game::timeStep}.count();
    }

    void Game::Update(const std::chrono::nanoseconds elapsed, const Jetpack jetpack)
    {
        pendingTime += elapsed;
        while (state != GameState::LOST && pendingTime >= config::game::timeStep)
        {
            if (state == GameState::PLAYING)
            {
                StepPlaying(jetpack);
            }
            else
            {
                StepCrashing();
            }
            pendingTime -= config::game::timeStep;
        }
    }

    int Game::GetDistance() const
    {
        return static_cast<int>((player.GetX() - config::player::startX) / config::world::pixelsPerMeter);
    }

    Game::Game(const unsigned int seed) : level{seed}
    {
    }

    void Game::StepPlaying(const Jetpack jetpack)
    {
        player.Update(timeStep, jetpack);
        level.Update(timeStep, player.GetBox());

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
        player.Tumble(timeStep);
        level.Update(timeStep, player.GetBox());
        if (player.IsStopped())
        {
            state = GameState::LOST;
        }
    }
}
