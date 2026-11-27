module carrotRide.level;

import std;
import carrotRide.config;

namespace carrotRide
{
    void Level::Update(const float playerX)
    {
        while (nextX < playerX + config::level::lookAhead)
        {
            AddObstacle();
        }
        std::erase_if(obstacles, [&](const Obstacle& obstacle)
        {
            return obstacle.x + obstacle.width < playerX - config::player::startX;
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

        obstacles.push_back(Obstacle{.x = nextX, .y = top(random), .width = width, .height = height});
        nextX += width + gap(random);
    }
}
