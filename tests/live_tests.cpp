#include <catch2/catch_all.hpp>

import std;
import carrotRide.column;
import carrotRide.course;
import carrotRide.game;
import carrotRide.geometry;
import carrotRide.item;
import carrotRide.live;
import carrotRide.glowstick;
import carrotRide.obstacle;
import carrotRide.player;
import carrotRide.sprite;
import carrotRide.theme;

using namespace carrotRide;

namespace
{
    constexpr auto timeStep = std::chrono::duration<float>{Game::timeStep}.count();

    void Play(Live& live, const float seconds)
    {
        const auto steps = static_cast<int>(std::round(seconds / timeStep));
        for (auto step = 0; step < steps; ++step)
        {
            live.Update(timeStep);
        }
    }

    Point CenterOf(const Obstacle& obstacle)
    {
        const auto bounds = obstacle.GetBounds();
        return Point{.x = bounds.x + bounds.width / 2.0f, .y = bounds.y + bounds.height / 2.0f};
    }

    std::vector<const Item*> ItemsWith(const LiveStage& stage, const Effect effect)
    {
        auto found = std::vector<const Item*>{};
        for (const auto& obstacle : stage.items)
        {
            const auto* item = dynamic_cast<const Item*>(obstacle.get());
            if (item != nullptr && item->GetEffect() == effect)
            {
                found.push_back(item);
            }
        }
        return found;
    }

    Melody MelodyOf(const unsigned int seed, const float difficulty = 0.0f)
    {
        auto random = std::mt19937{seed};
        return MakeMelody(random, difficulty);
    }

    LiveStage StageOf(const float startX, const unsigned int seed, const float difficulty = 0.0f)
    {
        auto random = std::mt19937{seed};
        return MakeLiveStage(startX, random, difficulty);
    }

    std::vector<const Glowstick*> SticksOf(const LiveStage& stage)
    {
        auto found = std::vector<const Glowstick*>{};
        for (const auto& obstacle : stage.items)
        {
            if (const auto* stick = dynamic_cast<const Glowstick*>(obstacle.get()))
            {
                found.push_back(stick);
            }
        }
        return found;
    }

    std::vector<const Obstacle*> StandingOf(const LiveStage& stage)
    {
        auto found = std::vector<const Obstacle*>{};
        for (const auto& obstacle : stage.items)
        {
            const auto thrown = dynamic_cast<const Glowstick*>(obstacle.get()) != nullptr;
            if (obstacle->GetEffect() == Effect::END_LIVE && !thrown)
            {
                found.push_back(obstacle.get());
            }
        }
        return found;
    }

    std::vector<const Column*> ColumnsOf(const LiveStage& stage)
    {
        auto found = std::vector<const Column*>{};
        for (const auto& obstacle : stage.items)
        {
            if (const auto* column = dynamic_cast<const Column*>(obstacle.get()))
            {
                found.push_back(column);
            }
        }
        return found;
    }

    Player RunnerAfter(const int steps)
    {
        auto runner = Player{};
        for (auto step = 0; step < steps; ++step)
        {
            runner.Update(timeStep, Jetpack::OFF);
        }
        return runner;
    }

