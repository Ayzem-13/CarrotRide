export module carrotRide.player;

import carrotRide.config;
import carrotRide.level;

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
        void Update(float deltaTime, Jetpack jetpack);
        bool Touches(const Obstacle& obstacle) const;

        inline float GetX() const { return x; }
        inline float GetY() const { return y; }

    private:
        float x{config::player::startX};
        float y{config::player::startY};
        float velocityY{0.0f};
    };
}
