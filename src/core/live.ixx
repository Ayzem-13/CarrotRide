export module carrotRide.live;

import std;
import carrotRide.geometry;
import carrotRide.obstacle;

export namespace carrotRide
{
    struct Reward
    {
        Point position{};
        int metres{};
        float age{};
    };

    class Live
    {
    public:
        static constexpr float tempo{138.0f};
        static constexpr float beatSeconds{60.0f / tempo};
        static constexpr int beats{64};
        static constexpr int introBeats{8};
        static constexpr int beatsPerBar{4};
        static constexpr int beatsPerPhrase{8};
        static constexpr int topLevel{7};
        static constexpr float duration{static_cast<float>(beats) * beatSeconds};
        static constexpr int noteMetres{5};
        static constexpr float rewardSeconds{0.8f};

        void Start();
        void Stop();
        void Update(float deltaTime);
        void Collect(Point position);
        int GetBeat() const;

        inline bool IsOn() const { return on; }
        inline float GetFade() const { return fade; }
        inline int GetBonusMetres() const { return bonusMetres; }
        inline const std::vector<Reward>& GetRewards() const { return rewards; }

    private:
        bool on{false};
        float time{0.0f};
        float fade{0.0f};
        int bonusMetres{0};
        std::vector<Reward> rewards{};
    };

    struct Beat
    {
        int level{};
        bool sung{};
    };

    using Melody = std::array<Beat, Live::beats - Live::introBeats>;

    struct LiveStage
    {
        std::vector<std::unique_ptr<Obstacle>> items{};
        float endX{};
    };

    Melody MakeMelody(std::mt19937& random, float difficulty);
    LiveStage MakeLiveStage(float startX, std::mt19937& random, float difficulty);
}
