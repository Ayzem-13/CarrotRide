#include <catch2/catch_all.hpp>

import std;
import carrotRide.boss;
import carrotRide.game;
import carrotRide.geometry;
import carrotRide.player;
import carrotRide.qte;
import carrotRide.sprite;

using namespace carrotRide;

namespace
{
    constexpr auto timeStep = std::chrono::duration<float>{Game::timeStep}.count();
    constexpr auto playerX = Player::startX + world::MetresToPixels(static_cast<float>(Boss::firstMetres));
    constexpr unsigned int seed{42};

    void Wait(Boss& boss, const float seconds)
    {
        const auto steps = static_cast<int>(std::round(seconds / timeStep));
        for (auto step = 0; step < steps; ++step)
        {
            boss.Update(timeStep);
        }
    }

    void WaitFor(Boss& boss, const BossState state)
    {
        const auto steps = static_cast<int>(60.0f / timeStep);
        for (auto step = 0; step < steps && boss.GetState() != state; ++step)
        {
            boss.Update(timeStep);
        }
        REQUIRE(boss.GetState() == state);
    }

    std::optional<int> TypeQte(Boss& boss)
    {
        const auto arrows = boss.GetQte().GetArrows();
        auto damage = std::optional<int>{};
        for (const auto arrow : arrows)
        {
            damage = boss.Type(arrow);
        }
        return damage;
    }

    void KeepTyping(Boss& boss)
    {
        if (boss.GetQte().MarkOf(0) == ArrowMark::TO_TYPE)
        {
            TypeQte(boss);
        }
    }

    float ScreenLeftOf(const Sprite& sprite)
    {
        return sprite.center.x - sprite.cell.width * Sprite::scale / 2.0f - (playerX - Player::startX);
    }
}

TEST_CASE("La rivale arrive a 800 m au compteur meme avec les metres bonus du live", "[Boss]")
{
    const auto boss = Boss{seed};
    REQUIRE(Boss::firstMetres == 800);
    for (const auto bonusMetres : {0, 5, 135})
    {
        const auto trackMetres = (boss.ArrivalX(bonusMetres) - Player::startX) / world::pixelsPerMeter;
        REQUIRE(static_cast<int>(trackMetres) + bonusMetres == 800);
    }
}

TEST_CASE("La rivale attend son heure, cachee", "[Boss]")
{
    auto boss = Boss{seed};
    Wait(boss, 10.0f);
    REQUIRE(boss.GetState() == BossState::WAITING);
    REQUIRE_FALSE(boss.GetSprite(playerX).has_value());
    REQUIRE_FALSE(boss.IsAnnouncing());
}

TEST_CASE("La rivale arrive par la droite de l'ecran puis plane face a la joueuse", "[Boss]")
{
    auto boss = Boss{seed};
    boss.Start();
    REQUIRE(boss.GetState() == BossState::ARRIVING);
    const auto entering = boss.GetSprite(playerX);
    REQUIRE(entering.has_value());
    REQUIRE(entering->sheet == Sheet::RIVAL);
    REQUIRE(ScreenLeftOf(*entering) >= world::width);
    Wait(boss, Boss::arriveSeconds / 2.0f);
    const auto halfway = boss.GetSprite(playerX);
    REQUIRE(ScreenLeftOf(*halfway) < world::width);
    REQUIRE(halfway->center.x < entering->center.x);
    Wait(boss, Boss::arriveSeconds / 2.0f + 0.1f);
    REQUIRE(boss.GetState() == BossState::HOVERING);
    auto lowest = 0.0f;
    auto highest = world::height;
    for (auto step = 0; step < 400; ++step)
    {
        boss.Update(timeStep);
        const auto sprite = boss.GetSprite(playerX);
        REQUIRE(sprite->center.x == playerX + Boss::hoverAhead);
        REQUIRE(sprite->center.y - sprite->cell.height * Sprite::scale / 2.0f >= Player::ceilingY);
        REQUIRE(sprite->center.y + sprite->cell.height * Sprite::scale / 2.0f <= Player::floorY + Player::height);
        lowest = std::max(lowest, sprite->center.y);
        highest = std::min(highest, sprite->center.y);
    }
    REQUIRE(lowest - highest > 20.0f);
}

