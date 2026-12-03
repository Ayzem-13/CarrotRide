export module carrotRide.boss;

import std;
import carrotRide.geometry;
import carrotRide.player;
import carrotRide.sprite;

export namespace carrotRide
{
    enum class BossState
    {
        WAITING,
        ARRIVING,
        HOVERING,
        LEAVING,
        GONE
    };

    class Boss
    {
    public:
        static constexpr float fromX{Player::startX + world::MetresToPixels(800.0f)};
        static constexpr Point cell{.x = 64.0f, .y = 64.0f};
        static constexpr float arriveSeconds{1.5f};
        static constexpr float hoverSeconds{6.0f};
        static constexpr float leaveSeconds{1.5f};
        static constexpr float announceSeconds{2.5f};
        static constexpr float hoverAhead{860.0f};

        static float ArrivalX(int bonusMetres);

        void Start();
        void Update(float deltaTime);
        std::optional<Sprite> GetSprite(float playerX) const;
        bool IsAnnouncing() const;

        inline BossState GetState() const { return state; }

    private:
        Point OffsetAt() const;

        BossState state{BossState::WAITING};
        float stateTime{0.0f};
        float time{0.0f};
    };
}
