module carrotRide.game;

import std;
import carrotRide.config;
import carrotRide.level;
import carrotRide.player;

namespace carrotRide
{
    void Game::Update(const std::chrono::nanoseconds elapsed, const Jetpack jetpack)
    {
        constexpr auto timeStep = std::chrono::duration<float>{config::game::timeStep}.count();

        pendingTime += elapsed;
        while (state == GameState::PLAYING && pendingTime >= config::game::timeStep)
        {
            player.Update(timeStep, jetpack);
            level.Update(player.GetX(), timeStep);
            pendingTime -= config::game::timeStep;

            const auto touchesObstacle = std::ranges::any_of(level.GetObstacles(), [&](const auto& obstacle)
            {
                return player.Touches(*obstacle);
            });
            if (touchesObstacle)
            {
                state = GameState::LOST;
            }
        }
    }

    int Game::GetDistance() const
    {
        return static_cast<int>((player.GetX() - config::player::startX) / config::score::pixelsPerMeter);
    }

    Game::Game(const unsigned int seed) : level{seed}
    {
        level.Update(player.GetX(), 0.0f);
    }
}