    bool SomeoneStaysOnStage(const LiveStage& stage, const Player& start)
    {
        constexpr auto stepsPerChoice = 20;
        const auto standing = StandingOf(stage);
        auto players = std::vector<Player>{start};
        while (!players.empty() && players.front().GetX() < stage.endX)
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
                std::erase_if(flights, [&](const auto& flight)
                {
                    return std::ranges::any_of(standing, [&](const Obstacle* obstacle)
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

    float LineYAt(const std::vector<Point>& notes, const float x)
    {
        const auto after = std::ranges::find_if(notes, [&](const Point& note) { return note.x >= x; });
        if (after == notes.begin())
        {
            return notes.front().y;
        }
        if (after == notes.end())
        {
            return notes.back().y;
        }
        const auto before = std::prev(after);
        const auto share = (x - before->x) / (after->x - before->x);
        return std::lerp(before->y, after->y, share);
    }

    bool LineFollowerFinishes(LiveStage& stage, Player runner)
    {
        auto notes = std::vector<Point>{};
        for (const auto* note : ItemsWith(stage, Effect::COLLECT))
        {
            notes.push_back(CenterOf(*note));
        }
        std::ranges::sort(notes, {}, &Point::x);
        while (runner.GetX() < stage.endX)
        {
            runner.Update(timeStep, Jetpack::OFF);
            const auto centerY = LineYAt(notes, runner.GetX() + Player::width / 2.0f);
            const auto box = Box{.x = runner.GetX(), .y = centerY - Player::height / 2.0f,
                                 .width = Player::width, .height = Player::height};
            for (const auto& obstacle : stage.items)
            {
                obstacle->Update(timeStep, box);
                if (obstacle->GetEffect() == Effect::END_LIVE && obstacle->Touches(box))
                {
                    return false;
                }
            }
        }
        return true;
    }
}

TEST_CASE("Le live dure 16 mesures a 138 BPM", "[Live]")
{
    REQUIRE(Live::beats == 64);
    REQUIRE(Live::duration == Catch::Approx(64.0f * 60.0f / 138.0f));
    auto live = Live{};
    REQUIRE_FALSE(live.IsOn());
    live.Start();
    REQUIRE(live.IsOn());
    Play(live, Live::duration - 0.1f);
    REQUIRE(live.IsOn());
    Play(live, 0.2f);
    REQUIRE_FALSE(live.IsOn());
}

TEST_CASE("Le live compte les temps de la musique", "[Live]")
{
    auto live = Live{};
    live.Start();
    REQUIRE(live.GetBeat() == 0);
    Play(live, 2.5f * Live::beatSeconds);
    REQUIRE(live.GetBeat() == 2);
    Play(live, 10.0f * Live::beatSeconds);
    REQUIRE(live.GetBeat() == 12);
}

TEST_CASE("Le decor du live apparait et disparait en fondu", "[Live]")
{
    auto live = Live{};
    REQUIRE(live.GetFade() == 0.0f);
    live.Start();
    Play(live, 0.2f);
    REQUIRE(live.GetFade() > 0.0f);
    REQUIRE(live.GetFade() < 1.0f);
    Play(live, 1.0f);
    REQUIRE(live.GetFade() == 1.0f);
    live.Stop();
    REQUIRE_FALSE(live.IsOn());
    Play(live, 0.2f);
    REQUIRE(live.GetFade() > 0.0f);
    REQUIRE(live.GetFade() < 1.0f);
    Play(live, 1.0f);
    REQUIRE(live.GetFade() == 0.0f);
}

TEST_CASE("Les notes arrivent sur la joueuse sur les temps de la musique", "[Live]")
{
    auto runner = Player{};
    for (auto step = 0; step < 2000; ++step)
    {
        runner.Update(timeStep, Jetpack::OFF);
    }
    const auto stage = StageOf(runner.GetX(), 1);
    auto beatXs = std::vector<float>{};
    auto time = 0.0f;
    for (auto beat = 0; beat < Live::beats; ++beat)
    {
        while (time < static_cast<float>(beat) * Live::beatSeconds)
        {
            runner.Update(timeStep, Jetpack::OFF);
            time += timeStep;
        }
        beatXs.push_back(runner.GetX() + Player::width / 2.0f);
    }
    auto onBeat = std::vector<const Obstacle*>{};
    std::ranges::copy(ItemsWith(stage, Effect::COLLECT), std::back_inserter(onBeat));
    std::ranges::copy(StandingOf(stage), std::back_inserter(onBeat));
    for (const auto* item : onBeat)
    {
        const auto x = CenterOf(*item).x;
        const auto nearest = std::ranges::min(beatXs, {}, [&](const float beatX)
        {
            return std::abs(beatX - x);
        });
        REQUIRE(nearest == Catch::Approx(x).margin(5.0f));
        REQUIRE(x > beatXs[Live::introBeats - 1]);
    }
    REQUIRE(stage.endX >= beatXs.back());
}

TEST_CASE("Chaque live a sa propre melodie", "[Live]")
{
    const auto levels = [](const Melody& melody)
    {
        return melody | std::views::transform(&Beat::level) | std::ranges::to<std::vector>();
    };
    REQUIRE(levels(MelodyOf(1)) == levels(MelodyOf(1)));
    auto different = 0;
    for (auto seed = 2u; seed <= 10u; ++seed)
    {
        different += levels(MelodyOf(seed)) != levels(MelodyOf(1)) ? 1 : 0;
    }
    REQUIRE(different == 9);
}

TEST_CASE("La melodie bouge d'un cran par temps et alterne graves et aigus", "[Live]")
{
    for (auto seed = 1u; seed <= 50u; ++seed)
    {
        const auto melody = MelodyOf(seed, seed % 2 == 0 ? 1.0f : 0.0f);
        for (auto index = std::size_t{0}; index < melody.size(); ++index)
        {
            REQUIRE(melody[index].level >= 0);
            REQUIRE(melody[index].level <= Live::topLevel);
            REQUIRE((index % Live::beatsPerBar != 0 || melody[index].sung));
            if (index > 0)
            {
                REQUIRE(std::abs(melody[index].level - melody[index - 1].level) <= 1);
            }
        }
        auto wasHigh = std::optional<bool>{};
        for (auto end = std::size_t{Live::beatsPerPhrase - 1}; end < melody.size(); end += Live::beatsPerPhrase)
        {
            const auto level = melody[end].level;
            REQUIRE((level <= 1 || level >= Live::topLevel - 1));
            const auto isHigh = level >= Live::topLevel - 1;
            REQUIRE(wasHigh != isHigh);
            wasHigh = isHigh;
        }
    }
}

TEST_CASE("Plus de silences dans les lives lointains", "[Live]")
{
    const auto rests = [](const float difficulty)
    {
        auto count = 0;
        for (auto seed = 1u; seed <= 50u; ++seed)
        {
            count += static_cast<int>(std::ranges::count(MelodyOf(seed, difficulty), false, &Beat::sung));
        }
        return count;
    };
    REQUIRE(rests(1.0f) > rests(0.0f));
}

TEST_CASE("Les notes dorees suivent la melodie et restent attrapables dans chaque monde", "[Live]")
{
    for (auto seed = 1u; seed <= 10u; ++seed)
    {
        for (const auto difficulty : {0.0f, 1.0f})
        {
            const auto stage = StageOf(Player::startX, seed, difficulty);
            auto notes = ItemsWith(stage, Effect::COLLECT);
            std::ranges::sort(notes, {}, [](const Item* note) { return note->GetBounds().x; });
            REQUIRE(notes.size() >= 35);
            for (auto index = std::size_t{1}; index < notes.size(); ++index)
            {
                const auto previous = CenterOf(*notes[index - 1]);
                const auto current = CenterOf(*notes[index]);
                const auto runnerSpeed = RunSpeedAt(current.x);
                const auto seconds = (current.x - previous.x) / runnerSpeed;
                for (const auto course : {Course::HIPPODROME, Course::ORBIT})
                {
                    REQUIRE(TimeToShift(std::abs(current.y - previous.y), ThemeOf(course).gravity) <= seconds);
                }
            }
            for (const auto* note : notes)
            {
                const auto center = CenterOf(*note);
                REQUIRE(center.y - Player::height / 2.0f >= Player::ceilingY);
                REQUIRE(center.y + Player::height / 2.0f <= Player::floorY + Player::height);
            }
        }
    }
}

TEST_CASE("Des projecteurs, des drones et des batons lumineux au hasard, jamais sur une note", "[Live]")
{
    auto layouts = std::set<std::vector<float>>{};
    auto rigs = std::size_t{0};
    auto drones = std::size_t{0};
    for (auto seed = 1u; seed <= 10u; ++seed)
    {
        const auto stage = StageOf(Player::startX, seed);
        const auto standing = StandingOf(stage);
        const auto sticks = SticksOf(stage);
        const auto notes = ItemsWith(stage, Effect::COLLECT);
        REQUIRE(standing.size() >= 4);
        REQUIRE(sticks.size() >= 2);
        REQUIRE(notes.size() + standing.size() + sticks.size() == stage.items.size());
        rigs += ColumnsOf(stage).size();
        drones += ItemsWith(stage, Effect::END_LIVE).size();
        auto xs = std::vector<float>{};
        for (const auto* obstacle : standing)
        {
            xs.push_back(CenterOf(*obstacle).x);
            for (const auto* note : notes)
            {
                REQUIRE_FALSE(obstacle->Touches(note->GetBounds()));
            }
        }
        for (const auto* stick : sticks)
        {
            REQUIRE(stick->GetEffect() == Effect::END_LIVE);
        }
        std::ranges::sort(xs);
        layouts.insert(xs);
    }
    REQUIRE(layouts.size() == 10);
    REQUIRE(rigs >= 20);
    REQUIRE(drones >= 10);
}

TEST_CASE("Plus d'obstacles dans les lives lointains", "[Live]")
{
    const auto obstacles = [](const float difficulty)
    {
        auto count = std::size_t{0};
        for (auto seed = 1u; seed <= 30u; ++seed)
        {
            const auto stage = StageOf(Player::startX, seed, difficulty);
            count += StandingOf(stage).size() + SticksOf(stage).size();
        }
        return count;
    };
    REQUIRE(obstacles(1.0f) > obstacles(0.0f));
}

TEST_CASE("Le live est plein d'obstacles, l'ecran n'est presque jamais vide", "[Live]")
{
    constexpr auto firstBusyBeat = static_cast<float>(Live::beatsPerBar);
    constexpr auto lastBusyBeat = static_cast<float>(Live::beats - Live::introBeats - 2 * Live::beatsPerBar);
    for (const auto steps : {2000, 16000})
    {
        auto seen = 0;
        auto moments = 0;
        auto emptyMoments = 0;
        for (auto seed = 1u; seed <= 20u; ++seed)
        {
            auto runner = RunnerAfter(steps);
            auto stage = StageOf(runner.GetX(), seed);
            for (auto time = 0.0f; runner.GetX() < stage.endX; time += timeStep)
            {
                runner.Update(timeStep, Jetpack::OFF);
                const auto screen = Box{.x = runner.GetX() - Player::startX, .y = 0.0f, .width = world::width,
                                        .height = world::height};
                auto onScreen = 0;
                for (const auto& obstacle : stage.items)
                {
                    obstacle->Update(timeStep, runner.GetBox());
                    const auto* stick = dynamic_cast<const Glowstick*>(obstacle.get());
                    const auto shown = stick == nullptr || stick->IsFlying();
                    const auto harmful = obstacle->GetEffect() == Effect::END_LIVE;
                    onScreen += harmful && shown && obstacle->GetBounds().Overlaps(screen) ? 1 : 0;
                }
                const auto beat = time / Live::beatSeconds - static_cast<float>(Live::introBeats);
                if (beat >= firstBusyBeat && beat <= lastBusyBeat)
                {
                    seen += onScreen;
                    ++moments;
                    emptyMoments += onScreen == 0 ? 1 : 0;
                }
            }
        }
        REQUIRE(seen >= 3 * moments);
        REQUIRE(emptyMoments * 100 <= 3 * moments);
    }
}

TEST_CASE("Une joueuse qui suit la ligne des notes finit toujours le live", "[Live]")
{
    for (const auto steps : {2000, 16000})
    {
        const auto runner = RunnerAfter(steps);
        for (auto seed = 1u; seed <= 20u; ++seed)
        {
            for (const auto difficulty : {0.0f, 1.0f})
            {
                auto stage = StageOf(runner.GetX(), seed, difficulty);
                REQUIRE(LineFollowerFinishes(stage, runner));
            }
        }
    }
}

TEST_CASE("Les batons lumineux arrivent par volees sur la joueuse, en arc de cercle", "[Live]")
{
    struct Flight
    {
        float launchY{};
        float highestY{};
        float passingY{};
        float passingGap{std::numeric_limits<float>::max()};
    };
    auto runner = RunnerAfter(2000);
    auto stage = StageOf(runner.GetX(), 1, 1.0f);
    auto flights = std::map<const Glowstick*, Flight>{};
    auto mostOnScreen = 0;
    while (runner.GetX() < stage.endX)
    {
        runner.Update(timeStep, Jetpack::OFF);
        const auto screenLeft = runner.GetX() - Player::startX;
        const auto onScreen = std::ranges::count_if(SticksOf(stage), [&](const Glowstick* stick)
        {
            const auto position = stick->GetPosition();
            return stick->IsFlying() && position.x > screenLeft && position.x < screenLeft + world::width
                   && position.y < world::height;
        });
        mostOnScreen = std::max(mostOnScreen, static_cast<int>(onScreen));
        for (const auto& obstacle : stage.items)
        {
            obstacle->Update(timeStep, runner.GetBox());
            const auto* stick = dynamic_cast<const Glowstick*>(obstacle.get());
            if (stick == nullptr || !stick->IsFlying())
            {
                continue;
            }
            const auto position = stick->GetPosition();
            const auto [flight, launched] = flights.try_emplace(stick, Flight{.launchY = position.y,
                                                                               .highestY = position.y});
            flight->second.highestY = std::min(flight->second.highestY, position.y);
            const auto gap = std::abs(position.x - (runner.GetX() + Player::width / 2.0f));
            if (gap < flight->second.passingGap)
            {
                flight->second.passingGap = gap;
                flight->second.passingY = position.y;
            }
        }
    }
    REQUIRE(flights.size() == SticksOf(stage).size());
    REQUIRE(flights.size() >= 10);
    REQUIRE(mostOnScreen >= 4);
    for (const auto& [stick, flight] : flights)
    {
        REQUIRE(flight.passingGap < 10.0f);
        REQUIRE(flight.launchY - flight.passingY > 50.0f);
        REQUIRE(flight.passingY - flight.highestY < 3.0f);
    }
}

TEST_CASE("Une joueuse qui suit la melodie passe tout le live, lent ou rapide", "[Live]")
{
    for (const auto seed : {1u, 2u, 3u})
    {
        for (const auto steps : {2000, 16000})
        {
            const auto runner = RunnerAfter(steps);
            REQUIRE(SomeoneStaysOnStage(StageOf(runner.GetX(), seed, 1.0f), runner));
        }
    }
}

TEST_CASE("Une rampe de projecteurs pend du plafond", "[Live]")
{
    constexpr auto maxLength = 300.0f;
    const auto& kind = Column::lightRig;
    const auto rig = Column{kind, 1000.0f, maxLength};
    const auto bounds = rig.GetBounds();
    REQUIRE(CenterOf(rig).x == 1000.0f);
    REQUIRE(bounds.y == world::wallThickness);
    REQUIRE(bounds.width == kind.width * Sprite::scale);
    REQUIRE(bounds.height <= maxLength);
    REQUIRE(bounds.height > maxLength - kind.middle * Sprite::scale);
    const auto sprites = rig.GetSprites(0.0f);
    const auto top = sprites.front().center.y - sprites.front().cell.height * Sprite::scale / 2.0f;
    const auto bottom = sprites.back().center.y + sprites.back().cell.height * Sprite::scale / 2.0f;
    REQUIRE(top == bounds.y);
    REQUIRE(bottom == bounds.y + bounds.height);
    REQUIRE(sprites.front().cell.height == kind.topEnd);
    REQUIRE(sprites.back().cell.height == kind.bottomEnd);
    const auto later = rig.GetSprites(kind.animation.frameTime);
    REQUIRE(later.front().cell.x == sprites.front().cell.x + kind.width);
    const auto shortest = Column{kind, 1000.0f, kind.ShortestLength()};
    REQUIRE(shortest.GetSprites(0.0f).size() == 2);
}

TEST_CASE("Un baton lumineux attend la joueuse puis vole en tournant", "[Live]")
{
    constexpr auto triggerX = 1000.0f;
    constexpr auto path = Throw{.from = {.x = 2000.0f, .y = 744.0f}, .velocity = {.x = -200.0f, .y = -800.0f},
                                .gravity = 800.0f};
    auto stick = Glowstick{triggerX, path, 1};
    const auto waiting = Box{.x = triggerX - 100.0f, .y = 600.0f, .width = 3000.0f, .height = 300.0f};
    stick.Update(timeStep, waiting);
    REQUIRE_FALSE(stick.IsFlying());
    REQUIRE_FALSE(stick.Touches(waiting));
    REQUIRE(stick.GetSprites(0.0f).empty());
    const auto player = Box{.x = triggerX, .y = 300.0f, .width = Player::width, .height = Player::height};
    stick.Update(0.5f, player);
    REQUIRE(stick.IsFlying());
    REQUIRE(stick.GetPosition().x == Catch::Approx(2000.0f - 200.0f * 0.5f));
    REQUIRE(stick.GetPosition().y == Catch::Approx(744.0f - 800.0f * 0.5f + 800.0f * 0.25f / 2.0f));
    const auto sprite = stick.GetSprites(0.0f).front();
    REQUIRE(sprite.sheet == Sheet::GLOWSTICK);
    REQUIRE(sprite.cell.y == Glowstick::size.y);
    REQUIRE(sprite.rotation == Catch::Approx(Glowstick::spinSpeed * 0.5f));
    REQUIRE(stick.Touches(stick.GetBounds()));
}

TEST_CASE("Ce qu'on touche pendant le live", "[Live]")
{
    REQUIRE(Item{Item::goldenCarrot, Point{}}.GetEffect() == Effect::START_LIVE);
    REQUIRE(Item{Item::note, Point{}}.GetEffect() == Effect::COLLECT);
    REQUIRE(Item{Item::cameraDrone, Point{}}.GetEffect() == Effect::END_LIVE);
    REQUIRE(Column{Column::lightRig, 0.0f, 200.0f}.GetEffect() == Effect::END_LIVE);
    REQUIRE(Glowstick{0.0f, Throw{}, 0}.GetEffect() == Effect::END_LIVE);
}

TEST_CASE("Une note ramassee rapporte 5 m et affiche +5 m un instant", "[Live]")
{
    auto live = Live{};
    live.Start();
    live.Collect(Point{.x = 900.0f, .y = 300.0f});
    REQUIRE(live.GetBonusMetres() == Live::noteMetres);
    REQUIRE(live.GetRewards().size() == 1);
    REQUIRE(live.GetRewards().front().metres == Live::noteMetres);
    REQUIRE(live.GetRewards().front().position == Point{.x = 900.0f, .y = 300.0f});
    Play(live, Live::rewardSeconds / 2.0f);
    REQUIRE(live.GetRewards().front().age > 0.0f);
    live.Collect(Point{.x = 1200.0f, .y = 250.0f});
    REQUIRE(live.GetBonusMetres() == 2 * Live::noteMetres);
    Play(live, Live::rewardSeconds / 2.0f + 0.05f);
    REQUIRE(live.GetRewards().size() == 1);
    Play(live, Live::rewardSeconds);
    REQUIRE(live.GetRewards().empty());
    live.Stop();
    REQUIRE(live.GetBonusMetres() == 2 * Live::noteMetres);
}

TEST_CASE("Sprite d'un objet du live", "[Live]")
{
    const auto carrot = Item{Item::goldenCarrot, Point{.x = 500.0f, .y = 300.0f}};
    const auto bounds = carrot.GetBounds();
    REQUIRE(bounds.width == Item::goldenCarrot.size.x * Sprite::scale);
    REQUIRE(CenterOf(carrot) == Point{.x = 500.0f, .y = 300.0f});
    const auto first = carrot.GetSprites(0.0f).front();
    const auto later = carrot.GetSprites(Item::goldenCarrot.animation.frameTime).front();
    REQUIRE(first.sheet == Sheet::GOLDEN_CARROT);
    REQUIRE(first.center == Point{.x = 500.0f, .y = 300.0f});
    REQUIRE(first.cell.width == Item::goldenCarrot.size.x);
    REQUIRE(later.cell.x == first.cell.x + Item::goldenCarrot.size.x);
}
