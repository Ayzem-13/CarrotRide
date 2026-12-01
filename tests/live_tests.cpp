#include <catch2/catch_all.hpp>

import std;
import carrotRide.game;
import carrotRide.geometry;
import carrotRide.item;
import carrotRide.live;
import carrotRide.obstacle;
import carrotRide.player;
import carrotRide.sprite;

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
    const auto stage = MakeLiveStage(runner.GetX());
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
    REQUIRE(stage.items.size() == static_cast<std::size_t>(Live::beats - Live::introBeats));
    for (const auto& item : stage.items)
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

TEST_CASE("Les notes dorees suivent la melodie et restent attrapables", "[Live]")
{
    const auto stage = MakeLiveStage(Player::startX);
    auto notes = ItemsWith(stage, Effect::COLLECT);
    std::ranges::sort(notes, {}, [](const Item* note) { return note->GetBounds().x; });
    REQUIRE(notes.size() >= 40);
    for (auto index = std::size_t{1}; index < notes.size(); ++index)
    {
        const auto previous = CenterOf(*notes[index - 1]);
        const auto current = CenterOf(*notes[index]);
        const auto runnerSpeed = RunSpeedAt(current.x);
        const auto seconds = (current.x - previous.x) / runnerSpeed;
        REQUIRE(TimeToShift(std::abs(current.y - previous.y)) <= seconds);
    }
    for (const auto* note : notes)
    {
        const auto center = CenterOf(*note);
        REQUIRE(center.y - Player::height / 2.0f >= Player::ceilingY);
        REQUIRE(center.y + Player::height / 2.0f <= Player::floorY + Player::height);
    }
}

TEST_CASE("Les gens du concert restent loin du chemin des notes dorees", "[Live]")
{
    const auto stage = MakeLiveStage(Player::startX);
    const auto notes = ItemsWith(stage, Effect::COLLECT);
    const auto enemies = ItemsWith(stage, Effect::END_LIVE);
    REQUIRE(enemies.size() >= 6);
    REQUIRE(notes.size() + enemies.size() == stage.items.size());
    for (const auto* enemy : enemies)
    {
        const auto wrong = CenterOf(*enemy);
        const auto halfHeight = enemy->GetBounds().height / 2.0f;
        auto before = std::optional<Point>{};
        auto after = std::optional<Point>{};
        for (const auto* note : notes)
        {
            const auto center = CenterOf(*note);
            if (center.x < wrong.x && (!before || center.x > before->x))
            {
                before = center;
            }
            if (center.x > wrong.x && (!after || center.x < after->x))
            {
                after = center;
            }
        }
        REQUIRE((before || after));
        const auto previous = before.value_or(after.value_or(Point{}));
        const auto next = after.value_or(previous);
        const auto pathTop = std::min(previous.y, next.y) - Player::height / 2.0f;
        const auto pathBottom = std::max(previous.y, next.y) + Player::height / 2.0f;
        const auto clearAbove = wrong.y + halfHeight < pathTop;
        const auto clearBelow = wrong.y - halfHeight > pathBottom;
        REQUIRE((clearAbove || clearBelow));
    }
}

TEST_CASE("Ce qu'on touche pendant le live", "[Live]")
{
    REQUIRE(Item{Item::goldenCarrot, Point{}}.GetEffect() == Effect::START_LIVE);
    REQUIRE(Item{Item::note, Point{}}.GetEffect() == Effect::COLLECT);
    REQUIRE(Item{Item::crowdSurfer, Point{}}.GetEffect() == Effect::END_LIVE);
    REQUIRE(Item{Item::cameraDrone, Point{}}.GetEffect() == Effect::END_LIVE);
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
