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

        constexpr float calmStart{500.0f};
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

    Level::Level(const unsigned int seed) : random{seed}, endX{config::player::startX + calmStart}
    {
    }

    void Level::AddObstacle()
    {
        const auto difficulty = std::min(endX / difficultyDistance, 1.0f);

        constexpr auto directionCount = 4;
        auto turn = std::uniform_int_distribution{1, directionCount - 1};
        auto length = std::uniform_real_distribution{minLength, maxLength.At(difficulty)};

        lastDirection = static_cast<Direction>((static_cast<int>(lastDirection) + turn(random)) % directionCount);
        const auto halfBar = GetHalfBar(lastDirection, length(random));
        const auto shape = Zapper{Point{.x = -halfBar.x, .y = -halfBar.y}, halfBar, barThickness}.GetBounds();
        const auto top = ChooseTop(shape.height, difficulty);
        const auto newLaneY = ChooseLane(top, shape.height);

        const auto freeTime = TimeToShift(std::abs(newLaneY - laneY)) + NextPause(difficulty);
        const auto farthestX = endX + freeTime * config::player::maxRunSpeed;
        const auto left = endX + config::player::size + freeTime * RunSpeedAt(farthestX);

        const auto middle = Point{.x = left + shape.width / 2.0f, .y = top + shape.height / 2.0f};
        const auto start = Point{.x = middle.x - halfBar.x, .y = middle.y - halfBar.y};
        const auto end = Point{.x = middle.x + halfBar.x, .y = middle.y + halfBar.y};
        obstacles.push_back(std::make_unique<Zapper>(start, end, barThickness));
        laneY = newLaneY;
        endX = left + shape.width;
    }

    float Level::ChooseTop(const float height, const float difficulty)
    {
        auto aimed = std::bernoulli_distribution{aimChance.At(difficulty)};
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

    float Level::NextPause(const float difficulty)
    {
        if (barsLeftInBurst > 0)
        {
            --barsLeftInBurst;
            return burstPause.At(difficulty);
        }
        auto burstSize = std::uniform_int_distribution{1, static_cast<int>(std::round(longestBurst.At(difficulty)))};
        barsLeftInBurst = burstSize(random) - 1;
        return rest.At(difficulty);
    }
}
