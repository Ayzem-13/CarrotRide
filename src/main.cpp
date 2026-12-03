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

    MenuChoice ReadMenu(const carrotRide::Window& window, carrotRide::Menu& menu)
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
        return window.IsEnterPressed() && menu.Choose() ? MenuChoice::PLAY : MenuChoice::STAY;
    }

    std::optional<carrotRide::Arrow> ReadArrow(const carrotRide::Window& window)
    {
        using enum carrotRide::Arrow;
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

    void RunGame()
    {
        using namespace carrotRide;

        auto window = Window{
            static_cast<int>(world::width), static_cast<int>(world::height),
            title, targetFps
        };
        const auto renderer = Renderer{window};
        auto soundEffects = SoundEffects{};
        const auto masks = LoadMasks();

        auto randomDevice = std::random_device{};
        auto menu = Menu{};
        auto progress = PlayerProgress{ApplicationFolder() / saveFileName};
        auto game = std::optional<Game>{};
        auto canUnlock = false;
        const auto startRun = [&]
        {
            game.emplace(randomDevice(), masks);
            canUnlock = !progress.IsUnlocked(Course::MYSTERY);
        };
        auto paused = false;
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
                const auto choice = ReadMenu(window, menu);
                if (choice == MenuChoice::QUIT)
                {
                    return;
                }
                if (choice == MenuChoice::PLAY)
                {
                    startRun();
                }
            }
            else if (paused && window.IsEnterPressed())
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
                startRun();
            }
            else if (game->GetState() == GameState::LOST && window.IsEscapePressed())
            {
                game.reset();
            }

            if (!game)
            {
                renderer.DrawMenu(menu, progress);
                continue;
            }

            if (!paused)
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

            if (game->GetBoss().IsBeaten())
            {
                progress.Unlock(Course::MYSTERY);
            }
            if (game->GetState() == GameState::LOST)
            {
                progress.SubmitDistance(game->GetDistance());
            }
            renderer.Draw(*game, progress.GetRecord(), paused, canUnlock);
        }
    }
}

int main()
{
    try
    {
        RunGame();
    }
    catch (const std::exception& error)
    {
        std::println(std::cerr, "CarrotRide : {}", error.what());
        return 1;
    }
    return 0;
}
