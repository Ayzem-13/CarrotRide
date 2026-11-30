export module carrotRide.player;

import carrotRide.config;
import carrotRide.geometry;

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
        void Crash();
        void Tumble(float deltaTime);
        bool IsStopped() const;
        bool IsOnFloor() const;
        Box GetBox() const;

        inline float GetX() const { return x; }
        inline float GetY() const { return y; }
        inline float GetSpeed() const { return speed; }
        inline float GetVelocityY() const { return velocityY; }
        inline Jetpack GetJetpack() const { return jetpack; }

    private:
        void Move(float deltaTime, float acceleration);

        float x{config::player::startX};
        float y{config::player::floorY};
        float speed{config::player::runSpeed};
        float velocityY{0.0f};
        Jetpack jetpack{Jetpack::OFF};
    };

    float TimeToShift(float height);
    float RunSpeedAt(float x);
}
