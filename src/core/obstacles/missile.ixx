export module carrotRide.missile;

import std;
import carrotRide.geometry;
import carrotRide.obstacle;
import carrotRide.sprite;

export namespace carrotRide
{
    enum class MissileState
    {
        WAITING,
        WARNING,
        LOCKED,
        FLYING
    };

    class Missile : public Obstacle
    {
    public:
        static constexpr float width{68.0f};
        static constexpr float height{68.0f};
        static constexpr float warningAhead{1040.0f};
        static constexpr float warningTime{1.0f};
        static constexpr float lockTime{0.3f};
        static constexpr float speed{1200.0f};

        void Update(float deltaTime, const Box& player) override;
        bool Touches(const Box& box) const override;
        Box GetBounds() const override;
        std::vector<Sprite> GetSprites(float time) const override;

        inline MissileState GetState() const { return state; }
        inline Point GetPosition() const { return position; }

        explicit Missile(float triggerX, Sheet sheet = Sheet::HORSESHOE);

    private:
        void ChangeState(MissileState next);

        float triggerX;
        Sheet sheet;
        MissileState state{MissileState::WAITING};
        float timeInState{0.0f};
        Point position;
    };
}
