export module carrotRide.game;

import std;
import carrotRide.config;
import carrotRide.player;

export namespace carrotRide
{
    class Game
    {
    public:
        void Update(const std::chrono::nanoseconds elapsed, const Jetpack jetpack)
        {
            constexpr auto timeStep = std::chrono::duration<float>{config::game::timeStep}.count();

            pendingTime += elapsed;
            while (pendingTime >= config::game::timeStep)
            {
                player.Update(timeStep, jetpack);
                pendingTime -= config::game::timeStep;
            }
        }

        const Player& GetPlayer() const { return player; }

    private:
        Player player{};
        std::chrono::nanoseconds pendingTime{0};
    };
}
