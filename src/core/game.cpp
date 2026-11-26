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
            pendingTime -= config::game::timeStep;

            const auto touchesObstacle = std::ranges::any_of(level::obstacles, [&](const Obstacle& obstacle)
            {
                return player.Touches(obstacle);
            });
            if (touchesObstacle)
            {
                state = GameState::LOST;
            }
        }
    }
}