TEST_CASE("BOSS ! s'affiche pendant l'arrivee de la rivale", "[Boss]")
{
    auto boss = Boss{seed};
    boss.Start();
    REQUIRE(boss.IsAnnouncing());
    Wait(boss, Boss::announceSeconds - 0.1f);
    REQUIRE(boss.IsAnnouncing());
    Wait(boss, 0.2f);
    REQUIRE_FALSE(boss.IsAnnouncing());
}

TEST_CASE("En partant, la rivale se retourne une seule fois et s'envole sans redescendre", "[Boss]")
{
    auto boss = Boss{seed};
    boss.Start();
    WaitFor(boss, BossState::LEAVING);
    auto columns = std::vector<int>{};
    auto heights = std::vector<float>{};
    while (boss.GetState() == BossState::LEAVING)
    {
        const auto sprite = boss.GetSprite(playerX);
        columns.push_back(static_cast<int>(sprite->cell.x / Boss::cell.x));
        heights.push_back(sprite->center.y);
        boss.Update(timeStep);
    }
    REQUIRE(columns.front() == 0);
    REQUIRE(columns.back() == 3);
    REQUIRE(std::ranges::is_sorted(columns));
    REQUIRE(std::ranges::is_sorted(heights, std::ranges::greater{}));
}

TEST_CASE("En attendant le combat, la rivale repart en haut a droite puis disparait", "[Boss]")
{
    auto boss = Boss{seed};
    boss.Start();
    Wait(boss, Boss::arriveSeconds + Boss::hoverSeconds + 0.1f);
    REQUIRE(boss.GetState() == BossState::LEAVING);
    const auto leaving = boss.GetSprite(playerX);
    REQUIRE(leaving->cell.y == 3.0f * Boss::cell.y);
    Wait(boss, Boss::leaveSeconds - 0.2f);
    const auto later = boss.GetSprite(playerX);
    REQUIRE(later->center.x > leaving->center.x);
    REQUIRE(later->center.y < leaving->center.y);
    Wait(boss, 0.3f);
    REQUIRE(boss.GetState() == BossState::GONE);
    REQUIRE_FALSE(boss.GetSprite(playerX).has_value());
}

TEST_CASE("La rivale a 100 % de vie et n'en perd qu'aux coups pendant le combat", "[Boss]")
{
    auto boss = Boss{seed};
    REQUIRE(Boss::maxHealth == 100);
    REQUIRE(boss.GetHealth() == Boss::maxHealth);
    boss.Start();
    boss.Hit(10);
    REQUIRE(boss.GetHealth() == Boss::maxHealth);
    WaitFor(boss, BossState::HOVERING);
    boss.Hit(10);
    REQUIRE(boss.GetHealth() == 90);
    boss.Hit(500);
    REQUIRE(boss.GetHealth() == 0);
}

TEST_CASE("Touchee, la rivale clignote en blanc puis reprend son vol", "[Boss]")
{
    auto boss = Boss{seed};
    boss.Start();
    WaitFor(boss, BossState::HOVERING);
    boss.Hit(10);
    const auto hurt = boss.GetSprite(playerX);
    REQUIRE(hurt->cell.y == 2.0f * Boss::cell.y);
    REQUIRE(hurt->cell.x == 0.0f);
    Wait(boss, Boss::hurtSeconds + 0.05f);
    REQUIRE(boss.GetSprite(playerX)->cell.y == 0.0f);
}

TEST_CASE("La barre de vie garde une trainee des degats qui se vide ensuite", "[Boss]")
{
    auto boss = Boss{seed};
    boss.Start();
    WaitFor(boss, BossState::HOVERING);
    REQUIRE(boss.GetTrail() == 100.0f);
    boss.Hit(20);
    Wait(boss, 0.1f);
    REQUIRE(boss.GetHealth() == 80);
    REQUIRE(boss.GetTrail() == 100.0f);
    Wait(boss, 1.0f);
    REQUIRE(boss.GetTrail() == 80.0f);
}

