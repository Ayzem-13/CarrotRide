#include <catch2/catch_all.hpp>

import std;
import carrotRide.config;
import carrotRide.level;
import carrotRide.obstacle;
import carrotRide.player;

using namespace carrotRide;

namespace
{
    constexpr auto timeStep = std::chrono::duration<float>{config::game::timeStep}.count();

    std::vector<Box> GetBoxes(const Level& level)
    {
        auto boxes = std::vector<Box>{};
        for (const auto& obstacle : level.GetObstacles())
        {
            boxes.push_back(obstacle->GetBounds());
        }
        return boxes;
    }

    std::string GetDirection(const Obstacle& obstacle)
    {
        const auto& zapper = dynamic_cast<const Zapper&>(obstacle);
        const auto width = zapper.GetEnd().x - zapper.GetStart().x;
        const auto height = zapper.GetEnd().y - zapper.GetStart().y;
        if (height == 0.0f)
        {
            return "horizontal";
        }
        if (width == 0.0f)
        {
            return "vertical";
        }
        if (width == Catch::Approx(-height).margin(0.1f))
        {
            return "rising";
        }
        if (width == Catch::Approx(height).margin(0.1f))
        {
            return "falling";
        }
        return "other";
    }

    constexpr auto stepsPerChoice = 20;

    std::vector<const Obstacle*> GetObstaclesAhead(const Level& level, const float playerX)
    {
        const auto reach = config::player::size + stepsPerChoice * timeStep * config::player::maxRunSpeed;
        auto ahead = std::vector<const Obstacle*>{};
        for (const auto& obstacle : level.GetObstacles())
        {
            const auto bounds = obstacle->GetBounds();
            if (bounds.x < playerX + reach && bounds.x + bounds.width > playerX)
            {
                ahead.push_back(obstacle.get());
            }
        }
        return ahead;
    }

    bool Flies(Player& player, const Jetpack jetpack, const std::vector<const Obstacle*>& obstacles)
    {
        for (auto step = 0; step < stepsPerChoice; ++step)
        {
            player.Update(timeStep, jetpack);
            const auto touches = std::ranges::any_of(obstacles, [&](const auto* obstacle)
            {
                return player.Touches(*obstacle);
            });
            if (touches)
            {
                return false;
            }
        }
        return true;
    }

    bool SomeoneGetsThrough(const unsigned int seed, const float untilX)
    {
        auto level = Level{seed};
        auto players = std::vector<Player>{Player{}};
        while (!players.empty() && players.front().GetX() < untilX)
        {
            level.Update(players.front().GetX());
            const auto ahead = GetObstaclesAhead(level, players.front().GetX());
            auto survivors = std::map<std::pair<int, int>, Player>{};
            for (const auto& player : players)
            {
                for (const auto jetpack : {Jetpack::OFF, Jetpack::ON})
                {
                    auto next = player;
                    if (Flies(next, jetpack, ahead))
                    {
                        const auto group = std::pair{static_cast<int>(next.GetY() / 20.0f),
                                                     static_cast<int>(std::round(next.GetVelocityY() / 250.0f))};
                        survivors.try_emplace(group, next);
                    }
                }
            }
            players.clear();
            for (const auto& [group, player] : survivors)
            {
                players.push_back(player);
            }
        }
        return !players.empty();
    }

    std::vector<Box> GetBarsUntil(const unsigned int seed, const float untilX)
    {
        auto level = Level{seed};
        auto bars = std::map<float, Box>{};
        for (auto playerX = config::player::startX; playerX < untilX; playerX += 1000.0f)
        {
            level.Update(playerX);
            for (const auto& box : GetBoxes(level))
            {
                bars.try_emplace(box.x, box);
            }
        }
        auto result = std::vector<Box>{};
        for (const auto& [x, box] : bars)
        {
            result.push_back(box);
        }
        return result;
    }

    float BarsPerSecond(const unsigned int seed, const float fromX, const float toX)
    {
        auto level = Level{seed};
        auto player = Player{};
        auto bars = std::set<float>{};
        auto seconds = 0.0f;
        while (player.GetX() < toX)
        {
            player.Update(timeStep, Jetpack::OFF);
            level.Update(player.GetX());
            if (player.GetX() >= fromX)
            {
                seconds += timeStep;
            }
            for (const auto& box : GetBoxes(level))
            {
                if (box.x >= fromX && box.x < toX)
                {
                    bars.insert(box.x);
                }
            }
        }
        return static_cast<float>(bars.size()) / seconds;
    }
}

TEST_CASE("Obstacles", "[Level]")
{
    auto level = Level{42};
    for (auto playerX = config::player::startX; playerX < 50000.0f; playerX += 500.0f)
    {
        level.Update(playerX);
        for (const auto& box : GetBoxes(level))
        {
            REQUIRE(box.y > config::world::wallThickness);
            REQUIRE(box.y + box.height < config::world::height - config::world::wallThickness);
            REQUIRE(box.x > config::player::startX + config::player::size);
        }
    }
}

TEST_CASE("Jamais deux barres l'une au-dessus de l'autre", "[Level]")
{
    auto level = Level{42};
    for (auto playerX = config::player::startX; playerX < 50000.0f; playerX += 1000.0f)
    {
        level.Update(playerX);
        const auto boxes = GetBoxes(level);
        for (auto index = std::size_t{1}; index < boxes.size(); ++index)
        {
            REQUIRE(boxes[index].x > boxes[index - 1].x + boxes[index - 1].width);
        }
    }
}

