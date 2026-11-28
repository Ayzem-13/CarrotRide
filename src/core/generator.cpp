module carrotRide.generator;

import std;
import carrotRide.config;
import carrotRide.geometry;
import carrotRide.obstacle;
import carrotRide.missile;
import carrotRide.zapper;
import carrotRide.player;

namespace carrotRide
{
    using namespace config::generator;

    namespace
    {
        Point GetHalfBar(const Point direction, const float length)
        {
            const auto scale = length / 2.0f / std::hypot(direction.x, direction.y);
            return Point{.x = direction.x * scale, .y = direction.y * scale};
        }

        Box MeasureBar(const Point half, const bool rotates)
        {
            const auto start = Point{.x = -half.x, .y = -half.y};
            return rotates
                       ? RotatingZapper{start, half, barThickness, rotationSpeed}.GetBounds()
                       : Zapper{start, half, barThickness}.GetBounds();
        }

        float MissileSeconds()
        {
            const auto flightSeconds = (config::missile::warningAhead + config::missile::width / 2.0f)
                                       / (config::missile::speed + config::player::runSpeed);
            const auto returnSeconds = TimeToShift(config::missile::height + config::player::size) * shiftSafetyFactor;
            return config::missile::warningTime + config::missile::lockTime + flightSeconds + returnSeconds;
        }
    }

    std::vector<std::unique_ptr<Obstacle>> Generator::Next()
    {
        const auto difficulty = std::min(endX / difficultyDistance, 1.0f);
        auto obstacles = std::vector<std::unique_ptr<Obstacle>>{};
        auto pause = NextPause(difficulty);
        if (pause.calm && ChooseMissile(difficulty))
        {
            obstacles.push_back(std::make_unique<Missile>(endX));
            pause.seconds = std::max(pause.seconds, MissileSeconds());
        }
        const auto [longest, aimed] = ChooseBar(pause.calm, difficulty);
        const auto previousIndex = directionIndex;
        directionIndex = PickDirection(previousIndex, previousIndex);
        const auto length = std::uniform_real_distribution{minLength, longest}(random);
        const auto half = GetHalfBar(directions[directionIndex], length);
        const auto shape = MeasureBar(half, rotating);
        const auto fromY = routeY;
        const auto corner = PlaceBarAndShiftRoute(shape, aimed, pause.seconds);

        if (!pause.calm)
        {
            const auto passage = Box{.x = endX, .y = std::min(fromY, routeY) - laneSlack, .width = corner.x - endX,
                                     .height = std::abs(routeY - fromY) + config::player::size + 2.0f * laneSlack};
            const auto frameDirection = directions[PickDirection(previousIndex, directionIndex)];
            if (auto frame = MakeFrame(frameDirection, passage, difficulty); frame != nullptr)
            {
                obstacles.push_back(std::move(frame));
            }
        }
        const auto middle = Point{.x = corner.x + shape.width / 2.0f, .y = corner.y + shape.height / 2.0f};
        obstacles.push_back(MakeBar(half, middle, rotating));
        const auto bar = obstacles.back()->GetBounds();
        endX = bar.x + bar.width;
        return obstacles;
    }

    Generator::Generator(const unsigned int seed) : random{seed}
    {
    }

    Pause Generator::NextPause(const float difficulty)
    {
        if (barsLeftInBurst > 0)
        {
            --barsLeftInBurst;
            return Pause{.seconds = burstPause.At(difficulty)};
        }
        const auto longest = static_cast<int>(std::round(longestBurst.At(difficulty)));
        barsLeftInBurst = std::uniform_int_distribution{1, longest}(random) - 1;
        if (burstsLeftBeforeCalm > 0)
        {
            --burstsLeftBeforeCalm;
            return Pause{.seconds = restPause.At(difficulty)};
        }
        burstsLeftBeforeCalm = std::uniform_int_distribution{minBurstsBetweenCalms, maxBurstsBetweenCalms}(random) - 1;
        return Pause{.seconds = calmPause.At(difficulty), .calm = true};
    }

    bool Generator::ChooseMissile(const float difficulty)
    {
        return endX >= config::missile::fromX
               && std::bernoulli_distribution{config::missile::chance.At(difficulty)}(random);
    }