TEST_CASE("Quand la joueuse est touchee, la rivale regagne 10 % sans depasser 100 %", "[Boss]")
{
    auto boss = Boss{seed};
    boss.Start();
    boss.LandHorseshoe();
    WaitFor(boss, BossState::HOVERING);
    REQUIRE(Boss::healing == 10);
    boss.Hit(15);
    boss.Type(boss.GetQte().GetArrows().at(0));
    REQUIRE(boss.GetQte().MarkOf(0) == ArrowMark::DONE);
    boss.LandHorseshoe();
    REQUIRE(boss.GetHealth() == 95);
    REQUIRE(boss.GetQte().MarkOf(0) == ArrowMark::TO_TYPE);
    REQUIRE(boss.GetQte().GetTimeShare() == 1.0f);
    REQUIRE(boss.GetTrail() >= 95.0f);
    boss.LandHorseshoe();
    REQUIRE(boss.GetHealth() == Boss::maxHealth);
    boss.Hit(Boss::maxHealth);
    boss.LandHorseshoe();
    REQUIRE(boss.GetHealth() == 0);
}

TEST_CASE("Chaque fer qui touche l'heroine lui coute une de ses trois vies du combat", "[Boss]")
{
    auto boss = Boss{seed};
    boss.Start();
    REQUIRE(Boss::heroineLives == 3);
    REQUIRE(boss.GetHeroineLives() == 3);
    boss.LandHorseshoe();
    REQUIRE(boss.GetHeroineLives() == 3);
    WaitFor(boss, BossState::HOVERING);
    boss.LandHorseshoe();
    boss.LandHorseshoe();
    REQUIRE(boss.GetHeroineLives() == 1);
    boss.LandHorseshoe();
    REQUIRE(boss.GetHeroineLives() == 0);
    boss.LandHorseshoe();
    REQUIRE(boss.GetHeroineLives() == 0);
}

TEST_CASE("Quand la rivale revient, l'heroine n'a pas recupere les vies perdues", "[Boss]")
{
    auto boss = Boss{seed};
    boss.Start();
    WaitFor(boss, BossState::HOVERING);
    boss.LandHorseshoe();
    boss.LandHorseshoe();
    WaitFor(boss, BossState::GONE);
    boss.ComeBack(1234);
    boss.Start();
    REQUIRE(boss.GetHeroineLives() == Boss::heroineLives - 2);
}

TEST_CASE("Au troisieme fer, la rivale s'en va et ne prend plus de coups", "[Boss]")
{
    auto boss = Boss{seed};
    boss.Start();
    WaitFor(boss, BossState::HOVERING);
    boss.LandHorseshoe();
    boss.LandHorseshoe();
    REQUIRE(boss.IsFighting());
    boss.LandHorseshoe();
    REQUIRE(boss.GetState() == BossState::LEAVING);
    REQUIRE_FALSE(boss.IsFighting());
    boss.Hit(Boss::maxHealth);
    REQUIRE_FALSE(boss.IsBeaten());
}

TEST_CASE("Battue, la rivale tombe KO aussitot au lieu de s'envoler", "[Boss]")
{
    auto boss = Boss{seed};
    boss.Start();
    WaitFor(boss, BossState::HOVERING);
    boss.Hit(Boss::maxHealth);
    REQUIRE(boss.GetHealth() == 0);
    boss.Update(timeStep);
    REQUIRE(boss.GetState() == BossState::FALLING);
    const auto knockedOut = boss.GetSprite(playerX);
    REQUIRE(knockedOut->cell.y == 4.0f * Boss::cell.y);
    REQUIRE(knockedOut->cell.x == 0.0f);
}

