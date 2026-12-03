module carrotRide.game;

import std;
import carrotRide.boss;
import carrotRide.generator;
import carrotRide.geometry;
import carrotRide.level;
import carrotRide.live;
import carrotRide.obstacle;
import carrotRide.player;
import carrotRide.sprite;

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

    int Game::GetDistance() const
    {
        return static_cast<int>((player.GetX() - Player::startX) / world::pixelsPerMeter) + live.GetBonusMetres();
    }

    float Game::GetTime() const
    {
        return static_cast<float>(steps) * stepSeconds;
    }

    float Game::GetNightfall() const
    {
        return NightfallAt(player.GetX());
    }

    Game::Game(const unsigned int seed, const Masks& masks) : masks{masks}, level{seed}
    {
    }

    void Game::StepPlaying(const Jetpack jetpack)
    {
        player.Update(stepSeconds, jetpack);
        level.Update(stepSeconds, player.GetBox());
        live.Update(stepSeconds);
        StepBoss();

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
            player.Crash();
            live.Stop();
            state = GameState::CRASHING;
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
        const auto sprite = player.GetSprite(GetTime());
        const auto cameraX = player.GetX() - Player::startX;
        const auto screenPixels = Point{.x = cameraX - std::floor(cameraX)};
        const auto& playerMask = masks.get().Of(sprite.sheet);
        return obstacle.Touches(player.GetBox())
               && std::ranges::any_of(obstacle.GetSprites(GetTime()), [&](const Sprite& part)
               {
                   return FindContact(sprite, playerMask, part, masks.get().Of(part.sheet), screenPixels).has_value();
               });
    }

    void Game::StepCrashing()
    {
        player.Tumble(stepSeconds);
        level.Update(stepSeconds, player.GetBox());
        live.Update(stepSeconds);
        boss.Update(stepSeconds);
        if (player.IsStopped())
        {
            state = GameState::LOST;
        }
    }

    void Game::StepBoss()
    {
        if (boss.GetState() == BossState::WAITING)
        {
            const auto arrivalX = Boss::ArrivalX(live.GetBonusMetres());
            level.StopAt(arrivalX);
            if (live.IsOn() && player.GetX() >= arrivalX)
            {
                live.Stop();
                level.EndLive(player.GetX());
            }
            if (!live.IsOn() && level.IsCleared(player.GetX()))
            {
                boss.Start();
            }
        }
        boss.Update(stepSeconds);
        if (boss.GetState() == BossState::GONE && level.IsCleared(player.GetX()))
        {
            level.Restart(player.GetX());
        }
    }
}
