export module carrotRide.shot;

import std;
import carrotRide.geometry;
import carrotRide.sprite;

export namespace carrotRide
{
    enum class ShotKind
    {
        CARROT,
        HORSESHOE
    };

    class Shot
    {
    public:
        static constexpr float carrotSpeed{2200.0f};
        static constexpr float horseshoeSpeed{900.0f};
        static constexpr float burstSeconds{0.24f};

        void Update(float deltaTime, Point target);
        void Burst();
        bool IsFlying() const;
        bool HasArrived() const;
        bool IsOver() const;
        Sprite GetSprite(float playerX) const;

        inline ShotKind GetKind() const { return kind; }
        inline Point GetOffset() const { return offset; }
        inline int GetDamage() const { return damage; }

        Shot(ShotKind kind, Sheet sheet, Point from, Point toward, int damage = 0);

    private:
        ShotKind kind;
        Sheet sheet;
        Point offset;
        Point velocity;
        int damage;
        float age{0.0f};
        bool arrived{false};
        std::optional<float> burstAge{};
    };
}