TEST_CASE("KO, la rivale chute jusque sous l'ecran puis disparait", "[Boss]")
{
    auto boss = Boss{seed};
    boss.Start();
    WaitFor(boss, BossState::HOVERING);
    boss.Hit(Boss::maxHealth);
    boss.Update(timeStep);
    const auto start = boss.GetSprite(playerX);
    auto columns = std::vector<int>{};
    auto heights = std::vector<float>{};
    while (boss.GetState() == BossState::FALLING && heights.size() < 1000)
    {
        const auto sprite = boss.GetSprite(playerX);
        REQUIRE(sprite->center.x == start->center.x);
        columns.push_back(static_cast<int>(sprite->cell.x / Boss::cell.x));
        heights.push_back(sprite->center.y);
        boss.Update(timeStep);
    }
    REQUIRE(boss.GetState() == BossState::GONE);
    REQUIRE(std::ranges::is_sorted(columns));
    REQUIRE(columns.back() == 3);
    REQUIRE(std::ranges::is_sorted(heights));
    REQUIRE(heights.back() - Boss::cell.y * Sprite::scale / 2.0f > world::height - 10.0f);
    REQUIRE(static_cast<float>(heights.size()) * timeStep < 2.0f);
}

TEST_CASE("Une suite de fleches reussie rapporte 15 a 25 % de degats, plus si elle est tapee vite", "[Boss]")
{
    auto boss = Boss{seed};
    boss.Start();
    WaitFor(boss, BossState::HOVERING);
    REQUIRE(boss.IsFighting());
    REQUIRE(Boss::minDamage == 15);
    REQUIRE(Boss::maxDamage == 25);
    REQUIRE(TypeQte(boss) == Boss::maxDamage);
    Wait(boss, Qte::pauseSeconds + 0.05f);
    Wait(boss, Qte::timeLimit / 2.0f);
    const auto medium = TypeQte(boss);
    REQUIRE(medium > Boss::minDamage);
    REQUIRE(medium < Boss::maxDamage);
    Wait(boss, Qte::pauseSeconds + 0.05f);
    Wait(boss, Qte::timeLimit - 0.05f);
    REQUIRE(TypeQte(boss) == Boss::minDamage);
    REQUIRE(boss.GetHealth() == Boss::maxHealth);
}

TEST_CASE("Une suite de fleches ratee ne rapporte rien", "[Boss]")
{
    auto boss = Boss{seed};
    boss.Start();
    WaitFor(boss, BossState::HOVERING);
    const auto first = boss.GetQte().GetArrows().at(0);
    REQUIRE_FALSE(boss.Type(static_cast<Arrow>((std::to_underlying(first) + 1) % 4)).has_value());
    REQUIRE(boss.GetQte().MarkOf(0) == ArrowMark::WRONG);
    REQUIRE(boss.GetHealth() == Boss::maxHealth);
}

TEST_CASE("Les fleches et la barre du QTE n'avancent que pendant le combat", "[Boss]")
{
    auto boss = Boss{seed};
    REQUIRE_FALSE(TypeQte(boss).has_value());
    boss.Start();
    REQUIRE_FALSE(boss.IsFighting());
    REQUIRE_FALSE(TypeQte(boss).has_value());
    WaitFor(boss, BossState::HOVERING);
    REQUIRE(boss.GetQte().MarkOf(0) == ArrowMark::TO_TYPE);
    REQUIRE(boss.GetQte().GetTimeShare() == 1.0f);
}

TEST_CASE("Pas battue en vingt secondes, la rivale s'enfuit avec sa vie", "[Boss]")
{
    auto boss = Boss{seed};
    boss.Start();
    WaitFor(boss, BossState::HOVERING);
    Wait(boss, 19.9f);
    REQUIRE(boss.IsFighting());
    Wait(boss, 0.2f);
    REQUIRE(boss.GetState() == BossState::LEAVING);
    REQUIRE(boss.GetHealth() == Boss::maxHealth);
}

