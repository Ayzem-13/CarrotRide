export module carrotRide.player;

import carrotRide.config;

export namespace carrotRide
{
    class Player
    {
    public:
        void Update(const float deltaTime)
        {
            y += velocityY * deltaTime + config::player::gravity * deltaTime * deltaTime / 2.0f;
            velocityY += config::player::gravity * deltaTime;

            if (y >= config::player::floorY)
            {
                y = config::player::floorY;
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
