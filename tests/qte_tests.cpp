#include <catch2/catch_all.hpp>

import std;
import carrotRide.qte;

using namespace carrotRide;

namespace
{
    constexpr unsigned int seed{42};
    constexpr float timeStep{0.005f};

    void Wait(Qte& qte, const float seconds)
    {
        const auto steps = static_cast<int>(std::round(seconds / timeStep));
        for (auto step = 0; step < steps; ++step)
        {
            qte.Update(timeStep);
        }
    }

    Arrow OtherThan(const Arrow arrow)
    {
        return static_cast<Arrow>((std::to_underlying(arrow) + 1) % 4);
    }

    std::vector<ArrowMark> Marks(const Qte& qte)
    {
        return std::views::iota(0, Qte::length)
               | std::views::transform([&](const int slot) { return qte.MarkOf(slot); })
               | std::ranges::to<std::vector>();
    }
}

TEST_CASE("Le QTE tire quatre fleches a taper avant la fin de sa barre de temps", "[Qte]")
{
    const auto qte = Qte{seed};
    REQUIRE(Qte::length == 4);
    REQUIRE(qte.GetArrows().size() == 4);
    REQUIRE(std::ranges::all_of(Marks(qte), [](const ArrowMark mark) { return mark == ArrowMark::TO_TYPE; }));
    REQUIRE(qte.GetTimeShare() == 1.0f);
}

TEST_CASE("Taper les quatre fleches dans l'ordre reussit le QTE", "[Qte]")
{
    auto qte = Qte{seed};
    const auto arrows = qte.GetArrows();
    for (const auto slot : std::views::iota(0, Qte::length - 1))
    {
        REQUIRE(qte.Press(arrows.at(slot)) == QteResult::NONE);
        REQUIRE(qte.MarkOf(slot) == ArrowMark::DONE);
        REQUIRE(qte.MarkOf(slot + 1) == ArrowMark::TO_TYPE);
    }
    REQUIRE(qte.Press(arrows.back()) == QteResult::SUCCESS);
    REQUIRE(std::ranges::all_of(Marks(qte), [](const ArrowMark mark) { return mark == ArrowMark::DONE; }));
}

TEST_CASE("Une mauvaise fleche rate le QTE et passe au rouge", "[Qte]")
{
    auto qte = Qte{seed};
    const auto arrows = qte.GetArrows();
    REQUIRE(qte.Press(arrows.at(0)) == QteResult::NONE);
    REQUIRE(qte.Press(OtherThan(arrows.at(1))) == QteResult::FAILURE);
    REQUIRE(Marks(qte) == std::vector{ArrowMark::DONE, ArrowMark::WRONG, ArrowMark::TO_TYPE, ArrowMark::TO_TYPE});
}

TEST_CASE("La barre se vide avec le temps et le QTE est rate quand elle est vide", "[Qte]")
{
    auto qte = Qte{seed};
    Wait(qte, Qte::timeLimit / 2.0f);
    REQUIRE(qte.GetTimeShare() == Catch::Approx(0.5f).margin(0.01f));
    REQUIRE(qte.MarkOf(0) == ArrowMark::TO_TYPE);
    Wait(qte, Qte::timeLimit / 2.0f + 0.01f);
    REQUIRE(qte.GetTimeShare() == 0.0f);
    REQUIRE(qte.MarkOf(0) == ArrowMark::WRONG);
    REQUIRE(qte.Press(qte.GetArrows().at(0)) == QteResult::NONE);
}

TEST_CASE("Apres un QTE, une nouvelle suite arrive apres une courte pause qui ignore les touches", "[Qte]")
{
    auto qte = Qte{seed};
    REQUIRE(qte.Press(OtherThan(qte.GetArrows().at(0))) == QteResult::FAILURE);
    Wait(qte, Qte::pauseSeconds - 0.1f);
    REQUIRE(qte.Press(qte.GetArrows().at(0)) == QteResult::NONE);
    REQUIRE(qte.MarkOf(0) == ArrowMark::WRONG);
    Wait(qte, 0.2f);
    REQUIRE(qte.MarkOf(0) == ArrowMark::TO_TYPE);
    REQUIRE(qte.GetTimeShare() == Catch::Approx(1.0f - 0.1f / Qte::timeLimit).margin(0.01f));
}

TEST_CASE("Les suites de fleches sont tirees au hasard parmi les quatre directions", "[Qte]")
{
    auto qte = Qte{seed};
    auto suites = std::set<std::array<Arrow, Qte::length>>{};
    auto directions = std::set<Arrow>{};
    for (auto deal = 0; deal < 20; ++deal)
    {
        suites.insert(qte.GetArrows());
        directions.insert(qte.GetArrows().begin(), qte.GetArrows().end());
        qte.Press(OtherThan(qte.GetArrows().at(0)));
        Wait(qte, Qte::pauseSeconds + 0.1f);
    }
    REQUIRE(suites.size() > 10);
    REQUIRE(directions.size() == 4);
}
