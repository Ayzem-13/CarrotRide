module carrotRide.live;

import std;
import carrotRide.column;
import carrotRide.geometry;
import carrotRide.glowstick;
import carrotRide.item;
import carrotRide.obstacle;
import carrotRide.player;
import carrotRide.sprite;

namespace carrotRide
{
    namespace
    {
        struct Register
        {
            int lowest{};
            int highest{};
        };

        struct Band
        {
            float top{};
            float bottom{};
        };

        constexpr float fadeSeconds{0.5f};
        constexpr float runStep{0.005f};
        constexpr float levelStep{55.0f};
        constexpr int firstLevelMin{2};
        constexpr int firstLevelMax{5};
        constexpr Register low{.lowest = 0, .highest = 1};
        constexpr Register high{.lowest = Live::topLevel - 1, .highest = Live::topLevel};
        constexpr Ramp restChance{.easy = 0.15f, .hard = 0.3f};
        constexpr Ramp rigCount{.easy = 14.0f, .hard = 18.0f};
        constexpr Ramp droneCount{.easy = 12.0f, .hard = 16.0f};
        constexpr Ramp volleyCount{.easy = 7.0f, .hard = 10.0f};
        constexpr int volleyMin{3};
        constexpr Ramp volleyMax{.easy = 4.0f, .hard = 6.0f};
        constexpr int volleySpread{3};
        constexpr float shortestReach{0.7f};
        constexpr float lineMargin{30.0f};
        constexpr float throwAheadMin{450.0f};
        constexpr float throwAheadMax{1000.0f};
        constexpr float slowestApproach{450.0f};
        constexpr float fastestApproach{800.0f};
        constexpr float flightMin{0.9f};
        constexpr float flightMax{1.8f};
        constexpr float crowdY{world::height + Glowstick::reach};
        constexpr float droneReach{Item::cameraDrone.size.y * Sprite::scale / 2.0f};
        constexpr float passingShare{(Player::width / 2.0f + Glowstick::reach) / throwAheadMin};
        constexpr float throwSag{(crowdY - world::wallThickness) * passingShare * passingShare};

        float CenterYAt(const int level)
        {
            constexpr auto middleTop = (Player::ceilingY + Player::floorY) / 2.0f;
            const auto top = middleTop
                             + (static_cast<float>(Live::topLevel) / 2.0f - static_cast<float>(level)) * levelStep;
            return top + Player::height / 2.0f;
        }

        int StepToward(const int level, const Register& range, std::mt19937& random)
        {
            if (level < range.lowest)
            {
                return level + 1;
            }
            if (level > range.highest)
            {
                return level - 1;
            }
            const auto step = std::uniform_int_distribution{-1, 1}(random);
            return std::clamp(level + step, range.lowest, range.highest);
        }

        float RunFrom(float x, const float seconds)
        {
            for (auto time = 0.0f; time < seconds; time += runStep)
            {
                x += RunSpeedAt(x) * runStep;
            }
            return x;
        }

        Band LineAt(const Melody& melody, const std::size_t index)
        {
            const auto here = CenterYAt(melody[index].level);
            const auto previous = index > 0 ? (here + CenterYAt(melody[index - 1].level)) / 2.0f : here;
            const auto next = index + 1 < melody.size() ? (here + CenterYAt(melody[index + 1].level)) / 2.0f : here;
            const auto reach = Player::height / 2.0f + lineMargin;
            return Band{.top = std::min({here, previous, next}) - reach,
                        .bottom = std::max({here, previous, next}) + reach};
        }

        float SecondsAt(const std::size_t index)
        {
            return static_cast<float>(index + Live::introBeats) * Live::beatSeconds;
        }

        std::optional<float> LaneAwayFrom(const Band& line, const float reach, const float sag, std::mt19937& random)
        {
            constexpr auto top = world::wallThickness;
            constexpr auto bottom = world::height - world::wallThickness;
            auto lanes = std::vector<std::pair<float, float>>{};
            if (line.top - reach - sag > top + reach)
            {
                lanes.emplace_back(top + reach, line.top - reach - sag);
            }
            if (line.bottom + reach < bottom - reach)
            {
                lanes.emplace_back(line.bottom + reach, bottom - reach);
            }
            if (lanes.empty())
            {
                return std::nullopt;
            }
            const auto [from, to] = lanes[std::uniform_int_distribution<std::size_t>{0, lanes.size() - 1}(random)];
            return std::uniform_real_distribution{from, to}(random);
        }

        bool AddRig(LiveStage& stage, const Band& line, const float centerX, std::mt19937& random)
        {
            const auto room = line.top - world::wallThickness;
            const auto shortest = Column::lightRig.ShortestLength();
            if (room < shortest)
            {
                return false;
            }
            const auto from = std::max(shortest, room * shortestReach);
            const auto length = std::uniform_real_distribution{from, room}(random);
            stage.items.push_back(std::make_unique<Column>(Column::lightRig, centerX, length));
            return true;
        }

        void AddDrone(LiveStage& stage, const Band& line, const float centerX, std::mt19937& random)
        {
            if (const auto lane = LaneAwayFrom(line, droneReach, 0.0f, random))
            {
                stage.items.push_back(std::make_unique<Item>(Item::cameraDrone, Point{.x = centerX, .y = *lane}));
            }
        }

