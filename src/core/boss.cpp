module carrotRide.boss;

import std;
import carrotRide.geometry;
import carrotRide.player;
import carrotRide.qte;
import carrotRide.sprite;

namespace carrotRide
{
    namespace
    {
        constexpr Animation fly{.row = 0, .frameCount = 4, .frameTime = 0.1f};
        constexpr Animation throwing{.row = 1, .frameCount = 4, .frameTime = 0.1f, .loops = false};
        constexpr Animation hurt{.row = 2, .frameCount = 4, .frameTime = Boss::hurtSeconds / 4.0f, .loops = false};
        constexpr Animation flee{.row = 3, .frameCount = 4, .frameTime = 0.1f, .loops = false};
        constexpr Animation knockOut{.row = 4, .frameCount = 4, .frameTime = 0.1f, .loops = false};
        constexpr float halfWidth{Boss::cell.x * Sprite::scale / 2.0f};
        constexpr float halfHeight{Boss::cell.y * Sprite::scale / 2.0f};
        constexpr float offscreenAhead{world::width - Player::startX + halfWidth};
        constexpr float hoverY{(Player::ceilingY + Player::floorY + Player::height) / 2.0f};
        constexpr float bobHeight{40.0f};
        constexpr float bobSpeed{3.0f};
        constexpr float leaveRise{250.0f};
        constexpr float trailDelay{0.3f};
        constexpr float throwSeconds{0.4f};
        constexpr float cellMiddle{Boss::cell.x / 2.0f};
        constexpr Point hand{.x = (5.0f - cellMiddle) * Sprite::scale, .y = 0.0f};
        constexpr Point body{.x = (19.0f - cellMiddle) * Sprite::scale, .y = (34.0f - cellMiddle) * Sprite::scale};
        constexpr float trailSpeed{60.0f};
        constexpr float fallDelay{0.1f};
        constexpr float fallStartSpeed{60.0f};
        constexpr float fallGravity{1160.0f};
        constexpr float fallMaxSpeed{480.0f};

        float EaseOut(const float share)
        {
            return 1.0f - (1.0f - share) * (1.0f - share);
        }

        float BobAt(const float time)
        {
            return hoverY + bobHeight * std::sin(time * bobSpeed);
        }

        float DropAt(const float time)
        {
            const auto falling = std::max(time - fallDelay, 0.0f);
            const auto speedingUp = std::min(falling, (fallMaxSpeed - fallStartSpeed) / fallGravity);
            return fallStartSpeed * speedingUp + fallGravity * speedingUp * speedingUp / 2.0f
                   + fallMaxSpeed * (falling - speedingUp);
        }
    }

    float Boss::ArrivalX(const int bonusMetres) const
    {
        return Player::startX + world::MetresToPixels(static_cast<float>(arrivalMetres - bonusMetres));
    }

    Boss::Boss(const unsigned int seed) : qte{seed}
    {
    }

    void Boss::Start()
    {
        state = BossState::ARRIVING;
        stateTime = 0.0f;
        time = 0.0f;
        trail = static_cast<float>(health);
        throwTime.reset();
        sinceThrow = 0.0f;
        heroineLivesLeft = heroineLives;
        qte.Deal();
    }

    void Boss::ComeBack(const int distance)
    {
        if (state == BossState::GONE && health > 0)
        {
            state = BossState::WAITING;
            arrivalMetres = distance + returnMetres;
            comingBack = true;
        }
    }

    std::optional<int> Boss::MetresBeforeReturn(const int distance) const
    {
        if (state != BossState::WAITING || !comingBack || distance >= arrivalMetres)
        {
            return std::nullopt;
        }
        return arrivalMetres - distance;
    }

    std::optional<Point> Boss::Update(const float deltaTime)
    {
        if (IsBeaten())
        {
            sinceDefeat += deltaTime;
        }
        if (!IsPresent())
        {
            return std::nullopt;
        }
        time += deltaTime;
        stateTime += deltaTime;
        sinceHit += deltaTime;
        if (sinceHit >= trailDelay)
        {
            trail = std::max(trail - trailSpeed * deltaTime, static_cast<float>(health));
        }
        const auto release = IsFighting() ? Fight(deltaTime) : std::nullopt;
        const auto moveTo = [&](const bool ready, const BossState following)
        {
            if (ready)
            {
                state = following;
                stateTime = 0.0f;
            }
        };
        switch (state)
        {
        case BossState::ARRIVING:
            moveTo(stateTime >= arriveSeconds, BossState::HOVERING);
            break;
        case BossState::HOVERING:
            moveTo(health == 0 || stateTime >= hoverSeconds, health == 0 ? BossState::FALLING : BossState::LEAVING);
            break;
        case BossState::LEAVING:
            moveTo(stateTime >= leaveSeconds, BossState::GONE);
            break;
        case BossState::FALLING:
            moveTo(OffsetAt().y - halfHeight > world::height, BossState::GONE);
            break;
        case BossState::WAITING:
        case BossState::GONE:
            break;
        }
        return release;
    }

