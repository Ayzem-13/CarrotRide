module carrotRide.renderer;

import std;
import raylib;
import carrotRide.backdrop;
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
        constexpr float skyScroll{0.12f};
        constexpr float stadiumScroll{0.38f};
        constexpr float hillsScroll{0.72f};
        constexpr float groundScroll{1.0f};
        constexpr float groundY{588.0f};
        constexpr float crowdScroll{0.25f};
        constexpr int danceFrames{8};
        constexpr int crowdFrames{2};

        Scenery RacecourseIn(const std::string& folder)
        {
            return Scenery{
                .sky = {.file = folder + "/sky.png", .scroll = skyScroll},
                .stadium = {.file = folder + "/stadium.png", .scroll = stadiumScroll},
                .hills = {.file = folder + "/hills.png", .scroll = hillsScroll},
                .ground = {.file = folder + "/ground.png", .scroll = groundScroll, .y = groundY}
            };
        }

        Scenery ConcertIn(const std::string& folder)
        {
            return Scenery{
                .sky = {.file = folder + "/sky.png"},
                .stadium = {.file = folder + "/stadium.png", .frames = danceFrames},
                .hills = {.file = folder + "/hills.png", .scroll = crowdScroll, .frames = crowdFrames},
                .ground = {.file = folder + "/ground.png", .scroll = groundScroll, .y = groundY}
            };
        }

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
        : window{window}, daytime{RacecourseIn("background/hippodrome/day")},
          night{RacecourseIn("background/hippodrome/night")}, liveStage{ConcertIn("background/hippodrome/live")}
    {
    }

    void Renderer::Draw(const Game& game, const int record, const bool paused, const bool canUnlock) const
    {
        const auto& player = game.GetPlayer();
        const auto time = game.GetTime();
        const auto frame = Frame{window, raylib::rayWhite};
        daytime.Draw(player.GetX());
        night.Draw(player.GetX(), game.GetNightfall());
        liveStage.Draw(player.GetX(), game.GetLiveFade(), game.GetLiveBeat());
        frame.DrawRectangle(0.0f, 0.0f, world::width, world::wallThickness, raylib::Fade(raylib::black, ceilingShade));
        {
            const auto camera = Camera{player.GetX(), Player::startX};
            for (const auto& obstacle : game.GetLevel().GetObstacles())
            {
                if (const auto* missile = dynamic_cast<const Missile*>(obstacle.get()))
                {
                    missileEffects.Draw(*missile);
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
        bossHud.Draw(game.GetBoss(), Box{.x = Player::startX, .y = heroine.y, .width = heroine.width,
                                         .height = heroine.height}, canUnlock && !lost);
        if (lost)
        {
            frame.DrawRectangle(0.0f, 0.0f, world::width, world::height, raylib::Fade(raylib::black, message::lostShade));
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
        daytime.Draw(static_cast<float>(raylib::GetTime()) * menuScrollSpeed);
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
