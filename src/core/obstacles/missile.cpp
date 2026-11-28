module carrotRide.missile;

import carrotRide.config;
import carrotRide.geometry;
import carrotRide.obstacle;

namespace carrotRide
{
    void Missile::Update(const float deltaTime, const Box& player)
    {
        timeInState += deltaTime;
        if (state == MissileState::WAITING && player.x >= triggerX)
        {
            ChangeState(MissileState::WARNING);
        }
        else if (state == MissileState::WARNING && timeInState >= config::missile::warningTime)
        {
            ChangeState(MissileState::LOCKED);
        }
        else if (state == MissileState::LOCKED && timeInState >= config::missile::lockTime)
        {
            ChangeState(MissileState::FLYING);
        }

        switch (state)
        {
        case MissileState::WAITING:
            break;
        case MissileState::WARNING:
            position = Point{.x = player.x + config::missile::warningAhead, .y = player.y + player.height / 2.0f};
            break;
        case MissileState::LOCKED:
            position.x = player.x + config::missile::warningAhead;
            break;
        case MissileState::FLYING:
            position.x -= config::missile::speed * deltaTime;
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
            .x = position.x - config::missile::width / 2.0f,
            .y = position.y - config::missile::height / 2.0f,
            .width = config::missile::width,
            .height = config::missile::height
        };
    }

    Missile::Missile(const float triggerX)
        : triggerX{triggerX},
          position{.x = triggerX + config::missile::warningAhead, .y = config::world::height / 2.0f}
    {
    }

    void Missile::ChangeState(const MissileState next)
    {
        state = next;
        timeInState = 0.0f;
    }
}
