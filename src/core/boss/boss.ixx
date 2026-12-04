export module carrotRide.boss;

import std;
import carrotRide.geometry;
import carrotRide.player;
import carrotRide.qte;
import carrotRide.sprite;

export namespace carrotRide
{
    enum class BossState
    {
        WAITING,
        ARRIVING,
        HOVERING,
        LEAVING,
        FALLING,
        GONE
    };

    class Boss
    {
    public:
        static constexpr int firstMetres{800};
        static constexpr int returnMetres{500};
        static constexpr Point cell{.x = 64.0f, .y = 64.0f};
        static constexpr float arriveSeconds{1.5f};
        static constexpr float hoverSeconds{20.0f};
        static constexpr float leaveSeconds{1.5f};
        static constexpr float announceSeconds{2.5f};
        static constexpr float defeatSeconds{3.0f};
        static constexpr float hoverAhead{860.0f};
        static constexpr int maxHealth{100};
        static constexpr int minDamage{15};
        static constexpr int maxDamage{25};
        static constexpr int healing{10};
        static constexpr int heroineLives{3};
        static constexpr float hurtSeconds{0.4f};
        static constexpr float throwEvery{3.0f};
        static constexpr float throwRelease{0.3f};

        float ArrivalX(int bonusMetres) const;
        void Start();
        void ComeBack(int distance);
        std::optional<int> MetresBeforeReturn(int distance) const;
        std::optional<Point> Update(float deltaTime);
        void Hit(int damage);
        void LandHorseshoe();
        std::optional<int> Type(Arrow arrow);
        std::optional<Sprite> GetSprite(float playerX) const;
        bool IsPresent() const;
        bool IsAnnouncing() const;
        bool IsAnnouncingDefeat() const;
        bool IsFighting() const;
        Point GetTarget() const;

        inline BossState GetState() const { return state; }
        inline int GetHealth() const { return health; }
        inline bool IsBeaten() const { return health == 0; }
        inline int GetHeroineLives() const { return heroineLivesLeft; }
        inline float GetTrail() const { return trail; }
        inline const Qte& GetQte() const { return qte; }

        explicit Boss(unsigned int seed, Sheet sheet = Sheet::RIVAL);

    private:
        std::optional<Point> Fight(float deltaTime);
        void StartThrow();
        Point OffsetAt() const;
        Box CurrentCell() const;

        Sheet sheet;
        BossState state{BossState::WAITING};
        float stateTime{0.0f};
        float time{0.0f};
        float sinceDefeat{0.0f};
        int health{maxHealth};
        int heroineLivesLeft{heroineLives};
        float sinceHit{hurtSeconds};
        float trail{maxHealth};
        Qte qte;
        int arrivalMetres{firstMetres};
        bool comingBack{false};
        std::optional<float> throwTime{};
        float sinceThrow{0.0f};
    };
}
