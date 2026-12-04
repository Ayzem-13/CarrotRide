module carrotRide.game;

import std;
import carrotRide.boss;
import carrotRide.course;
import carrotRide.generator;
import carrotRide.geometry;
import carrotRide.level;
import carrotRide.live;
import carrotRide.obstacle;
import carrotRide.player;
import carrotRide.qte;
import carrotRide.shot;
import carrotRide.sprite;
import carrotRide.theme;

namespace carrotRide
{
    namespace
    {
        constexpr auto stepSeconds = std::chrono::duration<float>{Game::timeStep}.count();
    }

    void Game::Update(const std::chrono::nanoseconds elapsed, const Jetpack jetpack)
    {
        pendingTime += elapsed;
        while (state != GameState::LOST && pendingTime >= timeStep)
        {
            ++steps;
            if (state == GameState::PLAYING)
            {
                StepPlaying(jetpack);
            }
            else
            {
                StepCrashing();
            }
            pendingTime -= timeStep;
        }
    }

    void Game::Type(const Arrow arrow)
    {
        if (state != GameState::PLAYING || player.IsStunned())
        {
            return;
        }
        if (const auto damage = boss.Type(arrow))
        {
            player.Attack();
            carrotDamage = *damage;
            carrotDelay = Player::throwRelease;
        }
    }

    int Game::GetDistance() const
    {
        return static_cast<int>((player.GetX() - Player::startX) / world::pixelsPerMeter) + live.GetBonusMetres();
    }

    float Game::GetTime() const
    {
        return static_cast<float>(steps) * stepSeconds;
    }

    float Game::GetScenery() const
    {
        return ThemeOf(course).SceneryAt(player.GetX());
    }

    Game::Game(const unsigned int seed, const Masks& masks, const Course course)
        : masks{masks}, course{course}, player{ThemeOf(course).heroine, ThemeOf(course).gravity}, level{seed, course},
          boss{seed, ThemeOf(course).rival}
    {
    }

    void Game::StepPlaying(const Jetpack jetpack)
    {
        player.Update(stepSeconds, jetpack);
        level.Update(stepSeconds, player.GetBox());
        live.Update(stepSeconds);
        StepBoss();
        if (state != GameState::PLAYING)
        {
            return;
        }

        auto contacts = std::vector<std::pair<const Obstacle*, Effect>>{};
        for (const auto& obstacle : level.GetObstacles())
        {
            if (TouchesPlayer(*obstacle))
            {
                contacts.emplace_back(obstacle.get(), obstacle->GetEffect());
            }
        }
        const auto touched = [&](const Effect effect)
        {
            return std::ranges::any_of(contacts, [&](const auto& contact)
            {
                return contact.second == effect;
            });
        };
        if (touched(Effect::CRASH))
        {
            Crash();
            return;
        }
        for (const auto& [obstacle, effect] : contacts)
        {
            if (effect == Effect::COLLECT)
            {
                const auto bounds = obstacle->GetBounds();
                live.Collect(Point{.x = bounds.x + bounds.width / 2.0f, .y = bounds.y + bounds.height / 2.0f});
                level.Remove(*obstacle);
            }
        }
        if (touched(Effect::START_LIVE))
        {
            live.Start();
            level.StartLive(player.GetX());
        }
        else if (touched(Effect::END_LIVE))
        {
            live.Stop();
            level.EndLive(player.GetX());
        }
    }

    bool Game::TouchesPlayer(const Obstacle& obstacle) const
    {
        return obstacle.Touches(player.GetBox())
               && std::ranges::any_of(obstacle.GetSprites(GetTime()), [&](const Sprite& part)
               {
                   return Hits(part);
               });
    }

    bool Game::Hits(const Sprite& part) const
    {
        const auto sprite = player.GetSprite(GetTime());
        const auto cameraX = player.GetX() - Player::startX;
        const auto screenPixels = Point{.x = cameraX - std::floor(cameraX)};
        return FindContact(sprite, masks.get().Of(sprite.sheet), part, masks.get().Of(part.sheet), screenPixels)
            .has_value();
    }

    void Game::StepCrashing()
    {
        player.Tumble(stepSeconds);
        level.Update(stepSeconds, player.GetBox());
        live.Update(stepSeconds);
        boss.Update(stepSeconds);
        StepShots();
        if (player.IsStopped())
        {
            state = GameState::LOST;
        }
    }

    void Game::StepBoss()
    {
        if (boss.GetState() == BossState::WAITING)
        {
            level.StopAt(boss.ArrivalX(live.GetBonusMetres()));
            if (!live.IsOn() && level.IsCleared(player.GetX()))
            {
                boss.Start();
            }
        }
        if (const auto hand = boss.Update(stepSeconds))
        {
            const auto aim = player.GetSprite(GetTime()).center;
            shots.emplace_back(ShotKind::HORSESHOE, ThemeOf(course).missile, *hand,
                               Point{.x = aim.x - player.GetX(), .y = aim.y});
        }
        StepShots();
        if (boss.GetState() == BossState::GONE && level.IsCleared(player.GetX()))
        {
            level.Restart(player.GetX());
            boss.ComeBack(GetDistance());
        }
    }

    void Game::Crash()
    {
        player.Crash();
        live.Stop();
        carrotDamage.reset();
        state = GameState::CRASHING;
    }

    void Game::StepShots()
    {
        if (carrotDamage && (carrotDelay -= stepSeconds) <= 0.0f)
        {
            const auto hand = player.GetHand();
            shots.emplace_back(ShotKind::CARROT, Sheet::CARROT_SHOT, Point{.x = hand.x - player.GetX(), .y = hand.y},
                               boss.GetTarget(), *carrotDamage);
            carrotDamage.reset();
        }
        for (auto& shot : shots)
        {
            shot.Update(stepSeconds, boss.GetTarget());
            if (!shot.IsFlying())
            {
                continue;
            }
            if (shot.GetKind() == ShotKind::CARROT && shot.HasArrived())
            {
                boss.Hit(shot.GetDamage());
                shot.Burst();
            }
            else if (shot.GetKind() == ShotKind::HORSESHOE && boss.IsFighting() && !player.IsStunned()
                     && Hits(shot.GetSprite(player.GetX())))
            {
                boss.LandHorseshoe();
                shot.Burst();
                if (boss.GetHeroineLives() == 0)
                {
                    Crash();
                }
                else
                {
                    player.Recoil();
                    carrotDamage.reset();
                }
            }
        }
        std::erase_if(shots, [](const Shot& shot) { return shot.IsOver(); });
    }
}
