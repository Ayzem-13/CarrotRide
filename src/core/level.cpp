module carrotRide.level;

import std;
import carrotRide.config;
import carrotRide.obstacle;

namespace carrotRide
{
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

        auto vertical = std::bernoulli_distribution{0.5};
        auto length = std::uniform_real_distribution{config::level::minLength, maxLength};
        auto gap = std::uniform_real_distribution{minGap, maxGap};

        const auto barLength = length(random);
        const auto isVertical = vertical(random);
        const auto width = isVertical ? config::level::barThickness : barLength;
        const auto height = isVertical ? barLength : config::level::barThickness;
        auto top = std::uniform_real_distribution{config::level::minY, config::level::maxY - height};

        const auto y = top(random);
        const auto middleX = nextX + width / 2.0f;
        const auto middleY = y + height / 2.0f;
        const auto start = isVertical ? Point{.x = middleX, .y = y} : Point{.x = nextX, .y = middleY};
        const auto end = isVertical ? Point{.x = middleX, .y = y + height} : Point{.x = nextX + width, .y = middleY};
        obstacles.push_back(std::make_unique<Zapper>(start, end, config::level::barThickness));
        nextX += width + gap(random);
    }
}
