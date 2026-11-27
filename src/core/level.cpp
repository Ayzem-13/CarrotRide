module carrotRide.level;

import std;
import carrotRide.config;
import carrotRide.obstacle;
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

        constexpr float lookAhead{2560.0f};
        constexpr float barThickness{30.0f};
        constexpr float wallMargin{10.0f};
        constexpr float minY{config::world::wallThickness + wallMargin};
        constexpr float maxY{config::world::height - config::world::wallThickness - wallMargin};
        constexpr float laneSlack{35.0f};
        constexpr float minLength{100.0f};
        constexpr Ramp maxLength{.easy = 180.0f, .hard = 330.0f};
        constexpr Ramp aimChance{.easy = 0.7f, .hard = 1.0f};
        constexpr Ramp longestBurst{.easy = 2.0f, .hard = 5.0f};
        constexpr Ramp burstPause{.easy = 0.15f, .hard = 0.05f};
        constexpr Ramp rest{.easy = 0.7f, .hard = 0.5f};
        constexpr Ramp calm{.easy = 1.5f, .hard = 2.5f};
        constexpr int minBurstsBetweenCalms{3};
        constexpr int maxBurstsBetweenCalms{5};
        constexpr int maxFrames{2};
        constexpr Ramp frameChance{.easy = 0.0f, .hard = 0.3f};
        constexpr float difficultyDistance{40000.0f};
    }

    Point GetHalfBar(const Direction direction, const float length)
    {
        const auto half = length / 2.0f;
        const auto diagonal = half / std::sqrt(2.0f);
        switch (direction)
        {
            case Direction::HORIZONTAL:
                return Point{.x = half, .y = 0.0f};
            case Direction::VERTICAL:
                return Point{.x = 0.0f, .y = half};
            case Direction::RISING:
                return Point{.x = diagonal, .y = -diagonal};
            case Direction::FALLING:
                return Point{.x = diagonal, .y = diagonal};
        }
    }

    std::unique_ptr<Obstacle> MakeBar(const Direction direction, const float length, const Point middle)
    {
        const auto halfBar = GetHalfBar(direction, length);
        return std::make_unique<Zapper>(Point{.x = middle.x - halfBar.x, .y = middle.y - halfBar.y},
                                        Point{.x = middle.x + halfBar.x, .y = middle.y + halfBar.y}, barThickness);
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
    }

    void Level::Update(const float playerX)
    {
        while (endX < playerX + lookAhead)
        {
            AddObstacle();
        }
        std::erase_if(obstacles, [&](const auto& obstacle)
        {
            const auto bounds = obstacle->GetBounds();
            return bounds.x + bounds.width < playerX - config::player::startX;
        });
    }

    Level::Level(const unsigned int seed) : random{seed}, endX{config::player::startX}
    {
    }

    void Level::AddObstacle()
    {
        const auto difficulty = std::min(endX / difficultyDistance, 1.0f);
        const auto pause = NextPause(difficulty);
        const auto warmUp = pause == Pause::CALM;
        auto length = std::uniform_real_distribution{minLength, warmUp ? maxLength.easy : maxLength.At(difficulty)};

        const auto direction = ChooseDirection(lastDirection, lastDirection);
        const auto barLength = length(random);
        const auto shape = MakeBar(direction, barLength, Point{})->GetBounds();
        const auto top = ChooseTop(shape.height, warmUp ? 0.0f : aimChance.At(difficulty));
        const auto newLaneY = ChooseLane(top, shape.height);

        const auto freeTime = TimeToShift(std::abs(newLaneY - laneY)) + GetSeconds(pause, difficulty);
        const auto farthestX = endX + freeTime * config::player::maxRunSpeed;
        const auto left = endX + config::player::size + freeTime * RunSpeedAt(farthestX);

        if (pause == Pause::SHORT)
        {
            const auto route = Box{
                .x = endX,
                .y = std::min(laneY, newLaneY) - laneSlack,
                .width = left - endX,
                .height = std::abs(newLaneY - laneY) + config::player::size + 2.0f * laneSlack
            };
            AddFrame(route, direction, difficulty);
        }
        obstacles.push_back(MakeBar(direction, barLength,
                                    Point{.x = left + shape.width / 2.0f, .y = top + shape.height / 2.0f}));
        lastDirection = direction;
        laneY = newLaneY;
        endX = left + shape.width;
    }

    void Level::AddFrame(const Box& route, const Direction nextDirection, const float difficulty)
    {
        auto frameCount = std::binomial_distribution{maxFrames, frameChance.At(difficulty)};
        auto length = std::uniform_real_distribution{minLength, maxLength.At(difficulty)};

        const auto count = frameCount(random);
        const auto roomAbove = route.y - minY;
        const auto roomBelow = maxY - (route.y + route.height);
        auto previous = lastDirection;
        for (auto slot = 0; slot < count; ++slot)
        {
            const auto slotWidth = route.width / static_cast<float>(count);
            const auto direction = ChooseDirection(previous, nextDirection);
            const auto barLength = length(random);
            const auto shape = MakeBar(direction, barLength, Point{})->GetBounds();
            const auto fitsAcross = shape.width + 2.0f * config::player::size <= slotWidth;
            const auto fitsBeside = shape.height <= std::max(roomAbove, roomBelow);
            if (fitsAcross && fitsBeside)
            {
                auto top = roomAbove > roomBelow
                               ? std::uniform_real_distribution{minY, route.y - shape.height}
                               : std::uniform_real_distribution{route.y + route.height, maxY - shape.height};
                const auto middle = Point{
                    .x = route.x + (static_cast<float>(slot) + 0.5f) * slotWidth,
                    .y = top(random) + shape.height / 2.0f
                };
                obstacles.push_back(MakeBar(direction, barLength, middle));
                previous = direction;
            }
        }
    }

    Direction Level::ChooseDirection(const Direction before, const Direction after)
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

    float Level::ChooseTop(const float height, const float chanceToAim)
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

    float Level::ChooseLane(const float top, const float height)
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

    Pause Level::NextPause(const float difficulty)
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
