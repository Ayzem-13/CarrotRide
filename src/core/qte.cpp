module carrotRide.qte;

import std;

namespace carrotRide
{
    namespace
    {
        constexpr int lastDirection{std::to_underlying(Arrow::DOWN)};
    }

    QteResult Qte::Update(const float deltaTime)
    {
        if (result != QteResult::NONE)
        {
            pauseLeft -= deltaTime;
            if (pauseLeft <= 0.0f)
            {
                Deal();
            }
            return QteResult::NONE;
        }
        timeLeft = std::max(timeLeft - deltaTime, 0.0f);
        if (timeLeft > 0.0f)
        {
            return QteResult::NONE;
        }
        Finish(QteResult::FAILURE);
        return result;
    }

    QteResult Qte::Press(const Arrow arrow)
    {
        if (result != QteResult::NONE)
        {
            return QteResult::NONE;
        }
        if (arrow != arrows.at(typed))
        {
            Finish(QteResult::FAILURE);
        }
        else if (++typed == length)
        {
            Finish(QteResult::SUCCESS);
        }
        return result;
    }

    ArrowMark Qte::MarkOf(const int slot) const
    {
        if (slot < typed)
        {
            return ArrowMark::DONE;
        }
        return slot == typed && result == QteResult::FAILURE ? ArrowMark::WRONG : ArrowMark::TO_TYPE;
    }

    float Qte::GetTimeShare() const
    {
        return timeLeft / timeLimit;
    }

    Qte::Qte(const unsigned int seed) : random{seed}
    {
        Deal();
    }

    void Qte::Deal()
    {
        std::ranges::generate(arrows, [&]
        {
            return static_cast<Arrow>(std::uniform_int_distribution{0, lastDirection}(random));
        });
        typed = 0;
        timeLeft = timeLimit;
        result = QteResult::NONE;
    }

    void Qte::Finish(const QteResult ending)
    {
        result = ending;
        pauseLeft = pauseSeconds;
    }
}
