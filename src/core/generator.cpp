module carrotRide.generator;

import std;
import carrotRide.config;
import carrotRide.geometry;
import carrotRide.obstacle;
import carrotRide.zapper;
import carrotRide.player;

namespace carrotRide
{
    namespace
    {
        struct Ramp
        {
            float easy{};
            float hard{};

            float At(const float difficulty) const
            {
                return std::lerp(easy, hard, difficulty);
            }
        };

        constexpr float barThickness{30.0f};
        constexpr float wallMargin{10.0f};
        constexpr float minY{config::world::wallThickness + wallMargin};
        constexpr float maxY{config::world::height - config::world::wallThickness - wallMargin};
        constexpr float laneSlack{35.0f};
        constexpr float shiftSafetyFactor{1.2f};
        constexpr float minLength{100.0f};
        constexpr Ramp maxLength{.easy = 180.0f, .hard = 330.0f};
        constexpr Ramp aimChance{.easy = 0.7f, .hard = 1.0f};
        constexpr Ramp longestBurst{.easy = 2.0f, .hard = 5.0f};
        constexpr Ramp burstPause{.easy = 0.15f, .hard = 0.05f};
        constexpr Ramp rest{.easy = 0.7f, .hard = 0.5f};
        constexpr Ramp calm{.easy = 1.5f, .hard = 2.5f};
        constexpr int minBurstsBetweenCalms{3};
        constexpr int maxBurstsBetweenCalms{5};
        constexpr float rotatingFromX{10000.0f};
        constexpr Ramp rotatingChance{.easy = 0.0f, .hard = 0.25f};
        constexpr float maxRotatingLength{200.0f};
        constexpr float rotationSpeed{2.0f};
        constexpr float difficultyDistance{40000.0f};

        Point GetHalfBar(const Direction direction, const float length)
        {
            const auto half = length / 2.0f;
            const auto diagonal = half / std::sqrt(2.0f);
            switch (direction)
            {
                case Direction::HORIZONTAL:
                case Direction::ROTATING:
                    return Point{.x = half, .y = 0.0f};
                case Direction::VERTICAL:
                    return Point{.x = 0.0f, .y = half};
                case Direction::RISING:
                    return Point{.x = diagonal, .y = -diagonal};
                case Direction::FALLING:
                    return Point{.x = diagonal, .y = diagonal};
            }
            std::unreachable();
        }

        Box GetBarShape(const Direction direction, const float length)
        {
            const auto diagonal = length / std::sqrt(2.0f) + barThickness;
            switch (direction)
            {
                case Direction::HORIZONTAL:
                    return Box{.width = length + barThickness, .height = barThickness};
                case Direction::VERTICAL:
                    return Box{.width = barThickness, .height = length + barThickness};
                case Direction::RISING:
                case Direction::FALLING:
                    return Box{.width = diagonal, .height = diagonal};
                case Direction::ROTATING:
                    return Box{.width = length + barThickness, .height = length + barThickness};
            }
            std::unreachable();
        }

        float GetSeconds(const Pause pause, const float difficulty)
        {
            switch (pause)
            {
                case Pause::SHORT:
                    return burstPause.At(difficulty);
                case Pause::REST:
                    return rest.At(difficulty);
                case Pause::CALM:
                    return calm.At(difficulty);
            }
            std::unreachable();
        }
    }

    void Generator::FillUntil(const float x, std::vector<std::unique_ptr<Obstacle>>& obstacles)
    {
        while (endX < x)
        {
            AddObstacle(obstacles);
        }
    }

    Generator::Generator(const unsigned int seed) : random{seed}
    {
    }

    void Generator::AddObstacle(std::vector<std::unique_ptr<Obstacle>>& obstacles)
    {
        const auto difficulty = std::min(endX / difficultyDistance, 1.0f);
        const auto pause = NextPause(difficulty);
        const auto plan = PlanBar(pause, difficulty);
        auto length = std::uniform_real_distribution{minLength, plan.longest};

        const auto barLength = length(random);
        const auto shape = GetBarShape(plan.direction, barLength);
        const auto top = ChooseTop(shape.height, plan.chanceToAim);
        const auto newLaneY = ChooseLane(top, shape.height);

        const auto shiftTime = TimeToShift(std::abs(newLaneY - laneY)) * shiftSafetyFactor;
        const auto freeTime = shiftTime + GetSeconds(pause, difficulty);
        const auto farthestX = endX + freeTime * config::player::maxRunSpeed;
        const auto left = endX + config::player::size + freeTime * RunSpeedAt(farthestX);

        if (pause != Pause::CALM)
        {
            const auto route = Box{
                .x = endX,
                .y = std::min(laneY, newLaneY) - laneSlack,
                .width = left - endX,
                .height = std::abs(newLaneY - laneY) + config::player::size + 2.0f * laneSlack
            };
            AddFrame(route, plan.direction, difficulty, obstacles);
        }
        obstacles.push_back(MakeBar(plan.direction, barLength,
                                    Point{.x = left + shape.width / 2.0f, .y = top + shape.height / 2.0f}));
        lastDirection = plan.direction;
        laneY = newLaneY;
        endX = left + shape.width;
    }

