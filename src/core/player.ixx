export module carrotRide.player;

import carrotRide.config;
import carrotRide.obstacle;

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
        Box GetBox() const;

        inline float GetX() const { return x; }
        inline float GetY() const { return y; }
        inline float GetSpeed() const { return speed; }
        inline float GetVelocityY() const { return velocityY; }

    private:
        float x{config::player::startX};
        float y{config::player::floorY};
        float speed{config::player::runSpeed};
        float velocityY{0.0f};
    };

    float TimeToShift(float height);
    float RunSpeedAt(float x);
}
