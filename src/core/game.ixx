export module carrotRide.game;

import std;
import carrotRide.player;

export namespace carrotRide
{
    enum class GameState
    {
        PLAYING,
        LOST
    };

    class Game
    {
    public:
        void Update(std::chrono::nanoseconds elapsed, Jetpack jetpack);

        inline const Player& GetPlayer() const { return player; }
        inline GameState GetState() const { return state; }

    private:
        Player player{};
        GameState state{GameState::PLAYING};
        std::chrono::nanoseconds pendingTime{0};
    };
}
