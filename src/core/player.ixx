export module carrotRide.player;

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
        void Update(float deltaTime, Jetpack jetpack);

        inline float GetX() const { return config::player::startX; }
        inline float GetY() const { return y; }

    private:
        float y{config::player::startY};
        float velocityY{0.0f};
    };
}
