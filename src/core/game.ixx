export module carrotRide.game;

import std;
import carrotRide.boss;
import carrotRide.level;
import carrotRide.live;
import carrotRide.obstacle;
import carrotRide.player;
import carrotRide.sprite;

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
        float GetNightfall() const;

        inline bool IsLive() const { return live.IsOn(); }
        inline int GetLiveBeat() const { return live.GetBeat(); }
        inline float GetLiveFade() const { return live.GetFade(); }
        inline const std::vector<Reward>& GetRewards() const { return live.GetRewards(); }

        inline const Player& GetPlayer() const { return player; }
        inline const Level& GetLevel() const { return level; }
        inline const Boss& GetBoss() const { return boss; }
        inline GameState GetState() const { return state; }

        Game(unsigned int seed, const Masks& masks);

    private:
        void StepPlaying(Jetpack jetpack);
        void StepCrashing();
        void StepBoss();
        bool TouchesPlayer(const Obstacle& obstacle) const;

        std::reference_wrapper<const Masks> masks;
        Player player{};
        Level level;
        Live live{};
        Boss boss{};
        GameState state{GameState::PLAYING};
        std::chrono::nanoseconds pendingTime{0};
        int steps{0};
    };
}
