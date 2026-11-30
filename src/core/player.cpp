module carrotRide.player;

import std;
import carrotRide.config;
import carrotRide.geometry;

namespace carrotRide
{
    void Player::Update(const float deltaTime, const Jetpack jetpack)
    {
        this->jetpack = jetpack;
        const auto acceleration = jetpack == Jetpack::ON
                                      ? config::player::gravity - config::player::jetpackThrust
                                      : config::player::gravity;

        Move(deltaTime, acceleration);
        speed = std::min(speed + config::player::runAcceleration * deltaTime, config::player::maxRunSpeed);

        if (y <= config::player::ceilingY || y >= config::player::floorY)
        {
            y = std::clamp(y, config::player::ceilingY, config::player::floorY);
            velocityY = 0.0f;
        }
    }

    void Player::Crash()
    {
        velocityY = -config::crash::kick;
    }

    void Player::Tumble(const float deltaTime)
    {
        Move(deltaTime, config::player::gravity);

        if (y <= config::player::ceilingY)
        {
            y = config::player::ceilingY;
            velocityY = 0.0f;
        }
        if (y >= config::player::floorY)
        {
            const auto bounceSpeed = velocityY * config::crash::bounce;
            y = config::player::floorY;
            velocityY = bounceSpeed >= config::crash::minBounceSpeed ? -bounceSpeed : 0.0f;
            speed = std::max(speed - config::crash::friction * deltaTime, 0.0f);
        }
    }

    bool Player::IsStopped() const
    {
        return speed == 0.0f && IsOnFloor();
    }

    bool Player::IsOnFloor() const
    {
        return y == config::player::floorY && velocityY == 0.0f;
    }

    Box Player::GetBox() const
    {
        return Box{.x = x, .y = y, .width = config::player::width, .height = config::player::height};
    }

    void Player::Move(const float deltaTime, const float acceleration)
    {
        x += speed * deltaTime;
        y += velocityY * deltaTime + acceleration * deltaTime * deltaTime / 2.0f;
        velocityY += acceleration * deltaTime;
    }

    float TimeToShift(const float height)
    {
        constexpr auto acceleration = std::min(config::player::gravity,
                                               config::player::jetpackThrust - config::player::gravity);
        return 2.0f * std::sqrt(height / acceleration);
    }

    float RunSpeedAt(const float x)
    {
        const auto squaredSpeed = config::player::runSpeed * config::player::runSpeed
                                  + 2.0f * config::player::runAcceleration * (x - config::player::startX);
        return std::min(std::sqrt(squaredSpeed), config::player::maxRunSpeed);
    }
}
