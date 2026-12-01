module carrotRide.game;

import std;
import carrotRide.generator;
import carrotRide.geometry;
import carrotRide.level;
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
        return static_cast<int>((player.GetX() - Player::startX) / world::pixelsPerMeter);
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

        const auto box = player.GetBox();
        const auto sprite = player.GetSprite(GetTime());
        const auto cameraX = player.GetX() - Player::startX;
        const auto screenPixels = Point{.x = cameraX - std::floor(cameraX)};
        const auto& playerMask = masks.get().Of(sprite.sheet);
        const auto touchesObstacle = std::ranges::any_of(level.GetObstacles(), [&](const auto& obstacle)
        {
            return obstacle->Touches(box)
                   && std::ranges::any_of(obstacle->GetSprites(GetTime()), [&](const Sprite& part)
                   {
                       return FindContact(sprite, playerMask, part, masks.get().Of(part.sheet), screenPixels)
                           .has_value();
                   });
        });
        if (touchesObstacle)
        {
            player.Crash();
            state = GameState::CRASHING;
        }
    }

    void Game::StepCrashing()
    {
        player.Tumble(stepSeconds);
        level.Update(stepSeconds, player.GetBox());
        if (player.IsStopped())
        {
            state = GameState::LOST;
        }
    }
}