TEST_CASE("Quatre directions", "[Level]")
{
    auto level = Level{42};
    auto directions = std::set<std::string>{};
    for (auto playerX = config::player::startX; playerX < 50000.0f; playerX += 1000.0f)
    {
        level.Update(playerX);
        for (const auto& obstacle : level.GetObstacles())
        {
            directions.insert(GetDirection(*obstacle));
        }
    }
    REQUIRE(directions == std::set<std::string>{"horizontal", "vertical", "rising", "falling"});
}

TEST_CASE("Jamais deux fois la meme direction", "[Level]")
{
    auto level = Level{42};
    for (auto playerX = config::player::startX; playerX < 50000.0f; playerX += 1000.0f)
    {
        level.Update(playerX);
        const auto& obstacles = level.GetObstacles();
        for (auto index = std::size_t{1}; index < obstacles.size(); ++index)
        {
            REQUIRE(GetDirection(*obstacles[index]) != GetDirection(*obstacles[index - 1]));
        }
    }
}

TEST_CASE("Franchissable par un vrai joueur", "[Level]")
{
    for (const auto seed : {1u, 7u, 42u})
    {
        REQUIRE(SomeoneGetsThrough(seed, 50000.0f));
    }
}

TEST_CASE("Difficulte", "[Level]")
{
    for (const auto seed : {1u, 2u, 3u})
    {
        REQUIRE(BarsPerSecond(seed, 45000.0f, 60000.0f) > BarsPerSecond(seed, config::player::startX, 15000.0f));
    }
}

TEST_CASE("Rafales et pauses", "[Level]")
{
    constexpr auto visibleAhead = static_cast<float>(config::window::width) - config::player::startX;
    for (const auto seed : {1u, 2u, 3u})
    {
        const auto bars = GetBarsUntil(seed, 60000.0f);
        auto emptySeconds = std::vector<float>{};
        auto threeOnScreen = false;
        for (auto index = std::size_t{2}; index < bars.size(); ++index)
        {
            const auto empty = bars[index].x - (bars[index - 1].x + bars[index - 1].width) - config::player::size;
            if (bars[index - 1].x > 45000.0f)
            {
                emptySeconds.push_back(empty / config::player::maxRunSpeed);
            }
            threeOnScreen = threeOnScreen || bars[index].x < bars[index - 2].x + bars[index - 2].width + visibleAhead;
        }
        REQUIRE(std::ranges::min(emptySeconds) < 0.6f);
        REQUIRE(std::ranges::max(emptySeconds) > 1.1f);
        REQUIRE(threeOnScreen);
    }
}

TEST_CASE("Calmes reguliers jusqu'a la fin", "[Level]")
{
    constexpr auto fromX = 30000.0f;
    constexpr auto toX = 65000.0f;
    for (const auto seed : {1u, 2u, 3u})
    {
        const auto bars = GetBarsUntil(seed, toX + 5000.0f);
        auto lastCalmX = fromX;
        auto longestWithoutCalm = 0.0f;
        for (auto index = std::size_t{1}; index < bars.size(); ++index)
        {
            const auto end = bars[index - 1].x + bars[index - 1].width;
            const auto emptySeconds = (bars[index].x - end - config::player::size) / RunSpeedAt(bars[index].x);
            if (end > fromX && end < toX && emptySeconds > 2.0f)
            {
                longestWithoutCalm = std::max(longestWithoutCalm, (end - lastCalmX) / RunSpeedAt(end));
                lastCalmX = end;
            }
        }
        longestWithoutCalm = std::max(longestWithoutCalm, (toX - lastCalmX) / config::player::maxRunSpeed);
        REQUIRE(longestWithoutCalm < 30.0f);
    }
}

TEST_CASE("Souvent trois barres a l'ecran a la fin", "[Level]")
{
    constexpr auto visibleAhead = static_cast<float>(config::window::width) - config::player::startX;
    for (const auto seed : {1u, 2u, 3u})
    {
        const auto bars = GetBarsUntil(seed, 90000.0f);
        auto moments = 0;
        auto crowdedMoments = 0;
        for (auto playerX = 45000.0f; playerX < 85000.0f; playerX += 10.0f)
        {
            const auto inView = std::ranges::count_if(bars, [&](const Box& bar)
            {
                return bar.x + bar.width > playerX && bar.x < playerX + visibleAhead;
            });
            ++moments;
            if (inView >= 3)
            {
                ++crowdedMoments;
            }
        }
        REQUIRE(static_cast<float>(crowdedMoments) / static_cast<float>(moments) > 0.1f);
    }
}

TEST_CASE("Sans fin", "[Level]")
{
    auto level = Level{42};
    level.Update(1000000.0f);
    REQUIRE(std::ranges::any_of(GetBoxes(level), [](const Box& box)
    {
        return box.x > 1000000.0f;
    }));
}

TEST_CASE("Obstacles depasses supprimes", "[Level]")
{
    auto level = Level{42};
    level.Update(10000.0f);
    REQUIRE(std::ranges::all_of(GetBoxes(level), [](const Box& box)
    {
        return box.x + box.width >= 10000.0f - config::player::startX;
    }));
}

TEST_CASE("Graine", "[Level]")
{
    auto first = Level{7};
    auto second = Level{7};
    auto other = Level{8};
    first.Update(20000.0f);
    second.Update(20000.0f);
    other.Update(20000.0f);
    REQUIRE(GetBoxes(first) == GetBoxes(second));
    REQUIRE(GetBoxes(first) != GetBoxes(other));
}
