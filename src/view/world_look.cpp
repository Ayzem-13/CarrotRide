module carrotRide.worldLook;

import std;
import carrotRide.backdrop;
import carrotRide.missile;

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
    }

    WorldLook::WorldLook(const std::string& world, const std::initializer_list<std::string> phaseNames)
        : live{ConcertIn("background/" + world + "/live")}, missileEffects{"sprites/" + world + "/warning.png"}
    {
        for (const auto& phase : phaseNames)
        {
            phases.push_back(std::make_unique<Backdrop>(RacecourseIn("background/" + world + "/" + phase)));
        }
    }

    void WorldLook::DrawScenery(const float cameraX, const float scenery) const
    {
        phases.front()->Draw(cameraX);
        for (auto index = std::size_t{1}; index < phases.size(); ++index)
        {
            phases[index]->Draw(cameraX, std::clamp(scenery - static_cast<float>(index - 1), 0.0f, 1.0f));
        }
    }

    void WorldLook::DrawLive(const float cameraX, const float fade, const int beat) const
    {
        live.Draw(cameraX, fade, beat);
    }

    void WorldLook::DrawMissileEffects(const Missile& missile) const
    {
        missileEffects.Draw(missile);
    }
}