    std::pair<float, bool> Generator::ChooseBar(const bool warmUp, const float difficulty)
    {
        if (warmUp)
        {
            rotating = false;
            return {maxLength.easy, false};
        }
        const auto canRotate = !rotating && endX > rotatingFromX;
        rotating = false;
        if (canRotate)
        {
            rotating = std::bernoulli_distribution{rotatingChance.At(difficulty)}(random);
        }
        if (rotating)
        {
            return {maxRotatingLength, true};
        }
        return {maxLength.At(difficulty), std::bernoulli_distribution{aimChance.At(difficulty)}(random)};
    }

    std::size_t Generator::PickDirection(const std::size_t avoided, const std::size_t alsoAvoided)
    {
        auto allowed = std::array<std::size_t, directions.size()>{};
        auto count = std::size_t{0};
        for (auto index = std::size_t{0}; index < directions.size(); ++index)
        {
            if (index != avoided && index != alsoAvoided)
            {
                allowed[count] = index;
                ++count;
            }
        }
        return allowed[std::uniform_int_distribution<std::size_t>{0, count - 1}(random)];
    }

    Point Generator::PlaceBarAndShiftRoute(const Box& shape, const bool aimed, const float pauseSeconds)
    {
        constexpr auto middleY = (config::player::ceilingY + config::player::floorY) / 2.0f;
        auto top = routeY > middleY ? minY : maxY - shape.height;
        if (aimed)
        {
            top = std::uniform_real_distribution{std::max(minY, routeY - shape.height),
                                                 std::min(maxY - shape.height, routeY + config::player::size)}(random);
        }
        const auto fromY = routeY;
        const auto above = top - config::player::size - laneSlack;
        const auto below = top + shape.height + laneSlack;
        if (routeY > above && routeY < below)
        {
            const auto aboveFits = above >= config::player::ceilingY;
            const auto belowFits = below <= config::player::floorY;
            routeY = aboveFits ? above : below;
            if (aboveFits && belowFits)
            {
                routeY = std::bernoulli_distribution{0.5}(random) ? above : below;
            }
        }
        const auto freeTime = TimeToShift(std::abs(routeY - fromY)) * shiftSafetyFactor + pauseSeconds;
        const auto farthestX = endX + freeTime * config::player::maxRunSpeed;
        return Point{.x = endX + config::player::size + freeTime * RunSpeedAt(farthestX), .y = top};
    }

    std::unique_ptr<Obstacle> Generator::MakeFrame(const Point frameDirection, const Box& passage,
                                                   const float difficulty)
    {
        const auto length = std::uniform_real_distribution{minLength, maxLength.At(difficulty)}(random);
        const auto half = GetHalfBar(frameDirection, length);
        const auto shape = MeasureBar(half, false);
        const auto roomAbove = passage.y - minY;
        const auto roomBelow = maxY - (passage.y + passage.height);
        const auto spareWidth = passage.width - shape.width - 2.0f * config::player::size;
        const auto spareHeight = std::max(roomAbove, roomBelow) - shape.height;
        if (spareWidth < 0.0f || spareHeight < 0.0f)
        {
            return nullptr;
        }
        const auto left = passage.x + config::player::size + std::uniform_real_distribution{0.0f, spareWidth}(random);
        const auto top = (roomAbove > roomBelow ? minY : passage.y + passage.height)
                         + std::uniform_real_distribution{0.0f, spareHeight}(random);
        return MakeBar(half, Point{.x = left + shape.width / 2.0f, .y = top + shape.height / 2.0f}, false);
    }

    std::unique_ptr<Obstacle> Generator::MakeBar(const Point half, const Point middle, const bool rotates)
    {
        const auto start = Point{.x = middle.x - half.x, .y = middle.y - half.y};
        const auto end = Point{.x = middle.x + half.x, .y = middle.y + half.y};
        if (rotates)
        {
            const auto clockwise = std::bernoulli_distribution{0.5}(random);
            return std::make_unique<RotatingZapper>(start, end, barThickness,
                                                    clockwise ? rotationSpeed : -rotationSpeed);
        }
        return std::make_unique<Zapper>(start, end, barThickness);
    }
}
