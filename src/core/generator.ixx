export module carrotRide.generator;

import std;
import carrotRide.geometry;
import carrotRide.obstacle;
import carrotRide.player;

namespace carrotRide
{
    struct Pause
    {
        float seconds{};
        bool calm{};
    };

    struct BarChoice
    {
        float maxLength{};
        bool aimed{};
        bool rotates{};
    };
}

export namespace carrotRide
{
    class Generator
    {
    public:
        static constexpr std::array directions{
            Point{.x = 1.0f, .y = 0.0f}, Point{.x = 0.0f, .y = 1.0f},
            Point{.x = 1.0f, .y = -1.0f}, Point{.x = 1.0f, .y = 1.0f}
        };
        static constexpr Ramp maxLength{.easy = 180.0f, .hard = 300.0f};
        static constexpr Ramp aimChance{.easy = 0.7f, .hard = 1.0f};
        static constexpr Ramp barPause{.easy = 1.0f, .hard = 0.2f};
        static constexpr Ramp rotatingChance{.easy = 0.0f, .hard = 0.25f};
        static constexpr float difficultyDistance{world::MetresToPixels(1500.0f)};
        static constexpr float missileFromX{Player::startX + world::MetresToPixels(100.0f)};
        static constexpr Ramp missileChance{.easy = 0.3f, .hard = 1.0f};
        static constexpr Ramp missileCount{.easy = 1.0f, .hard = 3.0f};
        static constexpr float missileInterval{0.7f};
        static constexpr float nightfallX{Player::startX + world::MetresToPixels(500.0f)};
        static constexpr float goldenCarrotFromX{Player::startX + world::MetresToPixels(150.0f)};
        static constexpr float goldenCarrotAfterLive{world::MetresToPixels(200.0f)};

        std::vector<std::unique_ptr<Obstacle>> Next();
        void StartLive(float x);
        void Resume(float x);

        inline float GetEndX() const { return endX; }

        explicit Generator(unsigned int seed);

    private:
        Pause NextPause(float difficulty);
        bool ChooseMissile(float difficulty);
        bool ChooseGoldenCarrot();
        BarChoice ChooseBar(bool warmUp, float difficulty);
        std::size_t PickDirection(std::size_t avoided, std::size_t alsoAvoided);
        Box PlaceBarAndShiftRoute(const Box& shape, bool aimed, float pauseSeconds);
        std::unique_ptr<Obstacle> MakeFrame(Point frameDirection, const Box& passage, float difficulty);
        std::unique_ptr<Obstacle> MakeBar(Point half, const Box& area, bool rotates);
        std::unique_ptr<Obstacle> MakeProp(const Box& passage, const std::vector<std::unique_ptr<Obstacle>>& placed,
                                           float difficulty);

        std::mt19937 random;
        float endX{Player::startX};
        float routeY{Player::floorY};
        std::size_t directionIndex{0};
        bool previousBarRotated{false};
        int barsBeforeCalm{0};
        bool livePending{false};
        float goldenCarrotX{goldenCarrotFromX};
    };

    float NightfallAt(float x);
}
