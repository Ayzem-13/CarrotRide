module carrotRide.player;

import std;
import carrotRide.geometry;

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

    void Player::Move(const float deltaTime, const float acceleration)
    {
        x += speed * deltaTime;
        y += velocityY * deltaTime + acceleration * deltaTime * deltaTime / 2.0f;
        velocityY += acceleration * deltaTime;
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
