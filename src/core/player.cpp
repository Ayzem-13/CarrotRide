module carrotRide.player;

import std;
import carrotRide.geometry;
import carrotRide.sprite;

namespace carrotRide
{
    namespace
    {
        constexpr float gravity{1800.0f};
        constexpr float jetpackThrust{3600.0f};
        constexpr float runAcceleration{6.0f};

        namespace crash
        {
            constexpr float kick{600.0f};
            constexpr float bounce{0.5f};
            constexpr float minBounceSpeed{100.0f};
            constexpr float friction{400.0f};
        }

        constexpr Point cell{.x = 64.0f, .y = 64.0f};
        constexpr Point torso{.x = 41.5f, .y = 32.0f};

        namespace animation
        {
            constexpr Animation run{.row = 0, .frameCount = 8, .frameTime = 0.08f};
            constexpr Animation fly{.row = 2, .frameCount = 8, .frameTime = 0.08f};
            constexpr Animation fall{.row = 3, .frameCount = 4, .frameTime = 0.1f};
            constexpr Animation tumble{.row = 6, .frameCount = 3, .frameTime = 0.1f};
            constexpr Animation stunned{.row = 6, .firstFrame = 3, .frameCount = 1, .frameTime = 1.0f};
        }
    }

    void Player::Update(const float deltaTime, const Jetpack jetpack)
    {
        this->jetpack = jetpack;
        const auto acceleration = jetpack == Jetpack::ON ? gravity - jetpackThrust : gravity;

        Move(deltaTime, acceleration);
        speed = std::min(speed + runAcceleration * deltaTime, maxRunSpeed);

        if (y <= ceilingY || y >= floorY)
        {
            y = std::clamp(y, ceilingY, floorY);
            velocityY = 0.0f;
        }
    }

    void Player::Crash()
    {
        crashed = true;
        velocityY = -crash::kick;
    }

    void Player::Tumble(const float deltaTime)
    {
        Move(deltaTime, gravity);

        if (y <= ceilingY)
        {
            y = ceilingY;
            velocityY = 0.0f;
        }
        if (y >= floorY)
        {
            const auto bounceSpeed = velocityY * crash::bounce;
            y = floorY;
            velocityY = bounceSpeed >= crash::minBounceSpeed ? -bounceSpeed : 0.0f;
            speed = std::max(speed - crash::friction * deltaTime, 0.0f);
        }
    }

    bool Player::IsStopped() const
    {
        return speed == 0.0f && IsOnFloor();
    }

    bool Player::IsOnFloor() const
    {
        return y == floorY && velocityY == 0.0f;
    }

    Box Player::GetBox() const
    {
        return Box{.x = x, .y = y, .width = width, .height = height};
    }

    Sprite Player::GetSprite(const float time) const
    {
        return Sprite{
            .sheet = Sheet::PLAYER,
            .cell = CurrentAnimation().CellAt(cell, time),
            .center = Point{.x = x + width / 2.0f + (cell.x / 2.0f - torso.x) * Sprite::scale,
                            .y = y + height / 2.0f + (cell.y / 2.0f - torso.y) * Sprite::scale}
        };
    }

    void Player::Move(const float deltaTime, const float acceleration)
    {
        x += speed * deltaTime;
        y += velocityY * deltaTime + acceleration * deltaTime * deltaTime / 2.0f;
        velocityY += acceleration * deltaTime;
    }

    const Animation& Player::CurrentAnimation() const
    {
        if (crashed)
        {
            return IsOnFloor() ? animation::stunned : animation::tumble;
        }
        if (jetpack == Jetpack::ON)
        {
            return animation::fly;
        }
        if (IsOnFloor())
        {
            return animation::run;
        }
        return animation::fall;
    }

    float TimeToShift(const float height)
    {
        constexpr auto acceleration = std::min(gravity, jetpackThrust - gravity);
        return 2.0f * std::sqrt(height / acceleration);
    }

    float RunSpeedAt(const float x)
    {
        const auto squaredSpeed = Player::runSpeed * Player::runSpeed
                                  + 2.0f * runAcceleration * (x - Player::startX);
        return std::min(std::sqrt(squaredSpeed), Player::maxRunSpeed);
    }
}
