module carrotRide.boss;

import std;
import carrotRide.geometry;
import carrotRide.player;
import carrotRide.sprite;

namespace carrotRide
{
    namespace
    {
        constexpr Animation fly{.row = 0, .frameCount = 4, .frameTime = 0.1f};
        constexpr Animation flee{.row = 3, .frameCount = 4, .frameTime = 0.1f, .loops = false};
        constexpr float halfWidth{Boss::cell.x * Sprite::scale / 2.0f};
        constexpr float offscreenAhead{world::width - Player::startX + halfWidth};
        constexpr float hoverY{(Player::ceilingY + Player::floorY + Player::height) / 2.0f};
        constexpr float bobHeight{40.0f};
        constexpr float bobSpeed{3.0f};
        constexpr float leaveRise{250.0f};

        float EaseOut(const float share)
        {
            return 1.0f - (1.0f - share) * (1.0f - share);
        }

        float BobAt(const float time)
        {
            return hoverY + bobHeight * std::sin(time * bobSpeed);
        }
    }

    float Boss::ArrivalX(const int bonusMetres)
    {
        return fromX - world::MetresToPixels(static_cast<float>(bonusMetres));
    }

    void Boss::Start()
    {
        state = BossState::ARRIVING;
        stateTime = 0.0f;
        time = 0.0f;
    }

    void Boss::Update(const float deltaTime)
    {
        if (state == BossState::WAITING || state == BossState::GONE)
        {
            return;
        }
        time += deltaTime;
        stateTime += deltaTime;
        const auto next = [&](const float seconds, const BossState following)
        {
            if (stateTime >= seconds)
            {
                state = following;
                stateTime = 0.0f;
            }
        };
        switch (state)
        {
        case BossState::ARRIVING:
            next(arriveSeconds, BossState::HOVERING);
            break;
        case BossState::HOVERING:
            next(hoverSeconds, BossState::LEAVING);
            break;
        case BossState::LEAVING:
            next(leaveSeconds, BossState::GONE);
            break;
        case BossState::WAITING:
        case BossState::GONE:
            break;
        }
    }

    std::optional<Sprite> Boss::GetSprite(const float playerX) const
    {
        if (state == BossState::WAITING || state == BossState::GONE)
        {
            return std::nullopt;
        }
        const auto offset = OffsetAt();
        const auto cellNow = state == BossState::LEAVING ? flee.CellAt(cell, stateTime) : fly.CellAt(cell, time);
        return Sprite{.sheet = Sheet::RIVAL, .cell = cellNow,
                      .center = Point{.x = playerX + offset.x, .y = offset.y}};
    }

    bool Boss::IsAnnouncing() const
    {
        return state != BossState::WAITING && state != BossState::GONE && time < announceSeconds;
    }

    Point Boss::OffsetAt() const
    {
        switch (state)
        {
        case BossState::ARRIVING:
            return Point{.x = std::lerp(offscreenAhead, hoverAhead, EaseOut(stateTime / arriveSeconds)),
                         .y = BobAt(time)};
        case BossState::LEAVING:
        {
            const auto share = stateTime / leaveSeconds;
            return Point{.x = std::lerp(hoverAhead, offscreenAhead, share * share),
                         .y = BobAt(time - stateTime) - leaveRise * share * share};
        }
        case BossState::WAITING:
        case BossState::HOVERING:
        case BossState::GONE:
            break;
        }
        return Point{.x = hoverAhead, .y = BobAt(time)};
    }
}
