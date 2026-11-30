export module carrotRide.game;

import std;
import carrotRide.level;
import carrotRide.player;

export namespace carrotRide
{
    enum class GameState
    {
        PLAYING,
        CRASHING,
        LOST
    };

    class Game
    {
    public:
        void Update(std::chrono::nanoseconds elapsed, Jetpack jetpack);
        int GetDistance() const;

        inline const Player& GetPlayer() const { return player; }
        inline const Level& GetLevel() const { return level; }
        inline GameState GetState() const { return state; }

        explicit Game(unsigned int seed);

    private:
        void StepPlaying(Jetpack jetpack);
        void StepCrashing();

        Player player{};
        Level level;
        GameState state{GameState::PLAYING};
        std::chrono::nanoseconds pendingTime{0};
    };
}