TEST_CASE("Pas battue a temps, la rivale revient 500 m plus loin avec la vie qui lui reste", "[Boss]")
{
    auto boss = Boss{seed};
    boss.Start();
    WaitFor(boss, BossState::HOVERING);
    boss.Hit(30);
    WaitFor(boss, BossState::GONE);
    REQUIRE(Boss::returnMetres == 500);
    boss.ComeBack(1234);
    REQUIRE(boss.GetState() == BossState::WAITING);
    REQUIRE(boss.GetHealth() == 70);
    const auto trackMetres = (boss.ArrivalX(30) - Player::startX) / world::pixelsPerMeter;
    REQUIRE(static_cast<int>(std::round(trackMetres)) + 30 == 1234 + Boss::returnMetres);
    boss.Start();
    REQUIRE(boss.IsAnnouncing());
    WaitFor(boss, BossState::HOVERING);
    REQUIRE(boss.GetHealth() == 70);
    REQUIRE(boss.GetTrail() == 70.0f);
    REQUIRE(boss.GetQte().MarkOf(0) == ArrowMark::TO_TYPE);
    REQUIRE(boss.GetQte().GetTimeShare() == 1.0f);
}

TEST_CASE("Battue, la rivale ne revient plus", "[Boss]")
{
    auto boss = Boss{seed};
    boss.Start();
    WaitFor(boss, BossState::HOVERING);
    boss.Hit(Boss::maxHealth);
    WaitFor(boss, BossState::GONE);
    boss.ComeBack(1234);
    REQUIRE(boss.GetState() == BossState::GONE);
}

TEST_CASE("Enfuie, la rivale annonce dans combien de metres elle revient", "[Boss]")
{
    auto boss = Boss{seed};
    REQUIRE_FALSE(boss.MetresBeforeReturn(100).has_value());
    boss.Start();
    WaitFor(boss, BossState::HOVERING);
    REQUIRE_FALSE(boss.MetresBeforeReturn(Boss::firstMetres).has_value());
    WaitFor(boss, BossState::GONE);
    boss.ComeBack(900);
    REQUIRE(boss.MetresBeforeReturn(900) == Boss::returnMetres);
    REQUIRE(boss.MetresBeforeReturn(1220) == 180);
    REQUIRE(boss.MetresBeforeReturn(1399) == 1);
    REQUIRE_FALSE(boss.MetresBeforeReturn(1400).has_value());
    REQUIRE_FALSE(boss.MetresBeforeReturn(1500).has_value());
    boss.Start();
    REQUIRE_FALSE(boss.MetresBeforeReturn(1500).has_value());
}

TEST_CASE("La rivale n'est battue qu'a 0 %", "[Boss]")
{
    auto boss = Boss{seed};
    REQUIRE_FALSE(boss.IsBeaten());
    boss.Start();
    WaitFor(boss, BossState::HOVERING);
    boss.Hit(Boss::maxHealth - 1);
    REQUIRE_FALSE(boss.IsBeaten());
    boss.Hit(1);
    REQUIRE(boss.IsBeaten());
    WaitFor(boss, BossState::GONE);
    REQUIRE(boss.IsBeaten());
}

TEST_CASE("Battue, la rivale annonce sa defaite pendant 3 s, meme une fois tombee sous l'ecran", "[Boss]")
{
    auto boss = Boss{seed};
    boss.Start();
    WaitFor(boss, BossState::HOVERING);
    REQUIRE_FALSE(boss.IsAnnouncingDefeat());
    boss.Hit(Boss::maxHealth);
    REQUIRE(boss.IsAnnouncingDefeat());
    WaitFor(boss, BossState::GONE);
    REQUIRE(boss.IsAnnouncingDefeat());
    Wait(boss, Boss::defeatSeconds);
    REQUIRE_FALSE(boss.IsAnnouncingDefeat());
}

TEST_CASE("Enfuie sans etre battue, la rivale n'annonce aucune defaite", "[Boss]")
{
    auto boss = Boss{seed};
    boss.Start();
    WaitFor(boss, BossState::LEAVING);
    REQUIRE_FALSE(boss.IsAnnouncingDefeat());
    WaitFor(boss, BossState::GONE);
    REQUIRE_FALSE(boss.IsAnnouncingDefeat());
}

TEST_CASE("Battue, la rivale n'annonce aucun retour", "[Boss]")
{
    auto boss = Boss{seed};
    boss.Start();
    WaitFor(boss, BossState::HOVERING);
    boss.Hit(Boss::maxHealth);
    WaitFor(boss, BossState::GONE);
    boss.ComeBack(900);
    REQUIRE_FALSE(boss.MetresBeforeReturn(900).has_value());
}

