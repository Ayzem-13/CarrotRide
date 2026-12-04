module carrotRide.renderer;

import std;
import raylib;
import carrotRide.course;
import carrotRide.game;
import carrotRide.geometry;
import carrotRide.menu;
import carrotRide.progress;
import carrotRide.missile;
import carrotRide.player;
import carrotRide.window;

namespace carrotRide
{
    namespace
    {
        constexpr float ceilingShade{0.5f};
        constexpr float menuScrollSpeed{120.0f};
        constexpr float menuShade{0.25f};

        namespace message
        {
            constexpr int distanceY{5};
            constexpr int distanceFontSize{30};
            constexpr int returnY{44};
            constexpr int returnFontSize{20};
            constexpr raylib::Color rivalColor{.r = 205, .g = 175, .b = 255, .a = 255};
            constexpr float lostShade{0.4f};
            constexpr float pauseShade{0.5f};
        }
    }

    Renderer::Renderer(const Window& window)
        : window{window}, racecourse{"hippodrome", {"day", "night"}}, orbit{"orbit", {"day", "dusk", "night"}}
    {
    }

    const WorldLook& Renderer::LookOf(const Course course) const
    {
        return course == Course::ORBIT ? orbit : racecourse;
    }

    void Renderer::Draw(const Game& game, const int record, const bool paused, const bool canUnlock) const
    {
        const auto& player = game.GetPlayer();
        const auto time = game.GetTime();
        const auto frame = Frame{window, raylib::rayWhite};
        const auto& look = LookOf(game.GetCourse());
        look.DrawScenery(player.GetX(), game.GetScenery());
        look.DrawLive(player.GetX(), game.GetLiveFade(), game.GetLiveBeat());
        frame.DrawRectangle(0.0f, 0.0f, world::width, world::wallThickness, raylib::Fade(raylib::black, ceilingShade));
        {
            const auto camera = Camera{player.GetX(), Player::startX};
            for (const auto& obstacle : game.GetLevel().GetObstacles())
            {
                if (const auto* missile = dynamic_cast<const Missile*>(obstacle.get()))
                {
                    look.DrawMissileEffects(*missile);
                }
                for (const auto& sprite : obstacle->GetSprites(time))
                {
                    sheets.Draw(sprite);
                }
            }
            if (const auto rival = game.GetBoss().GetSprite(player.GetX()))
            {
                sheets.Draw(*rival);
            }
            sheets.Draw(player.GetSprite(time));
            for (const auto& shot : game.GetShots())
            {
                sheets.Draw(shot.GetSprite(player.GetX()));
            }
            popups.Draw(game.GetRewards());
        }
        frame.DrawCenteredText(std::format("{} m", game.GetDistance()), message::distanceY,
                               message::distanceFontSize, raylib::rayWhite);
        if (const auto metres = game.GetBoss().MetresBeforeReturn(game.GetDistance()))
        {
            frame.DrawCenteredText(std::format("RIVALE DANS {} m", *metres), message::returnY,
                                   message::returnFontSize, message::rivalColor);
        }
        const auto heroine = player.GetBox();
        const auto lost = game.GetState() == GameState::LOST;
        bossHud.Draw(game.GetBoss(), Box{
                         .x = Player::startX, .y = heroine.y, .width = heroine.width,
                         .height = heroine.height
                     }, canUnlock && !lost);
        if (lost)
        {
            frame.DrawRectangle(0.0f, 0.0f, world::width, world::height,
                                raylib::Fade(raylib::black, message::lostShade));
            resultBoard.Draw(game.GetDistance(), record, canUnlock && game.GetBoss().IsBeaten());
        }
        if (paused)
        {
            frame.DrawRectangle(0.0f, 0.0f, world::width, world::height,
                                raylib::Fade(raylib::black, message::pauseShade));
            pauseScreen.Draw();
        }
    }

    void Renderer::DrawMenu(const Menu& menu, const PlayerProgress& progress) const
    {
        const auto frame = Frame{window, raylib::rayWhite};
        racecourse.DrawScenery(static_cast<float>(raylib::GetTime()) * menuScrollSpeed, 0.0f);
        frame.DrawRectangle(0.0f, 0.0f, world::width, world::height, raylib::Fade(raylib::black, menuShade));
        if (menu.IsShowingControls())
        {
            controlsScreen.Draw();
        }
        else
        {
            menuScreen.Draw(menu, progress);
        }
    }
}
