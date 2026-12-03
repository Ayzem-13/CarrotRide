export module carrotRide.qte;

import std;

export namespace carrotRide
{
    enum class Arrow
    {
        LEFT,
        UP,
        RIGHT,
        DOWN
    };

    enum class ArrowMark
    {
        TO_TYPE,
        DONE,
        WRONG
    };

    enum class QteResult
    {
        NONE,
        SUCCESS,
        FAILURE
    };

    class Qte
    {
    public:
        static constexpr int length{4};
        static constexpr float timeLimit{3.0f};
        static constexpr float pauseSeconds{0.5f};

        void Deal();
        QteResult Update(float deltaTime);
        QteResult Press(Arrow arrow);
        ArrowMark MarkOf(int slot) const;
        float GetTimeShare() const;

        inline const std::array<Arrow, length>& GetArrows() const { return arrows; }

        explicit Qte(unsigned int seed);

    private:
        void Finish(QteResult ending);

        std::mt19937 random;
        std::array<Arrow, length> arrows{};
        int typed{0};
        float timeLeft{timeLimit};
        QteResult result{QteResult::NONE};
        float pauseLeft{0.0f};
    };
}
