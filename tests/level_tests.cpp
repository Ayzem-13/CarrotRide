#include <catch2/catch_all.hpp>

import std;
import carrotRide.config;
import carrotRide.generator;
import carrotRide.geometry;
import carrotRide.level;
import carrotRide.obstacle;
import carrotRide.missile;
import carrotRide.zapper;
import carrotRide.player;

using namespace carrotRide;

namespace
{
    constexpr auto timeStep = std::chrono::duration<float>{config::game::timeStep}.count();
    constexpr auto hardX = config::player::startX + config::generator::difficultyDistance;
    constexpr auto hardEndX = hardX + 15000.0f;

    Box RunnerAt(const float x)
    {
        return Box{.x = x, .y = config::player::floorY, .width = config::player::width, .height = config::player::height};
    }

    std::vector<Box> GetBoxes(const Level& level)
    {
        auto boxes = std::vector<Box>{};
        for (const auto& obstacle : level.GetObstacles())
        {
            boxes.push_back(obstacle->GetBounds());
        }
        return boxes;
    }

    template <typename Kind>
    std::vector<const Kind*> GetAll(const Level& level)
    {
        auto found = std::vector<const Kind*>{};
        for (const auto& obstacle : level.GetObstacles())
        {
            if (const auto* kind = dynamic_cast<const Kind*>(obstacle.get()))
            {
                found.push_back(kind);
            }
        }
        return found;
    }