    void Generator::AddFrame(const Box& route, const Direction nextDirection, const float difficulty,
                             std::vector<std::unique_ptr<Obstacle>>& obstacles)
    {
        auto length = std::uniform_real_distribution{minLength, maxLength.At(difficulty)};

        const auto direction = ChooseDirection(lastDirection, nextDirection);
        const auto barLength = length(random);
        const auto shape = GetBarShape(direction, barLength);
        const auto roomAbove = route.y - minY;
        const auto roomBelow = maxY - (route.y + route.height);
        const auto fitsAcross = shape.width + 2.0f * config::player::size <= route.width;
        const auto fitsBeside = shape.height <= std::max(roomAbove, roomBelow);
        if (fitsAcross && fitsBeside)
        {
            auto middleX = std::uniform_real_distribution{
                route.x + config::player::size + shape.width / 2.0f,
                route.x + route.width - config::player::size - shape.width / 2.0f
            };
            auto top = roomAbove > roomBelow
                           ? std::uniform_real_distribution{minY, route.y - shape.height}
                           : std::uniform_real_distribution{route.y + route.height, maxY - shape.height};
            const auto middle = Point{.x = middleX(random), .y = top(random) + shape.height / 2.0f};
            obstacles.push_back(MakeBar(direction, barLength, middle));
        }
    }

    std::unique_ptr<Obstacle> Generator::MakeBar(const Direction direction, const float length, const Point middle)
    {
        const auto halfBar = GetHalfBar(direction, length);
        const auto start = Point{.x = middle.x - halfBar.x, .y = middle.y - halfBar.y};
        const auto end = Point{.x = middle.x + halfBar.x, .y = middle.y + halfBar.y};
        if (direction == Direction::ROTATING)
        {
            auto clockwise = std::bernoulli_distribution{0.5};
            const auto angularSpeed = clockwise(random) ? rotationSpeed : -rotationSpeed;
            return std::make_unique<RotatingZapper>(start, end, barThickness, angularSpeed);
        }
        return std::make_unique<Zapper>(start, end, barThickness);
    }

    BarPlan Generator::PlanBar(const Pause pause, const float difficulty)
    {
        if (pause == Pause::CALM)
        {
            return BarPlan{
                .direction = ChooseDirection(lastDirection, lastDirection),
                .longest = maxLength.easy,
                .chanceToAim = 0.0f
            };
        }
        const auto canRotate = endX > rotatingFromX && lastDirection != Direction::ROTATING;
        auto rotates = std::bernoulli_distribution{canRotate ? rotatingChance.At(difficulty) : 0.0f};
        if (rotates(random))
        {
            return BarPlan{.direction = Direction::ROTATING, .longest = maxRotatingLength, .chanceToAim = 1.0f};
        }
        return BarPlan{
            .direction = ChooseDirection(lastDirection, lastDirection),
            .longest = maxLength.At(difficulty),
            .chanceToAim = aimChance.At(difficulty)
        };
    }

    Direction Generator::ChooseDirection(const Direction before, const Direction after)
    {
        auto anyDirection = std::uniform_int_distribution{
            static_cast<int>(Direction::HORIZONTAL), static_cast<int>(Direction::FALLING)
        };
        auto direction = before;
        while (direction == before || direction == after)
        {
            direction = static_cast<Direction>(anyDirection(random));
        }
        return direction;
    }

    float Generator::ChooseTop(const float height, const float chanceToAim)
    {
        auto aimed = std::bernoulli_distribution{chanceToAim};
        if (aimed(random))
        {
            auto coveringLane = std::uniform_real_distribution{
                std::max(minY, laneY - height),
                std::min(maxY - height, laneY + config::player::size)
            };
            return coveringLane(random);
        }
        constexpr auto middleY = (config::player::ceilingY + config::player::floorY) / 2.0f;
        return laneY > middleY ? minY : maxY - height;
    }

    float Generator::ChooseLane(const float top, const float height)
    {
        const auto above = top - config::player::size - laneSlack;
        const auto below = top + height + laneSlack;
        if (laneY <= above || laneY >= below)
        {
            return laneY;
        }
        const auto aboveFits = above >= config::player::ceilingY;
        const auto belowFits = below <= config::player::floorY;
        if (aboveFits && belowFits)
        {
            auto goesAbove = std::bernoulli_distribution{0.5};
            return goesAbove(random) ? above : below;
        }
        return aboveFits ? above : below;
    }

    Pause Generator::NextPause(const float difficulty)
    {
        if (barsLeftInBurst > 0)
        {
            --barsLeftInBurst;
            return Pause::SHORT;
        }
        auto burstSize = std::uniform_int_distribution{1, static_cast<int>(std::round(longestBurst.At(difficulty)))};
        barsLeftInBurst = burstSize(random) - 1;
        if (burstsLeftBeforeCalm > 0)
        {
            --burstsLeftBeforeCalm;
            return Pause::REST;
        }
        auto burstsBeforeCalm = std::uniform_int_distribution{minBurstsBetweenCalms, maxBurstsBetweenCalms};
        burstsLeftBeforeCalm = burstsBeforeCalm(random) - 1;
        return Pause::CALM;
    }
}