        void AddThrow(LiveStage& stage, const Band& line, const float startX, const float meetSeconds,
                      std::mt19937& random)
        {
            const auto lane = LaneAwayFrom(line, Glowstick::reach, throwSag, random);
            if (!lane)
            {
                return;
            }
            const auto ahead = std::uniform_real_distribution{throwAheadMin, throwAheadMax}(random);
            const auto quickest = std::max(flightMin, ahead / fastestApproach);
            const auto slowest = std::min(flightMax, ahead / slowestApproach);
            const auto flight = std::uniform_real_distribution{quickest, slowest}(random);
            const auto triggerX = RunFrom(startX, meetSeconds - flight);
            const auto meet = Point{.x = RunFrom(startX, meetSeconds) + Player::width / 2.0f, .y = *lane};
            const auto from = Point{.x = triggerX + Player::width / 2.0f + ahead, .y = crowdY};
            const auto rise = from.y - meet.y;
            const auto path = Throw{
                .from = from, .velocity = {.x = (meet.x - from.x) / flight, .y = -2.0f * rise / flight},
                .gravity = 2.0f * rise / (flight * flight)
            };
            const auto colour = std::uniform_int_distribution{0, Glowstick::colours - 1}(random);
            stage.items.push_back(std::make_unique<Glowstick>(triggerX, path, colour));
        }

        std::vector<std::size_t> PickBeats(const float count, std::mt19937& random)
        {
            constexpr auto beats = static_cast<std::size_t>(Live::beats - Live::introBeats);
            auto picked = std::vector<std::size_t>{};
            std::ranges::sample(std::views::iota(std::size_t{Live::beatsPerBar}, beats - Live::beatsPerBar),
                                std::back_inserter(picked), std::lround(count), random);
            return picked;
        }
    }

    void Live::Start()
    {
        on = true;
        time = 0.0f;
    }

    void Live::Stop()
    {
        on = false;
    }

    void Live::Update(const float deltaTime)
    {
        if (on)
        {
            time += deltaTime;
            on = time < duration;
        }
        const auto change = (on ? deltaTime : -deltaTime) / fadeSeconds;
        fade = std::clamp(fade + change, 0.0f, 1.0f);
        for (auto& reward : rewards)
        {
            reward.age += deltaTime;
        }
        std::erase_if(rewards, [](const Reward& reward)
        {
            return reward.age >= rewardSeconds;
        });
    }

    void Live::Collect(const Point position)
    {
        bonusMetres += noteMetres;
        rewards.push_back(Reward{.position = position, .metres = noteMetres});
    }

    int Live::GetBeat() const
    {
        return static_cast<int>(time / beatSeconds);
    }

    Melody MakeMelody(std::mt19937& random, const float difficulty)
    {
        auto melody = Melody{};
        auto level = std::uniform_int_distribution{firstLevelMin, firstLevelMax}(random);
        auto singsHigh = std::bernoulli_distribution{0.5}(random);
        auto rests = std::bernoulli_distribution{restChance.At(difficulty)};
        for (auto index = std::size_t{0}; index < melody.size(); ++index)
        {
            if (index > 0 && index % Live::beatsPerPhrase == 0)
            {
                singsHigh = !singsHigh;
            }
            level = StepToward(level, singsHigh ? high : low, random);
            const auto barStart = index % Live::beatsPerBar == 0;
            melody[index] = Beat{.level = level, .sung = barStart || !rests(random)};
        }
        return melody;
    }

    LiveStage MakeLiveStage(const float startX, std::mt19937& random, const float difficulty)
    {
        const auto melody = MakeMelody(random, difficulty);
        auto stage = LiveStage{};
        auto centerXs = std::vector<float>{};
        for (auto index = std::size_t{0}; index < melody.size(); ++index)
        {
            centerXs.push_back(RunFrom(startX, SecondsAt(index)) + Player::width / 2.0f);
            if (melody[index].sung)
            {
                const auto center = Point{.x = centerXs.back(), .y = CenterYAt(melody[index].level)};
                stage.items.push_back(std::make_unique<Item>(Item::note, center));
            }
        }
        const auto rigs = std::lround(rigCount.At(difficulty));
        auto standing = PickBeats(static_cast<float>(rigs) + droneCount.At(difficulty), random);
        std::ranges::shuffle(standing, random);
        for (auto rank = 0; rank < static_cast<int>(standing.size()); ++rank)
        {
            const auto index = standing[static_cast<std::size_t>(rank)];
            const auto line = LineAt(melody, index);
            if (rank >= rigs || !AddRig(stage, line, centerXs[index], random))
            {
                AddDrone(stage, line, centerXs[index], random);
            }
        }
        const auto mostSticks = static_cast<int>(std::lround(volleyMax.At(difficulty)));
        for (const auto first : PickBeats(volleyCount.At(difficulty), random))
        {
            const auto sticks = std::uniform_int_distribution{volleyMin, mostSticks}(random);
            for (auto stick = 0; stick < sticks; ++stick)
            {
                const auto index = first + std::uniform_int_distribution<std::size_t>{0, volleySpread}(random);
                AddThrow(stage, LineAt(melody, index), startX, SecondsAt(index), random);
            }
        }
        stage.endX = RunFrom(startX, Live::duration);
        return stage;
    }
}
