export module carrotRide.game;

import std;
import carrotRide.player;

export namespace carrotRide
{
    class Game
    {
    public:
        void Update(std::chrono::nanoseconds elapsed, Jetpack jetpack);

        inline const Player& GetPlayer() const { return player; }

    private:
        Player player{};
        std::chrono::nanoseconds pendingTime{0};
    };
}
