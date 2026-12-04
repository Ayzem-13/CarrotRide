#include <catch2/catch_all.hpp>

import std;
import carrotRide.column;
import carrotRide.course;
import carrotRide.game;
import carrotRide.generator;
import carrotRide.glowstick;
import carrotRide.geometry;
import carrotRide.item;
import carrotRide.level;
import carrotRide.live;
import carrotRide.obstacle;
import carrotRide.missile;
import carrotRide.prop;
import carrotRide.sprite;
import carrotRide.theme;
import carrotRide.zapper;
import carrotRide.player;

using namespace carrotRide;

namespace
{
    constexpr auto timeStep = std::chrono::duration<float>{Game::timeStep}.count();
    constexpr auto hardX = Player::startX + Generator::difficultyDistance;
    constexpr auto hardEndX = hardX + 15000.0f;

    Box RunnerAt(const float x)
    {
        return Box{.x = x, .y = Player::floorY, .width = Player::width, .height = Player::height};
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
    std::vector<const Kind*> GetAll(const std::vector<std::unique_ptr<Obstacle>>& obstacles)
    {
        auto found = std::vector<const Kind*>{};
        for (const auto& obstacle : obstacles)
        {
            if (const auto* kind = dynamic_cast<const Kind*>(obstacle.get()))
            {
                found.push_back(kind);
            }
        }
        return found;
    }

    template <typename Kind>
    std::vector<const Kind*> GetAll(const Level& level)
    {
        return GetAll<Kind>(level.GetObstacles());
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

    std::vector<const Obstacle*> GetBlockersBeside(const Level& level, const float playerX)
    {
        auto beside = std::vector<const Obstacle*>{};
        for (const auto& obstacle : level.GetObstacles())
        {
            const auto bounds = obstacle->GetBounds();
            const auto isMissile = dynamic_cast<const Missile*>(obstacle.get()) != nullptr;
            const auto deadly = obstacle->GetEffect() == Effect::CRASH;
            if (deadly && !isMissile && bounds.x < playerX + Player::width && bounds.x + bounds.width > playerX)
            {
                beside.push_back(obstacle.get());
            }
        }
        return beside;
    }

    bool SomeoneGetsThrough(const unsigned int seed, const float untilX, const Course course = Course::HIPPODROME)
    {
        constexpr auto stepsPerChoice = 20;
        auto level = Level{seed, course};
        auto players = std::vector<Player>{Player{ThemeOf(course).heroine, ThemeOf(course).gravity}};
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
                const auto beside = GetBlockersBeside(level, playerX);
                std::erase_if(flights, [&](const auto& flight)
                {
                    return std::ranges::any_of(beside, [&](const auto* obstacle)
                    {
                        return obstacle->Touches(flight.first.GetBox());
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
        for (auto playerX = Player::startX; playerX < untilX; playerX += 1000.0f)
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

    std::vector<Box> GetObstaclesUntil(const unsigned int seed, const float untilX)
    {
        auto generator = Generator{seed};
        auto obstacles = std::vector<Box>{};
        while (generator.GetEndX() < untilX)
        {
            for (const auto& obstacle : generator.Next())
            {
                obstacles.push_back(obstacle->GetBounds());
            }
        }
        return obstacles;
    }

    std::vector<std::unique_ptr<Obstacle>> GenerateUntil(const unsigned int seed, const float untilX,
                                                         const Course course = Course::HIPPODROME)
    {
        auto generator = Generator{seed, course};
        auto obstacles = std::vector<std::unique_ptr<Obstacle>>{};
        while (generator.GetEndX() < untilX)
        {
            for (auto& obstacle : generator.Next())
            {
                obstacles.push_back(std::move(obstacle));
            }
        }
        return obstacles;
    }

    float PerSecond(const std::vector<Box>& boxes, const float fromX, const float toX)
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
        const auto count = std::ranges::count_if(boxes, [&](const Box& box)
        {
            return box.x >= fromX && box.x < toX;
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
            const auto box = Box{.x = runner.GetX(), .y = top, .width = Player::width, .height = boxHeight};
            level.Update(timeStep, box);
            hit = std::ranges::any_of(level.GetObstacles(), [&](const auto& obstacle)
            {
                return obstacle->GetEffect() == Effect::CRASH && obstacle->Touches(box);
            });
        }
        return (runner.GetX() - Player::startX) / world::pixelsPerMeter;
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
    for (auto playerX = Player::startX; playerX < 50000.0f; playerX += 500.0f)
    {
        level.Update(timeStep, RunnerAt(playerX));
        for (const auto& box : GetBoxes(level))
        {
            REQUIRE(box.y >= world::wallThickness);
            REQUIRE(box.y + box.height <= world::height - world::wallThickness);
            REQUIRE(box.x > Player::startX + Player::width);
        }
    }
}

TEST_CASE("Jamais deux barres l'une au-dessus de l'autre", "[Level]")
{
    auto level = Level{42};
    for (auto playerX = Player::startX; playerX < 50000.0f; playerX += 1000.0f)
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
    for (auto playerX = Player::startX; playerX < 50000.0f; playerX += 1000.0f)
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
    constexpr auto firstRotatingX = Player::startX + world::MetresToPixels(200.0f);
    for (const auto seed : {1u, 2u, 3u})
    {
        auto level = Level{seed};
        auto rotatesEarly = false;
        auto rotatesLate = false;
        for (auto playerX = Player::startX; playerX < hardEndX; playerX += 1000.0f)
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
    for (auto playerX = Player::startX; playerX < 50000.0f; playerX += 1000.0f)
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
            const auto metres = (runner.GetX() - Player::startX) / world::pixelsPerMeter;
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

TEST_CASE("La nuit tombe progressivement a partir de 500 m", "[Level]")
{
    const auto& hippodrome = ThemeOf(Course::HIPPODROME);
    constexpr auto nightfallX = Player::startX + world::MetresToPixels(500.0f);
    REQUIRE(hippodrome.sceneryChanges == std::vector{nightfallX});
    REQUIRE(hippodrome.SceneryAt(Player::startX) == 0.0f);
    REQUIRE(hippodrome.SceneryAt(nightfallX) == 0.0f);
    REQUIRE(hippodrome.SceneryAt(hardEndX) == 1.0f);

    auto previous = 0.0f;
    auto dusk = false;
    for (auto x = nightfallX; x < hardEndX; x += 10.0f)
    {
        const auto nightfall = hippodrome.SceneryAt(x);
        REQUIRE(nightfall >= previous);
        REQUIRE(nightfall - previous < 0.01f);
        dusk = dusk || (nightfall > 0.4f && nightfall < 0.6f);
        previous = nightfall;
    }
    REQUIRE(dusk);
}

TEST_CASE("En orbite, le decor change deux fois : coucher de soleil puis nuit sur la Terre", "[Level]")
{
    const auto& orbit = ThemeOf(Course::ORBIT);
    REQUIRE(orbit.sceneryChanges.size() == 2);
    REQUIRE(orbit.sceneryChanges.front() < orbit.sceneryChanges.back());
    REQUIRE(orbit.SceneryAt(Player::startX) == 0.0f);
    REQUIRE(orbit.SceneryAt(orbit.sceneryChanges.back()) == 1.0f);
    REQUIRE(orbit.SceneryAt(hardEndX) == 2.0f);
}

TEST_CASE("Obstacles du decor seulement la nuit", "[Level]")
{
    for (auto seed = 1u; seed <= 20u; ++seed)
    {
        const auto obstacles = GenerateUntil(seed, hardEndX);
        const auto props = GetAll<Prop>(obstacles);
        REQUIRE_FALSE(props.empty());
        for (const auto* prop : props)
        {
            REQUIRE(prop->GetBounds().x >= ThemeOf(Course::HIPPODROME).sceneryChanges.front());
        }
    }
}

TEST_CASE("Obstacles du decor poses sur la piste ou accroches au plafond", "[Level]")
{
    constexpr auto trackY = world::height - world::wallThickness;
    auto standing = false;
    auto hanging = false;
    for (auto seed = 1u; seed <= 20u; ++seed)
    {
        const auto obstacles = GenerateUntil(seed, hardEndX);
        for (const auto* prop : GetAll<Prop>(obstacles))
        {
            const auto bounds = prop->GetBounds();
            const auto onTrack = bounds.y + bounds.height == trackY;
            const auto onCeiling = bounds.y == world::wallThickness;
            REQUIRE((onTrack || onCeiling));
            standing = standing || onTrack;
            hanging = hanging || onCeiling;
        }
    }
    REQUIRE(standing);
    REQUIRE(hanging);
}

TEST_CASE("Toutes les sortes d'obstacles du decor", "[Level]")
{
    auto sheets = std::set<Sheet>{};
    for (auto seed = 1u; seed <= 20u; ++seed)
    {
        const auto obstacles = GenerateUntil(seed, hardEndX);
        for (const auto* prop : GetAll<Prop>(obstacles))
        {
            sheets.insert(prop->GetSprites(0.0f).front().sheet);
        }
    }
    REQUIRE(sheets.size() == ThemeOf(Course::HIPPODROME).props.size());
}

TEST_CASE("En orbite, des lasers et le materiel de la station remplacent les barres et le decor", "[Level]")
{
    const auto& orbit = ThemeOf(Course::ORBIT);
    auto expected = std::set{orbit.barrierPost, orbit.barrierBeam};
    for (const auto& kind : orbit.props)
    {
        expected.insert(kind.sheet);
    }
    auto sheets = std::set<Sheet>{};
    for (auto seed = 1u; seed <= 20u; ++seed)
    {
        const auto obstacles = GenerateUntil(seed, hardEndX, Course::ORBIT);
        for (const auto& obstacle : obstacles)
        {
            const auto isBar = dynamic_cast<const Zapper*>(obstacle.get()) != nullptr;
            if (isBar || dynamic_cast<const Prop*>(obstacle.get()) != nullptr)
            {
                for (const auto& sprite : obstacle->GetSprites(0.0f))
                {
                    sheets.insert(sprite.sheet);
                }
            }
        }
    }
    REQUIRE(sheets == expected);
}

TEST_CASE("Obstacles du decor a l'ecart des barres", "[Level]")
{
    for (auto seed = 1u; seed <= 20u; ++seed)
    {
        const auto obstacles = GenerateUntil(seed, hardEndX);
        for (const auto* prop : GetAll<Prop>(obstacles))
        {
            for (const auto* zapper : GetAll<Zapper>(obstacles))
            {
                REQUIRE_FALSE(prop->GetBounds().Overlaps(zapper->GetBounds()));
            }
        }
    }
}

TEST_CASE("Carotte doree dans un calme apres 150 m, meme loin", "[Level]")
{
    auto carrots = 0;
    auto lateCarrots = 0;
    for (auto seed = 1u; seed <= 20u; ++seed)
    {
        const auto obstacles = GenerateUntil(seed, hardEndX);
        for (const auto* item : GetAll<Item>(obstacles))
        {
            REQUIRE(item->GetEffect() == Effect::START_LIVE);
            ++carrots;
            const auto carrot = item->GetBounds();
            lateCarrots += carrot.x >= hardX ? 1 : 0;
            REQUIRE(carrot.x >= Generator::goldenCarrotFromX);
            const auto column = Box{.x = carrot.x - Player::width, .y = world::wallThickness,
                                    .width = carrot.width + 2.0f * Player::width,
                                    .height = world::height - 2.0f * world::wallThickness};
            for (const auto& obstacle : obstacles)
            {
                if (obstacle.get() != item && dynamic_cast<const Missile*>(obstacle.get()) == nullptr)
                {
                    REQUIRE_FALSE(obstacle->GetBounds().Overlaps(column));
                }
            }
        }
    }
    REQUIRE(carrots >= 60);
    REQUIRE(lateCarrots >= 10);
}

TEST_CASE("Le live remplace la course puis elle reprend", "[Level]")
{
    constexpr auto startX = 20000.0f;
    auto level = Level{42};
    level.Update(timeStep, RunnerAt(startX));
    level.StartLive(startX);
    auto random = std::mt19937{1};
    const auto stageEndX = MakeLiveStage(startX, random, 0.0f).endX;
    auto notes = 0;
    auto columns = 0;
    for (const auto& obstacle : level.GetObstacles())
    {
        const auto bounds = obstacle->GetBounds();
        if (bounds.x + bounds.width > startX)
        {
            const auto* note = dynamic_cast<const Item*>(obstacle.get());
            const auto* column = dynamic_cast<const Column*>(obstacle.get());
            const auto* stick = dynamic_cast<const Glowstick*>(obstacle.get());
            REQUIRE((note != nullptr || column != nullptr || stick != nullptr));
            REQUIRE(bounds.x < stageEndX);
            notes += note != nullptr ? 1 : 0;
            columns += column != nullptr ? 1 : 0;
        }
    }
    REQUIRE(notes >= 40);
    REQUIRE(columns > 0);
    for (auto x = startX; x < stageEndX + 3000.0f; x += 500.0f)
    {
        level.Update(timeStep, RunnerAt(x));
    }
    REQUIRE_FALSE(GetAll<Zapper>(level).empty());
    for (const auto* zapper : GetAll<Zapper>(level))
    {
        REQUIRE(zapper->GetBounds().x > stageEndX);
    }
}

TEST_CASE("Un ennemi du concert ramene a la course apres un calme", "[Level]")
{
    constexpr auto startX = 20000.0f;
    constexpr auto hitX = 23000.0f;
    auto level = Level{42};
    level.Update(timeStep, RunnerAt(startX));
    level.StartLive(startX);
    level.EndLive(hitX);
    for (const auto* item : GetAll<Item>(level))
    {
        const auto ahead = item->GetBounds().x > hitX;
        REQUIRE((!ahead || item->GetEffect() == Effect::START_LIVE));
    }
    for (const auto* column : GetAll<Column>(level))
    {
        REQUIRE(column->GetBounds().x + column->GetBounds().width <= hitX);
    }
    auto zappersAhead = 0;
    for (const auto* zapper : GetAll<Zapper>(level))
    {
        if (zapper->GetBounds().x > hitX)
        {
            REQUIRE(zapper->GetBounds().x > hitX + RunSpeedAt(hitX));
            ++zappersAhead;
        }
    }
    REQUIRE(zappersAhead > 0);
}

TEST_CASE("Pas de carotte doree juste apres un live, qu'il soit fini ou interrompu", "[Level]")
{
    constexpr auto startX = 20000.0f;
    constexpr auto hitX = 23000.0f;
    auto carrotsBack = 0;
    for (auto seed = 1u; seed <= 20u; ++seed)
    {
        for (const auto interrupted : {false, true})
        {
            auto generator = Generator{seed};
            generator.StartLive(startX);
            generator.Next();
            auto backX = generator.GetEndX();
            if (interrupted)
            {
                backX = hitX;
                generator.Resume(backX);
            }
            auto carrotBack = false;
            while (generator.GetEndX() < backX + 2.0f * Generator::goldenCarrotAfterLive)
            {
                const auto obstacles = generator.Next();
                for (const auto* carrot : GetAll<Item>(obstacles))
                {
                    REQUIRE(carrot->GetBounds().x >= backX + Generator::goldenCarrotAfterLive);
                    carrotBack = true;
                }
            }
            carrotsBack += carrotBack ? 1 : 0;
        }
    }
    REQUIRE(carrotsBack >= 30);
}

TEST_CASE("La piste s'arrete pour le boss puis repart par un calme", "[Level]")
{
    constexpr auto stopX = 20000.0f;
    auto level = Level{42};
    level.StopAt(stopX);
    auto x = Player::startX;
    while (!level.IsCleared(x))
    {
        level.Update(timeStep, RunnerAt(x));
        x += 50.0f;
        REQUIRE(x < stopX + 3000.0f);
    }
    REQUIRE(x >= stopX);
    for (const auto end = x + 5000.0f; x < end; x += 50.0f)
    {
        level.Update(timeStep, RunnerAt(x));
        for (const auto* zapper : GetAll<Zapper>(level))
        {
            REQUIRE(zapper->GetBounds().x + zapper->GetBounds().width <= x);
        }
    }
    level.Restart(x);
    REQUIRE_FALSE(level.IsCleared(x));
    REQUIRE_FALSE(GetAll<Zapper>(level).empty());
    for (const auto* zapper : GetAll<Zapper>(level))
    {
        REQUIRE(zapper->GetBounds().x > x + RunSpeedAt(x));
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
                barBeside = barBeside || !GetBlockersBeside(level, runner.GetX()).empty();
            }
        }
        REQUIRE(threatenedSteps > 0);
        REQUIRE_FALSE(barBeside);
    }
}

TEST_CASE("Salves de missiles de plus en plus longues", "[Level]")
{
    auto longestEarly = 0;
    auto longestLate = 0;
    for (auto seed = 1u; seed <= 20u; ++seed)
    {
        auto generator = Generator{seed};
        while (generator.GetEndX() < hardEndX)
        {
            const auto fromX = generator.GetEndX();
            const auto obstacles = generator.Next();
            auto missiles = std::vector<const Missile*>{};
            for (const auto& obstacle : obstacles)
            {
                if (const auto* missile = dynamic_cast<const Missile*>(obstacle.get()))
                {
                    missiles.push_back(missile);
                }
            }
            const auto count = static_cast<int>(missiles.size());
            if (fromX < Player::startX + world::MetresToPixels(300.0f))
            {
                longestEarly = std::max(longestEarly, count);
            }
            if (fromX > hardX)
            {
                longestLate = std::max(longestLate, count);
            }
            for (auto index = std::size_t{1}; index < missiles.size(); ++index)
            {
                const auto gap = missiles[index]->GetBounds().x - missiles[index - 1]->GetBounds().x;
                REQUIRE(gap == Catch::Approx(Generator::missileInterval * RunSpeedAt(fromX)).epsilon(0.01));
            }
        }
    }
    REQUIRE(longestEarly == 1);
    REQUIRE(longestLate == 3);
}

TEST_CASE("Missiles plus rares au debut qu'a la fin", "[Level]")
{
    constexpr auto distance = 200.0f * world::pixelsPerMeter;
    constexpr auto lateX = Player::startX + 900.0f * world::pixelsPerMeter;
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
                early += calmX < Generator::missileFromX + distance ? 1 : 0;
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

TEST_CASE("Franchissable en orbite aussi", "[Level]")
{
    for (const auto seed : {1u, 42u})
    {
        REQUIRE(SomeoneGetsThrough(seed, hardEndX, Course::ORBIT));
    }
}

TEST_CASE("Difficulte", "[Level]")
{
    REQUIRE(Generator::maxLength.At(1.0f) > Generator::maxLength.At(0.0f));
    REQUIRE(Generator::aimChance.At(1.0f) > Generator::aimChance.At(0.0f));
    REQUIRE(Generator::barPause.At(1.0f) < Generator::barPause.At(0.0f));
    REQUIRE(Generator::rotatingChance.At(1.0f) > Generator::rotatingChance.At(0.0f));
    REQUIRE(Generator::missileChance.At(1.0f) > Generator::missileChance.At(0.0f));

    constexpr auto seeds = 50u;
    auto gain = 0.0f;
    for (auto seed = 1u; seed <= seeds; ++seed)
    {
        const auto obstacles = GetObstaclesUntil(seed, hardEndX);
        gain += PerSecond(obstacles, hardX, hardEndX) - PerSecond(obstacles, Player::startX, 15000.0f);
    }
    REQUIRE(gain / static_cast<float>(seeds) > 0.1f);
}

TEST_CASE("Pauses courtes et calmes", "[Level]")
{
    constexpr auto visibleAhead = static_cast<float>(world::width) - Player::startX;
    for (const auto seed : {1u, 2u, 3u})
    {
        const auto bars = GetBarsUntil(seed, hardEndX);
        auto emptySeconds = std::vector<float>{};
        auto threeOnScreen = false;
        for (auto index = std::size_t{2}; index < bars.size(); ++index)
        {
            const auto empty = bars[index].x - (bars[index - 1].x + bars[index - 1].width) - Player::width;
            if (bars[index - 1].x > hardX)
            {
                emptySeconds.push_back(empty / Player::maxRunSpeed);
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
            const auto emptySeconds = (bars[index].x - end - Player::width) / RunSpeedAt(bars[index].x);
            if (end > fromX && end < toX && emptySeconds > 1.4f)
            {
                longestWithoutCalm = std::max(longestWithoutCalm, (end - lastCalmX) / RunSpeedAt(end));
                lastCalmX = end;
            }
        }
        longestWithoutCalm = std::max(longestWithoutCalm, (toX - lastCalmX) / Player::maxRunSpeed);
        REQUIRE(longestWithoutCalm < 30.0f);
    }
}

TEST_CASE("Souvent trois barres a l'ecran a la fin", "[Level]")
{
    constexpr auto visibleAhead = static_cast<float>(world::width) - Player::startX;
    auto crowdedShares = std::vector<float>{};
    for (auto seed = 1u; seed <= 10u; ++seed)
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
        crowdedShares.push_back(static_cast<float>(crowdedMoments) / static_cast<float>(moments));
    }
    std::ranges::sort(crowdedShares);
    REQUIRE(crowdedShares[crowdedShares.size() / 2] > 0.05f);
}

TEST_CASE("Aucune hauteur fixe ne protege", "[Level]")
{
    constexpr auto band = 10.0f;
    constexpr auto seeds = 30u;
    for (auto bandTop = Player::ceilingY; bandTop < Player::floorY; bandTop += band)
    {
        auto metres = std::vector<float>{};
        for (auto seed = 1u; seed <= seeds; ++seed)
        {
            metres.push_back(MetresBeforeHit(seed, bandTop + band, Player::height - band));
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
        return box.x + box.width >= 10000.0f - Player::startX;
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
