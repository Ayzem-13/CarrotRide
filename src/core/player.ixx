export module carrotRide.player;

import std;
import carrotRide.config;

export namespace carrotRide
{
    enum class Jetpack
    {
        OFF,
        ON
    };

    class Player
    {
    public:
        void Update(const float deltaTime, const Jetpack jetpack)
        {
            const auto acceleration = jetpack == Jetpack::ON
                                          ? config::player::gravity - config::player::jetpackThrust
                                          : config::player::gravity;

            y += velocityY * deltaTime + acceleration * deltaTime * deltaTime / 2.0f;
            velocityY += acceleration * deltaTime;

            if (y <= config::player::ceilingY || y >= config::player::floorY)
            {
                y = std::clamp(y, config::player::ceilingY, config::player::floorY);
                velocityY = 0.0f;
            }
        }

        float GetX() const { return config::player::startX; }
        float GetY() const { return y; }

    private:
        float y{config::player::startY};
        float velocityY{0.0f};
    };
}
