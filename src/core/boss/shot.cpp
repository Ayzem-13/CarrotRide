module carrotRide.shot;

import std;
import carrotRide.geometry;
import carrotRide.player;
import carrotRide.sprite;

namespace carrotRide
{
    namespace
    {
        constexpr Point carrotCell{.x = 24.0f, .y = 24.0f};
        constexpr Point horseshoeCell{.x = 34.0f, .y = 34.0f};
        constexpr Point impactCell{.x = 42.0f, .y = 42.0f};
        constexpr Animation spin{.row = 0, .frameCount = 4, .frameTime = 0.06f};
        constexpr Animation tumble{.row = 0, .frameCount = 4, .frameTime = 0.07f};
        constexpr Animation burst{.row = 0, .frameCount = 4, .frameTime = Shot::burstSeconds / 4.0f, .loops = false};
        constexpr float offscreenLeft{-Player::startX - horseshoeCell.x * Sprite::scale};

        Point Toward(const Point from, const Point to, const float speed)
        {
            const auto length = std::hypot(to.x - from.x, to.y - from.y);
            if (length == 0.0f)
            {
                return Point{};
            }
            return Point{.x = (to.x - from.x) * speed / length, .y = (to.y - from.y) * speed / length};
        }
    }

    void Shot::Update(const float deltaTime, const Point target)
    {
        age += deltaTime;
        if (burstAge)
        {
            *burstAge += deltaTime;
            return;
        }
        if (kind == ShotKind::HORSESHOE)
        {
            offset.x += velocity.x * deltaTime;
            offset.y += velocity.y * deltaTime;
            return;
        }
        const auto step = carrotSpeed * deltaTime;
        if (std::hypot(target.x - offset.x, target.y - offset.y) <= step)
        {
            offset = target;
            arrived = true;
            return;
        }
        velocity = Toward(offset, target, carrotSpeed);
        offset.x += velocity.x * deltaTime;
        offset.y += velocity.y * deltaTime;
    }

    void Shot::Burst()
    {
        if (!burstAge)
        {
            burstAge = 0.0f;
        }
    }

    bool Shot::IsFlying() const
    {
        return !burstAge;
    }

    bool Shot::HasArrived() const
    {
        return arrived;
    }

    bool Shot::IsOver() const
    {
        return (burstAge && *burstAge >= burstSeconds) || (IsFlying() && offset.x < offscreenLeft);
    }

    Sprite Shot::GetSprite(const float playerX) const
    {
        const auto center = Point{.x = playerX + offset.x, .y = offset.y};
        if (burstAge)
        {
            return Sprite{.sheet = Sheet::IMPACT, .cell = burst.CellAt(impactCell, *burstAge), .center = center};
        }
        if (kind == ShotKind::CARROT)
        {
            return Sprite{.sheet = sheet, .cell = spin.CellAt(carrotCell, age), .center = center};
        }
        return Sprite{.sheet = sheet, .cell = tumble.CellAt(horseshoeCell, age), .center = center};
    }

    Shot::Shot(const ShotKind kind, const Sheet sheet, const Point from, const Point toward, const int damage)
        : kind{kind}, sheet{sheet}, offset{from},
          velocity{Toward(from, toward, kind == ShotKind::CARROT ? carrotSpeed : horseshoeSpeed)}, damage{damage}
    {
    }
}
