module carrotRide.live;

import std;
import carrotRide.geometry;
import carrotRide.item;
import carrotRide.obstacle;
import carrotRide.player;

namespace carrotRide
{
    namespace
    {
        constexpr float fadeSeconds{0.5f};
        constexpr float runStep{0.005f};
        constexpr float levelStep{55.0f};
        constexpr int topLevel{7};
        constexpr int rest{-1};
        constexpr std::array<int, Live::beats - Live::introBeats> choreography{
            2, 3, 4, rest, 6, 5, 4, 3,
            3, 2, 1, rest, 4, 3, 2, 1,
            0, 1, 2, rest, 4, 3, rest, 1,
            2, 3, 4, 5, 4, rest, 2, 3,
            4, 5, 6, rest, 7, 6, 5, 4,
            5, 4, 3, rest, 3, 4, rest, 1,
            2, 3, 2, 1, 0, rest, rest, rest
        };

        float CenterYAt(const int level)
        {
            constexpr auto middleTop = (Player::ceilingY + Player::floorY) / 2.0f;
            const auto top = middleTop + (static_cast<float>(topLevel) / 2.0f - static_cast<float>(level)) * levelStep;
            return top + Player::height / 2.0f;
        }

        int SungLevelNear(const std::size_t index, const int direction)
        {
            for (auto other = static_cast<int>(index); other >= 0 && other < static_cast<int>(choreography.size());
                 other += direction)
            {
                if (choreography[static_cast<std::size_t>(other)] != rest)
                {
                    return choreography[static_cast<std::size_t>(other)];
                }
            }
            return rest;
        }

        int WrongLevelAt(const std::size_t index)
        {
            const auto previous = SungLevelNear(index, -1);
            const auto next = SungLevelNear(index, 1);
            const auto before = previous == rest ? next : previous;
            const auto after = next == rest ? before : next;
            return before + after >= topLevel ? 0 : topLevel;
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

    LiveStage MakeLiveStage(const float startX)
    {
        auto stage = LiveStage{};
        auto x = startX;
        auto time = 0.0f;
        const auto runUntil = [&](const float until)
        {
            while (time < until)
            {
                x += RunSpeedAt(x) * runStep;
                time += runStep;
            }
        };
        for (auto beat = Live::introBeats; beat < Live::beats; ++beat)
        {
            runUntil(static_cast<float>(beat) * Live::beatSeconds);
            const auto index = static_cast<std::size_t>(beat - Live::introBeats);
            const auto sung = choreography[index] != rest;
            const auto level = sung ? choreography[index] : WrongLevelAt(index);
            const auto center = Point{.x = x + Player::width / 2.0f, .y = CenterYAt(level)};
            const auto& kind = sung ? Item::note : level == 0 ? Item::crowdSurfer : Item::cameraDrone;
            stage.items.push_back(std::make_unique<Item>(kind, center));
        }
        runUntil(Live::duration);
        stage.endX = x;
        return stage;
    }
}
