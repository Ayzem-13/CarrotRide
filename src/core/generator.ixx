export module carrotRide.generator;

import std;
import carrotRide.config;
import carrotRide.geometry;
import carrotRide.obstacle;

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
        std::vector<std::unique_ptr<Obstacle>> Next();

        inline float GetEndX() const { return endX; }

        explicit Generator(unsigned int seed);

    private:
        Pause NextPause(float difficulty);
        bool ChooseMissile(float difficulty);
        BarChoice ChooseBar(bool warmUp, float difficulty);
        std::size_t PickDirection(std::size_t avoided, std::size_t alsoAvoided);
        Box PlaceBarAndShiftRoute(const Box& shape, bool aimed, float pauseSeconds);
        std::unique_ptr<Obstacle> MakeFrame(Point frameDirection, const Box& passage, float difficulty);
        std::unique_ptr<Obstacle> MakeBar(Point half, const Box& area, bool rotates);

        std::mt19937 random;
        float endX{config::player::startX};
        float routeY{config::player::floorY};
        std::size_t directionIndex{0};
        bool previousBarRotated{false};
        int barsBeforeCalm{0};
    };
}
