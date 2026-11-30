module carrotRide.missile;

import std;
import carrotRide.geometry;
import carrotRide.obstacle;
import carrotRide.sprite;

namespace carrotRide
{
    namespace
    {
        constexpr Point horseshoeCell{.x = 34.0f, .y = 34.0f};
        constexpr Animation horseshoe{.frameCount = 4, .frameTime = 0.07f};
    }

    void Missile::Update(const float deltaTime, const Box& player)
    {
        timeInState += deltaTime;
        if (state == MissileState::WAITING && player.x >= triggerX)
        {
            ChangeState(MissileState::WARNING);
        }
        else if (state == MissileState::WARNING && timeInState >= warningTime)
        {
            ChangeState(MissileState::LOCKED);
        }
        else if (state == MissileState::LOCKED && timeInState >= lockTime)
        {
            ChangeState(MissileState::FLYING);
        }

        switch (state)
        {
        case MissileState::WAITING:
            break;
        case MissileState::WARNING:
            position = Point{.x = player.x + warningAhead, .y = player.y + player.height / 2.0f};
            break;
        case MissileState::LOCKED:
            position.x = player.x + warningAhead;
            break;
        case MissileState::FLYING:
            position.x -= speed * deltaTime;
            break;
        }
    }

    bool Missile::Touches(const Box& box) const
    {
        const auto rocket = GetBounds();
        const auto overlapsX = rocket.x < box.x + box.width && box.x < rocket.x + rocket.width;
        const auto overlapsY = rocket.y < box.y + box.height && box.y < rocket.y + rocket.height;
        return state == MissileState::FLYING && overlapsX && overlapsY;
    }

    Box Missile::GetBounds() const
    {
        return Box{
            .x = position.x - width / 2.0f,
            .y = position.y - height / 2.0f,
            .width = width,
            .height = height
        };
    }

    std::vector<Sprite> Missile::GetSprites(const float time) const
    {
        if (state != MissileState::FLYING)
        {
            return {};
        }
        return {Sprite{.sheet = Sheet::HORSESHOE, .cell = horseshoe.CellAt(horseshoeCell, time), .center = position}};
    }

    Missile::Missile(const float triggerX)
        : triggerX{triggerX},
          position{.x = triggerX + warningAhead, .y = world::height / 2.0f}
    {
    }

    void Missile::ChangeState(const MissileState next)
    {
        state = next;
        timeInState = 0.0f;
    }
}
