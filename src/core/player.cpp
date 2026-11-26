module carrotRide.player;

import std;
import carrotRide.config;

namespace carrotRide
{
    void Player::Update(const float deltaTime, const Jetpack jetpack)
    {
        const auto acceleration = jetpack == Jetpack::ON
                                      ? config::player::gravity - config::player::jetpackThrust
                                      : config::player::gravity;

        x += config::player::runSpeed * deltaTime;
        y += velocityY * deltaTime + acceleration * deltaTime * deltaTime / 2.0f;
        velocityY += acceleration * deltaTime;

        if (y <= config::player::ceilingY || y >= config::player::floorY)
        {
            y = std::clamp(y, config::player::ceilingY, config::player::floorY);
            velocityY = 0.0f;
        }
    }
}
