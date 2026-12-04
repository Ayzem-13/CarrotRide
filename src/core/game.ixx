export module carrotRide.game;

import std;
import carrotRide.boss;
import carrotRide.course;
import carrotRide.level;
import carrotRide.live;
import carrotRide.obstacle;
import carrotRide.player;
import carrotRide.qte;
import carrotRide.shot;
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
        void Type(Arrow arrow);
        int GetDistance() const;
        float GetTime() const;
        float GetScenery() const;

        inline bool IsLive() const { return live.IsOn(); }
        inline int GetLiveBeat() const { return live.GetBeat(); }
        inline float GetLiveFade() const { return live.GetFade(); }
        inline const std::vector<Reward>& GetRewards() const { return live.GetRewards(); }

        inline const Player& GetPlayer() const { return player; }
        inline const Level& GetLevel() const { return level; }
        inline const Boss& GetBoss() const { return boss; }
        inline const std::vector<Shot>& GetShots() const { return shots; }
        inline GameState GetState() const { return state; }
        inline Course GetCourse() const { return course; }

        Game(unsigned int seed, const Masks& masks, Course course = Course::HIPPODROME);

    private:
        void StepPlaying(Jetpack jetpack);
        void StepCrashing();
        void StepBoss();
        void StepShots();
        void Crash();
        bool TouchesPlayer(const Obstacle& obstacle) const;
        bool Hits(const Sprite& part) const;

        std::reference_wrapper<const Masks> masks;
        Course course;
        Player player;
        Level level;
        Live live{};
        Boss boss;
        std::vector<Shot> shots{};
        std::optional<int> carrotDamage{};
        float carrotDelay{0.0f};
        GameState state{GameState::PLAYING};
        std::chrono::nanoseconds pendingTime{0};
        int steps{0};
    };
}
