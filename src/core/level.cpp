module carrotRide.level;

import std;
import carrotRide.config;
import carrotRide.obstacle;

namespace carrotRide
{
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
        while (nextX < playerX + config::level::lookAhead)
        {
            AddObstacle();
        }
        std::erase_if(obstacles, [&](const auto& obstacle)
        {
            const auto bounds = obstacle->GetBounds();
            return bounds.x + bounds.width < playerX - config::player::startX;
        });
    }

    Level::Level(const unsigned int seed) : random{seed}
    {
    }

    void Level::AddObstacle()
    {
        const auto difficulty = std::min(nextX / config::level::difficultyDistance, 1.0f);
        const auto maxLength = std::lerp(config::level::startMaxLength, config::level::endMaxLength, difficulty);
        const auto minGap = std::lerp(config::level::startMinGap, config::level::endMinGap, difficulty);
        const auto maxGap = std::lerp(config::level::startMaxGap, config::level::endMaxGap, difficulty);

        constexpr auto directionCount = 4;
        auto turn = std::uniform_int_distribution{1, directionCount - 1};
        auto length = std::uniform_real_distribution{config::level::minLength, maxLength};
        auto gap = std::uniform_real_distribution{minGap, maxGap};

        const auto barLength = length(random);
        lastDirection = static_cast<Direction>((static_cast<int>(lastDirection) + turn(random)) % directionCount);
        const auto halfBar = GetHalfBar(lastDirection, barLength);
        const auto centeredBar = Zapper{Point{.x = -halfBar.x, .y = -halfBar.y}, halfBar, config::level::barThickness};
        const auto bounds = centeredBar.GetBounds();
        auto top = std::uniform_real_distribution{config::level::minY, config::level::maxY - bounds.height};

        const auto middle = Point{.x = nextX + bounds.width / 2.0f, .y = top(random) + bounds.height / 2.0f};
        const auto start = Point{.x = middle.x - halfBar.x, .y = middle.y - halfBar.y};
        const auto end = Point{.x = middle.x + halfBar.x, .y = middle.y + halfBar.y};
        obstacles.push_back(std::make_unique<Zapper>(start, end, config::level::barThickness));
        nextX += bounds.width + gap(random);
    }
}