    std::string GetDirection(const Zapper& zapper)
    {
        if (dynamic_cast<const RotatingZapper*>(&zapper) != nullptr)
        {
            return "rotating";
        }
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

    std::vector<const Zapper*> GetZappersBeside(const Level& level, const float playerX)
    {
        auto beside = std::vector<const Zapper*>{};
        for (const auto* zapper : GetAll<Zapper>(level))
        {
            const auto bounds = zapper->GetBounds();
            if (bounds.x < playerX + config::player::width && bounds.x + bounds.width > playerX)
            {
                beside.push_back(zapper);
            }
        }
        return beside;
    }

    bool SomeoneGetsThrough(const unsigned int seed, const float untilX)
    {
        constexpr auto stepsPerChoice = 20;
        auto level = Level{seed};
        auto players = std::vector<Player>{Player{}};
        while (!players.empty() && players.front().GetX() < untilX)
        {
            auto flights = std::vector<std::pair<Player, Jetpack>>{};
            for (const auto& player : players)
            {
                flights.emplace_back(player, Jetpack::OFF);
                flights.emplace_back(player, Jetpack::ON);
            }
            for (auto step = 0; step < stepsPerChoice && !flights.empty(); ++step)
            {
                for (auto& [player, jetpack] : flights)
                {
                    player.Update(timeStep, jetpack);
                }
                const auto playerX = flights.front().first.GetX();
                level.Update(timeStep, flights.front().first.GetBox());
                const auto beside = GetZappersBeside(level, playerX);
                std::erase_if(flights, [&](const auto& flight)
                {
                    return std::ranges::any_of(beside, [&](const auto* zapper)
                    {
                        return zapper->Touches(flight.first.GetBox());
                    });
                });
            }
            auto survivors = std::map<std::pair<int, int>, Player>{};
            for (const auto& [player, jetpack] : flights)
            {
                const auto group = std::pair{static_cast<int>(player.GetY() / 20.0f),
                                             static_cast<int>(std::round(player.GetVelocityY() / 250.0f))};
                survivors.try_emplace(group, player);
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
            level.Update(timeStep, RunnerAt(playerX));
            for (const auto* zapper : GetAll<Zapper>(level))
            {
                bars.try_emplace(zapper->GetBounds().x, zapper->GetBounds());
            }
        }
        auto result = std::vector<Box>{};
        for (const auto& [x, box] : bars)
        {
            result.push_back(box);
        }
        return result;
    }

    float BarsPerSecond(const std::vector<Box>& bars, const float fromX, const float toX)
    {
        auto player = Player{};
        auto seconds = 0.0f;
        while (player.GetX() < toX)
        {
            player.Update(timeStep, Jetpack::OFF);
            if (player.GetX() >= fromX)
            {
                seconds += timeStep;
            }
        }
        const auto count = std::ranges::count_if(bars, [&](const Box& bar)
        {
            return bar.x >= fromX && bar.x < toX;
        });
        return static_cast<float>(count) / seconds;
    }

    float MetresBeforeHit(const unsigned int seed, const float top, const float boxHeight)
    {
        auto level = Level{seed};
        auto runner = Player{};
        auto hit = false;
        while (!hit && runner.GetX() < 20000.0f)
        {
            runner.Update(timeStep, Jetpack::OFF);
            const auto box = Box{.x = runner.GetX(), .y = top, .width = config::player::width, .height = boxHeight};
            level.Update(timeStep, box);
            hit = std::ranges::any_of(level.GetObstacles(), [&](const auto& obstacle)
            {
                return obstacle->Touches(box);
            });
        }
        return (runner.GetX() - config::player::startX) / config::world::pixelsPerMeter;
    }

    bool Threatens(const Missile& missile, const float playerX)
    {
        const auto rocket = missile.GetBounds();
        return missile.GetState() != MissileState::WAITING && rocket.x + rocket.width > playerX;
    }
}

TEST_CASE("Obstacles", "[Level]")
{
    auto level = Level{42};
    for (auto playerX = config::player::startX; playerX < 50000.0f; playerX += 500.0f)
    {
        level.Update(timeStep, RunnerAt(playerX));
        for (const auto& box : GetBoxes(level))
        {
            REQUIRE(box.y > config::world::wallThickness);
            REQUIRE(box.y + box.height < config::world::height - config::world::wallThickness);
            REQUIRE(box.x > config::player::startX + config::player::width);
        }
    }
}

TEST_CASE("Jamais deux barres l'une au-dessus de l'autre", "[Level]")
{
    auto level = Level{42};
    for (auto playerX = config::player::startX; playerX < 50000.0f; playerX += 1000.0f)
    {
        level.Update(timeStep, RunnerAt(playerX));
        const auto zappers = GetAll<Zapper>(level);
        for (auto index = std::size_t{1}; index < zappers.size(); ++index)
        {
            const auto previous = zappers[index - 1]->GetBounds();
            REQUIRE(zappers[index]->GetBounds().x > previous.x + previous.width);
        }
    }
}

TEST_CASE("Quatre directions et des barres tournantes", "[Level]")
{
    auto level = Level{42};
    auto directions = std::set<std::string>{};
    for (auto playerX = config::player::startX; playerX < 50000.0f; playerX += 1000.0f)
    {
        level.Update(timeStep, RunnerAt(playerX));
        for (const auto* zapper : GetAll<Zapper>(level))
        {
            directions.insert(GetDirection(*zapper));
        }
    }
    REQUIRE(directions == std::set<std::string>{"horizontal", "vertical", "rising", "falling", "rotating"});
}

TEST_CASE("Barres tournantes seulement apres 200 m", "[Level]")
{
    constexpr auto firstRotatingX = config::player::startX + config::MetresToPixels(200.0f);
    for (const auto seed : {1u, 2u, 3u})
    {
        auto level = Level{seed};
        auto rotatesEarly = false;
        auto rotatesLate = false;
        for (auto playerX = config::player::startX; playerX < hardEndX; playerX += 1000.0f)
        {
            level.Update(timeStep, RunnerAt(playerX));
            for (const auto& obstacle : level.GetObstacles())
            {
                if (dynamic_cast<const RotatingZapper*>(obstacle.get()) != nullptr)
                {
                    const auto x = obstacle->GetBounds().x;
                    rotatesEarly = rotatesEarly || x < firstRotatingX;
                    rotatesLate = rotatesLate || x > hardX;
                }
            }
        }
        REQUIRE_FALSE(rotatesEarly);
        REQUIRE(rotatesLate);
    }
}

TEST_CASE("Jamais deux fois la meme direction", "[Level]")
{
    auto level = Level{42};
    for (auto playerX = config::player::startX; playerX < 50000.0f; playerX += 1000.0f)
    {
        level.Update(timeStep, RunnerAt(playerX));
        const auto zappers = GetAll<Zapper>(level);
        for (auto index = std::size_t{1}; index < zappers.size(); ++index)
        {
            REQUIRE(GetDirection(*zappers[index]) != GetDirection(*zappers[index - 1]));
        }
    }
}

TEST_CASE("Missiles seulement apres 100 m", "[Level]")
{
    for (auto seed = 1u; seed <= 20u; ++seed)
    {
        auto level = Level{seed};
        auto runner = Player{};
        auto activeEarly = false;
        auto activeLate = false;
        while (runner.GetX() < hardEndX)
        {
            runner.Update(timeStep, Jetpack::OFF);
            level.Update(timeStep, runner.GetBox());
            const auto metres = (runner.GetX() - config::player::startX) / config::world::pixelsPerMeter;
            for (const auto* missile : GetAll<Missile>(level))
            {
                if (missile->GetState() != MissileState::WAITING)
                {
                    activeEarly = activeEarly || metres < 100.0f;
                    activeLate = activeLate || runner.GetX() > hardX;
                }
            }
        }
        REQUIRE_FALSE(activeEarly);
        REQUIRE(activeLate);
    }
}

TEST_CASE("Le generateur s'arrete au bord de la derniere barre", "[Level]")
{
    for (auto seed = 1u; seed <= 20u; ++seed)
    {
        auto generator = Generator{seed};
        while (generator.GetEndX() < 60000.0f)
        {
            const auto obstacles = generator.Next();
            const auto bar = obstacles.back()->GetBounds();
            REQUIRE(generator.GetEndX() == bar.x + bar.width);
        }
    }
}

TEST_CASE("Aucune barre pendant un missile", "[Level]")
{
    for (auto seed = 1u; seed <= 20u; ++seed)
    {
        auto level = Level{seed};
        auto runner = Player{};
        auto threatenedSteps = 0;
        auto barBeside = false;
        while (runner.GetX() < hardEndX)
        {
            runner.Update(timeStep, Jetpack::OFF);
            level.Update(timeStep, runner.GetBox());
            const auto threatened = std::ranges::any_of(GetAll<Missile>(level), [&](const auto* missile)
            {
                return Threatens(*missile, runner.GetX());
            });
            if (threatened)
            {
                ++threatenedSteps;
                barBeside = barBeside || !GetZappersBeside(level, runner.GetX()).empty();
            }
        }
        REQUIRE(threatenedSteps > 0);
        REQUIRE_FALSE(barBeside);
    }
}

TEST_CASE("Missiles plus rares au debut qu'a la fin", "[Level]")
{
    constexpr auto distance = 200.0f * config::world::pixelsPerMeter;
    constexpr auto lateX = config::player::startX + 900.0f * config::world::pixelsPerMeter;
    auto early = 0;
    auto late = 0;
    for (auto seed = 1u; seed <= 100u; ++seed)
    {
        auto generator = Generator{seed};
        while (generator.GetEndX() < lateX + distance)
        {
            const auto calmX = generator.GetEndX();
            const auto obstacles = generator.Next();
            if (dynamic_cast<const Missile*>(obstacles.front().get()) != nullptr)
            {
                early += calmX < config::missile::fromX + distance ? 1 : 0;
                late += calmX >= lateX ? 1 : 0;
            }
        }
    }
    REQUIRE(static_cast<float>(late) > 0.7f * static_cast<float>(early));
}

TEST_CASE("Franchissable par un vrai joueur", "[Level]")
{
    for (const auto seed : {1u, 7u, 42u})
    {
        REQUIRE(SomeoneGetsThrough(seed, hardEndX));
    }
}

TEST_CASE("Difficulte", "[Level]")
{
    using namespace config::generator;
    REQUIRE(maxLength.At(1.0f) > maxLength.At(0.0f));
    REQUIRE(aimChance.At(1.0f) > aimChance.At(0.0f));
    REQUIRE(barPause.At(1.0f) < barPause.At(0.0f));
    REQUIRE(rotatingChance.At(1.0f) > rotatingChance.At(0.0f));
    REQUIRE(config::missile::chance.At(1.0f) > config::missile::chance.At(0.0f));

    constexpr auto seeds = 50u;
    auto gain = 0.0f;
    for (auto seed = 1u; seed <= seeds; ++seed)
    {
        const auto bars = GetBarsUntil(seed, hardEndX);
        gain += BarsPerSecond(bars, hardX, hardEndX) - BarsPerSecond(bars, config::player::startX, 15000.0f);
    }
    REQUIRE(gain / static_cast<float>(seeds) > 0.1f);
}

TEST_CASE("Pauses courtes et calmes", "[Level]")
{
    constexpr auto visibleAhead = static_cast<float>(config::window::width) - config::player::startX;
    for (const auto seed : {1u, 2u, 3u})
    {
        const auto bars = GetBarsUntil(seed, hardEndX);
        auto emptySeconds = std::vector<float>{};
        auto threeOnScreen = false;
        for (auto index = std::size_t{2}; index < bars.size(); ++index)
        {
            const auto empty = bars[index].x - (bars[index - 1].x + bars[index - 1].width) - config::player::width;
            if (bars[index - 1].x > hardX)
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
    constexpr auto fromX = hardX - 35000.0f;
    constexpr auto toX = hardEndX;
    for (const auto seed : {1u, 2u, 3u})
    {
        const auto bars = GetBarsUntil(seed, toX + 5000.0f);
        auto lastCalmX = fromX;
        auto longestWithoutCalm = 0.0f;
        for (auto index = std::size_t{1}; index < bars.size(); ++index)
        {
            const auto end = bars[index - 1].x + bars[index - 1].width;
            const auto emptySeconds = (bars[index].x - end - config::player::width) / RunSpeedAt(bars[index].x);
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
        const auto bars = GetBarsUntil(seed, hardEndX + 5000.0f);
        auto moments = 0;
        auto crowdedMoments = 0;
        for (auto playerX = hardX; playerX < hardEndX; playerX += 10.0f)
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
        REQUIRE(static_cast<float>(crowdedMoments) / static_cast<float>(moments) > 0.05f);
    }
}

TEST_CASE("Aucune hauteur fixe ne protege", "[Level]")
{
    constexpr auto band = 10.0f;
    constexpr auto seeds = 30u;
    for (auto bandTop = config::player::ceilingY; bandTop < config::player::floorY; bandTop += band)
    {
        auto metres = std::vector<float>{};
        for (auto seed = 1u; seed <= seeds; ++seed)
        {
            metres.push_back(MetresBeforeHit(seed, bandTop + band, config::player::height - band));
        }
        std::ranges::sort(metres);
        REQUIRE(metres[metres.size() / 2] < 60.0f);
    }
}

TEST_CASE("Sans fin", "[Level]")
{
    auto level = Level{42};
    level.Update(timeStep, RunnerAt(1000000.0f));
    REQUIRE(std::ranges::any_of(GetBoxes(level), [](const Box& box)
    {
        return box.x > 1000000.0f;
    }));
}

TEST_CASE("Obstacles depasses supprimes", "[Level]")
{
    auto level = Level{42};
    level.Update(timeStep, RunnerAt(10000.0f));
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
    first.Update(timeStep, RunnerAt(20000.0f));
    second.Update(timeStep, RunnerAt(20000.0f));
    other.Update(timeStep, RunnerAt(20000.0f));
    REQUIRE(GetBoxes(first) == GetBoxes(second));
    REQUIRE(GetBoxes(first) != GetBoxes(other));
}
