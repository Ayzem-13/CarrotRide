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
        static constexpr std::chrono::milliseconds timeStep{5};
        static constexpr std::chrono::milliseconds maxFrameTime{100};

        void Update(std::chrono::nanoseconds elapsed, Jetpack jetpack);
        int GetDistance() const;
        float GetTime() const;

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
        int steps{0};
    };
}
