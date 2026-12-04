module carrotRide.theme;

import std;
import carrotRide.course;
import carrotRide.geometry;
import carrotRide.player;
import carrotRide.prop;
import carrotRide.sprite;

namespace carrotRide
{
    namespace
    {
        constexpr float sceneryChangeLength{world::MetresToPixels(100.0f)};
        constexpr float orbitGravity{1300.0f};

        constexpr float AtMetres(const float metres)
        {
            return Player::startX + world::MetresToPixels(metres);
        }

        const Theme hippodrome{
            .heroine = Sheet::PLAYER,
            .rival = Sheet::RIVAL,
            .barrierPost = Sheet::POST,
            .barrierBeam = Sheet::BEAM,
            .missile = Sheet::HORSESHOE,
            .gravity = Player::earthGravity,
            .props = {
                PropKind{.sheet = Sheet::HURDLE, .size = {.x = 76.0f, .y = 51.0f}, .anchor = Anchor::TRACK},
                PropKind{.sheet = Sheet::WATER_JUMP, .size = {.x = 96.0f, .y = 22.0f}, .anchor = Anchor::TRACK},
                PropKind{.sheet = Sheet::HAY_BALES, .size = {.x = 56.0f, .y = 40.0f}, .anchor = Anchor::TRACK},
                PropKind{.sheet = Sheet::BANNER, .size = {.x = 64.0f, .y = 60.0f}, .anchor = Anchor::CEILING},
                PropKind{.sheet = Sheet::LANTERNS, .size = {.x = 90.0f, .y = 44.0f}, .anchor = Anchor::CEILING}
            },
            .sceneryChanges = {AtMetres(500.0f)}
        };

        const Theme orbit{
            .heroine = Sheet::PLAYER_SPACESUIT,
            .rival = Sheet::RIVAL_SPACESUIT,
            .barrierPost = Sheet::LASER_POST,
            .barrierBeam = Sheet::LASER_BEAM,
            .missile = Sheet::METEOR,
            .gravity = orbitGravity,
            .props = {
                PropKind{.sheet = Sheet::CARGO_CRATES, .size = {.x = 76.0f, .y = 51.0f}, .anchor = Anchor::TRACK},
                PropKind{.sheet = Sheet::SOLAR_COLLECTOR, .size = {.x = 96.0f, .y = 22.0f}, .anchor = Anchor::TRACK},
                PropKind{.sheet = Sheet::FUEL_TANK, .size = {.x = 56.0f, .y = 40.0f}, .anchor = Anchor::TRACK},
                PropKind{.sheet = Sheet::ROBOT_ARM, .size = {.x = 64.0f, .y = 60.0f}, .anchor = Anchor::CEILING},
                PropKind{.sheet = Sheet::CABLE_LIGHTS, .size = {.x = 90.0f, .y = 44.0f}, .anchor = Anchor::CEILING}
            },
            .sceneryChanges = {AtMetres(300.0f), AtMetres(650.0f)}
        };
    }

    float Theme::SceneryAt(const float x) const
    {
        auto scenery = 0.0f;
        for (const auto change : sceneryChanges)
        {
            scenery += std::clamp((x - change) / sceneryChangeLength, 0.0f, 1.0f);
        }
        return scenery;
    }

    const Theme& ThemeOf(const Course course)
    {
        return course == Course::ORBIT ? orbit : hippodrome;
    }
}
