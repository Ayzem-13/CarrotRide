export module carrotRide.player;

import std;
import carrotRide.geometry;
import carrotRide.sprite;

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
        static constexpr float width{110.0f};
        static constexpr float height{116.0f};
        static constexpr float startX{200.0f};
        static constexpr float ceilingY{world::wallThickness};
        static constexpr float floorY{world::height - world::wallThickness - height};
        static constexpr float runSpeed{400.0f};
        static constexpr float maxRunSpeed{800.0f};
        static constexpr float throwRelease{0.26f};
        static constexpr float stunSeconds{1.0f};
        static constexpr float earthGravity{1800.0f};

        void Update(float deltaTime, Jetpack jetpack);
        void Crash();
        void Tumble(float deltaTime);
        void Attack();
        void Recoil();
        bool IsStunned() const;
        Point GetHand() const;
        bool IsStopped() const;
        bool IsOnFloor() const;
        Box GetBox() const;
        Sprite GetSprite(float time) const;

        inline float GetX() const { return x; }
        inline float GetY() const { return y; }
        inline float GetSpeed() const { return speed; }
        inline float GetVelocityY() const { return velocityY; }
        inline Jetpack GetJetpack() const { return jetpack; }

        explicit Player(Sheet sheet = Sheet::PLAYER, float gravity = earthGravity);

    private:
        void Move(float deltaTime, float acceleration);
        const Animation& CurrentAnimation() const;
        Box CurrentCell(float time) const;

        Sheet sheet;
        float gravity;
        float x{startX};
        float y{floorY};
        float speed{runSpeed};
        float velocityY{0.0f};
        Jetpack jetpack{Jetpack::OFF};
        bool crashed{false};
        std::optional<float> attackTime{};
        std::optional<float> recoilTime{};
    };

    float TimeToShift(float height, float gravity);
    float RunSpeedAt(float x);
}
