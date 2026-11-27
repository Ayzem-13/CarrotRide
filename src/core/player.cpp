module carrotRide.player;

import std;
import carrotRide.config;
import carrotRide.obstacle;

namespace carrotRide
{
    void Player::Update(const float deltaTime, const Jetpack jetpack)
    {
        const auto acceleration = jetpack == Jetpack::ON
                                      ? config::player::gravity - config::player::jetpackThrust
                                      : config::player::gravity;

        x += speed * deltaTime;
        speed = std::min(speed + config::player::runAcceleration * deltaTime, config::player::maxRunSpeed);
        y += velocityY * deltaTime + acceleration * deltaTime * deltaTime / 2.0f;
        velocityY += acceleration * deltaTime;

        if (y <= config::player::ceilingY || y >= config::player::floorY)
        {
            y = std::clamp(y, config::player::ceilingY, config::player::floorY);
            velocityY = 0.0f;
        }
    }

    bool Player::Touches(const Obstacle& obstacle) const
    {
        return obstacle.Touches(GetBox());
    }

    Box Player::GetBox() const
    {
        return Box{.x = x, .y = y, .width = config::player::size, .height = config::player::size};
    }
}