TEST_CASE("La rivale ne revient qu'une fois partie", "[Boss]")
{
    auto boss = Boss{seed};
    boss.ComeBack(1234);
    REQUIRE(boss.ArrivalX(0) == playerX);
    boss.Start();
    WaitFor(boss, BossState::HOVERING);
    boss.ComeBack(1234);
    REQUIRE(boss.GetState() == BossState::HOVERING);
}

TEST_CASE("Sans faute de la joueuse, la rivale lance un fer a cheval toutes les 3 s", "[Boss]")
{
    auto boss = Boss{seed};
    boss.Start();
    WaitFor(boss, BossState::HOVERING);
    auto releases = std::vector<float>{};
    for (auto step = 0; step < static_cast<int>(10.0f / timeStep); ++step)
    {
        KeepTyping(boss);
        if (boss.Update(timeStep))
        {
            releases.push_back(static_cast<float>(step) * timeStep);
        }
    }
    REQUIRE(releases.size() == 3);
    REQUIRE(releases.at(0) == Catch::Approx(Boss::throwEvery + Boss::throwRelease).margin(0.02f));
    REQUIRE(releases.at(1) - releases.at(0) == Catch::Approx(Boss::throwEvery).margin(0.02f));
    REQUIRE(releases.at(2) - releases.at(1) == Catch::Approx(Boss::throwEvery).margin(0.02f));
}

TEST_CASE("Une suite ratee fait riposter la rivale aussitot", "[Boss]")
{
    auto boss = Boss{seed};
    boss.Start();
    WaitFor(boss, BossState::HOVERING);
    Wait(boss, 0.5f);
    const auto first = boss.GetQte().GetArrows().at(0);
    boss.Type(static_cast<Arrow>((std::to_underlying(first) + 1) % 4));
    auto seconds = 0.0f;
    while (!boss.Update(timeStep))
    {
        seconds += timeStep;
        REQUIRE(seconds < 1.0f);
    }
    REQUIRE(seconds == Catch::Approx(Boss::throwRelease).margin(0.02f));
}

TEST_CASE("La rivale lance le fer de sa main en jouant sa ligne de lancer", "[Boss]")
{
    auto boss = Boss{seed};
    boss.Start();
    WaitFor(boss, BossState::HOVERING);
    boss.Type(static_cast<Arrow>((std::to_underlying(boss.GetQte().GetArrows().at(0)) + 1) % 4));
    boss.Update(timeStep);
    REQUIRE(boss.GetSprite(playerX)->cell.y == Boss::cell.y);
    auto release = boss.Update(timeStep);
    while (!release)
    {
        release = boss.Update(timeStep);
    }
    const auto sprite = boss.GetSprite(playerX);
    REQUIRE(sprite->cell.y == Boss::cell.y);
    REQUIRE(sprite->cell.x >= 2.0f * Boss::cell.x);
    REQUIRE(release->x < sprite->center.x - playerX);
    REQUIRE(release->y == Catch::Approx(sprite->center.y).margin(Boss::cell.y));
}

TEST_CASE("La rivale ne lance rien hors du combat", "[Boss]")
{
    auto boss = Boss{seed};
    boss.Start();
    while (boss.GetState() == BossState::ARRIVING)
    {
        REQUIRE_FALSE(boss.Update(timeStep).has_value());
    }
    boss.Hit(Boss::maxHealth);
    for (auto step = 0; step < 1000 && boss.GetState() != BossState::GONE; ++step)
    {
        REQUIRE_FALSE(boss.Update(timeStep).has_value());
    }
    REQUIRE(boss.GetState() == BossState::GONE);
}

TEST_CASE("La carotte vise le corps de la rivale", "[Boss]")
{
    auto boss = Boss{seed};
    boss.Start();
    WaitFor(boss, BossState::HOVERING);
    const auto sprite = boss.GetSprite(playerX);
    const auto target = boss.GetTarget();
    REQUIRE(std::abs(target.x - (sprite->center.x - playerX)) < Boss::cell.x);
    REQUIRE(std::abs(target.y - sprite->center.y) < Boss::cell.y);
}
