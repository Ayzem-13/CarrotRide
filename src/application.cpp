module carrotRide.application;

import std;
import carrotRide.game;
import carrotRide.geometry;
import carrotRide.menu;
import carrotRide.player;
import carrotRide.progress;
import carrotRide.qte;
import carrotRide.renderer;
import carrotRide.sound;
import carrotRide.texture;
import carrotRide.window;

namespace carrotRide
{
    namespace
    {
        constexpr int targetFps{60};
        const std::string title{"CarrotRide"};
        const std::string saveFileName{"save.txt"};

        enum class MenuChoice
        {
            STAY,
            PLAY,
            QUIT
        };

        MenuChoice ReadMenu(const Window& window, Menu& menu, const PlayerProgress& progress)
        {
            if (menu.IsShowingControls())
            {
                if (window.IsEscapePressed())
                {
                    menu.CloseControls();
                }
                return MenuChoice::STAY;
            }
            if (window.IsEscapePressed())
            {
                return MenuChoice::QUIT;
            }
            if (window.IsTPressed())
            {
                menu.OpenControls();
            }
            if (window.IsLeftPressed())
            {
                menu.SelectPrevious();
            }
            if (window.IsRightPressed())
            {
                menu.SelectNext();
            }
            return window.IsEnterPressed() && menu.Choose(progress) ? MenuChoice::PLAY : MenuChoice::STAY;
        }

        std::optional<Arrow> ReadArrow(const Window& window)
        {
            using enum Arrow;
            if (window.IsQPressed() || window.IsLeftPressed())
            {
                return LEFT;
            }
            if (window.IsZPressed() || window.IsUpPressed())
            {
                return UP;
            }
            if (window.IsDPressed() || window.IsRightPressed())
            {
                return RIGHT;
            }
            if (window.IsSPressed() || window.IsDownPressed())
            {
                return DOWN;
            }
            return std::nullopt;
        }
    }

    Application::Application()
        : window{static_cast<int>(world::width), static_cast<int>(world::height), title, targetFps},
          renderer{window}, masks{LoadMasks()}, progress{ApplicationFolder() / saveFileName}
    {
    }

    void Application::Run()
    {
        auto previousTime = std::chrono::steady_clock::now();

        while (window.IsOpen())
        {
            const auto currentTime = std::chrono::steady_clock::now();
            const auto elapsed = std::min<std::chrono::nanoseconds>(currentTime - previousTime, Game::maxFrameTime);
            previousTime = currentTime;

            if (window.IsF11Pressed())
            {
                window.ToggleFullscreen();
            }
            if (!game)
            {
                const auto choice = ReadMenu(window, menu, progress);
                if (choice == MenuChoice::QUIT)
                {
                    return;
                }
                if (choice == MenuChoice::PLAY)
                {
                    StartGame(menu.GetSelected());
                }
            }
            else
            {
                ReadGameKeys();
            }

            if (!game)
            {
                renderer.DrawMenu(menu, progress);
                continue;
            }

            if (!paused)
            {
                UpdateGame(elapsed);
            }
            SaveProgress();
            renderer.Draw(*game, progress.GetRecord(game->GetCourse()), paused, canUnlock);
        }
    }

    void Application::StartGame(const Course course)
    {
        game.emplace(randomDevice(), masks, course);
        canUnlock = !progress.IsUnlocked(Course::ORBIT);
    }

    void Application::ReadGameKeys()
    {
        if (paused && window.IsEnterPressed())
        {
            paused = false;
        }
        else if (paused && window.IsEscapePressed())
        {
            paused = false;
            game.reset();
        }
        else if (!paused && game->GetState() == GameState::PLAYING && window.IsEscapePressed())
        {
            paused = true;
        }
        else if (game->GetState() == GameState::LOST && window.IsEnterPressed())
        {
            StartGame(game->GetCourse());
        }
        else if (game->GetState() == GameState::LOST && window.IsEscapePressed())
        {
            game.reset();
        }
    }

    void Application::UpdateGame(const std::chrono::nanoseconds elapsed)
    {
        if (const auto arrow = ReadArrow(window))
        {
            game->Type(*arrow);
        }
        const auto jetpack = window.IsSpaceDown() ? Jetpack::ON : Jetpack::OFF;
        const auto wasPlaying = game->GetState() == GameState::PLAYING;
        game->Update(elapsed, jetpack);
        if (wasPlaying && game->GetState() == GameState::CRASHING)
        {
            soundEffects.PlayScream();
        }
    }

    void Application::SaveProgress()
    {
        if (game->GetBoss().IsBeaten())
        {
            progress.Unlock(Course::ORBIT);
        }
        if (game->GetState() == GameState::LOST)
        {
            progress.SubmitDistance(game->GetCourse(), game->GetDistance());
        }
    }
}
