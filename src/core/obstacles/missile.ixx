export module carrotRide.missile;

import carrotRide.geometry;
import carrotRide.obstacle;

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
        void Update(float deltaTime, const Box& player) override;
        bool Touches(const Box& box) const override;
        Box GetBounds() const override;

        inline MissileState GetState() const { return state; }
        inline Point GetPosition() const { return position; }

        explicit Missile(float triggerX);

    private:
        void ChangeState(MissileState next);

        float triggerX;
        MissileState state{MissileState::WAITING};
        float timeInState{0.0f};
        Point position;
    };
}