    std::optional<Point> Boss::Fight(const float deltaTime)
    {
        if (qte.Update(deltaTime) == QteResult::FAILURE)
        {
            StartThrow();
        }
        sinceThrow += deltaTime;
        if (sinceThrow >= throwEvery)
        {
            StartThrow();
        }
        if (!throwTime)
        {
            return std::nullopt;
        }
        const auto before = *throwTime;
        *throwTime += deltaTime;
        if (*throwTime >= throwSeconds)
        {
            throwTime.reset();
        }
        if (before >= throwRelease || before + deltaTime < throwRelease)
        {
            return std::nullopt;
        }
        const auto at = OffsetAt();
        return Point{.x = at.x + hand.x, .y = at.y + hand.y};
    }

    void Boss::StartThrow()
    {
        if (!throwTime)
        {
            throwTime = 0.0f;
            sinceThrow = 0.0f;
        }
    }

    void Boss::Hit(const int damage)
    {
        if (IsFighting())
        {
            health = std::max(health - damage, 0);
            sinceHit = 0.0f;
        }
    }

    void Boss::LandHorseshoe()
    {
        if (IsFighting())
        {
            heroineLivesLeft = std::max(heroineLivesLeft - 1, 0);
            health = std::min(health + healing, maxHealth);
            trail = std::max(trail, static_cast<float>(health));
            qte.Deal();
            if (heroineLivesLeft == 0)
            {
                state = BossState::LEAVING;
                stateTime = 0.0f;
            }
        }
    }

    std::optional<int> Boss::Type(const Arrow arrow)
    {
        if (!IsFighting())
        {
            return std::nullopt;
        }
        const auto result = qte.Press(arrow);
        if (result == QteResult::FAILURE)
        {
            StartThrow();
        }
        if (result != QteResult::SUCCESS)
        {
            return std::nullopt;
        }
        const auto bonus = static_cast<float>(maxDamage - minDamage) * qte.GetTimeShare();
        return minDamage + static_cast<int>(std::round(bonus));
    }

    std::optional<Sprite> Boss::GetSprite(const float playerX) const
    {
        if (!IsPresent())
        {
            return std::nullopt;
        }
        const auto offset = OffsetAt();
        return Sprite{.sheet = Sheet::RIVAL, .cell = CurrentCell(),
                      .center = Point{.x = playerX + offset.x, .y = offset.y}};
    }

    bool Boss::IsPresent() const
    {
        return state != BossState::WAITING && state != BossState::GONE;
    }

    bool Boss::IsAnnouncing() const
    {
        return IsPresent() && time < announceSeconds;
    }

    bool Boss::IsAnnouncingDefeat() const
    {
        return IsBeaten() && sinceDefeat < defeatSeconds;
    }

    bool Boss::IsFighting() const
    {
        return state == BossState::HOVERING && health > 0;
    }

    Point Boss::GetTarget() const
    {
        const auto at = OffsetAt();
        return Point{.x = at.x + body.x, .y = at.y + body.y};
    }

    Box Boss::CurrentCell() const
    {
        if (state == BossState::LEAVING)
        {
            return flee.CellAt(cell, stateTime);
        }
        if (state == BossState::FALLING)
        {
            return knockOut.CellAt(cell, stateTime);
        }
        if (sinceHit < hurtSeconds)
        {
            return hurt.CellAt(cell, sinceHit);
        }
        return throwTime ? throwing.CellAt(cell, *throwTime) : fly.CellAt(cell, time);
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
        case BossState::FALLING:
            return Point{.x = hoverAhead, .y = BobAt(time - stateTime) + DropAt(stateTime)};
        case BossState::WAITING:
        case BossState::HOVERING:
        case BossState::GONE:
            break;
        }
        return Point{.x = hoverAhead, .y = BobAt(time)};
    }
}
