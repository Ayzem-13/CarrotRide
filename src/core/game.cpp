module carrotRide.game;

import std;
import carrotRide.config;
import carrotRide.player;

namespace carrotRide
{
    void Game::Update(const std::chrono::nanoseconds elapsed, const Jetpack jetpack)
    {
        constexpr auto timeStep = std::chrono::duration<float>{config::game::timeStep}.count();

        pendingTime += elapsed;
        while (pendingTime >= config::game::timeStep)
        {
            player.Update(timeStep, jetpack);
            pendingTime -= config::game::timeStep;
        }
    }
}
