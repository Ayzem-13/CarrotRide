export module carrotRide.worldLook;

import std;
import carrotRide.backdrop;
import carrotRide.missile;
import carrotRide.missileEffects;

export namespace carrotRide
{
    class WorldLook
    {
    public:
        void DrawScenery(float cameraX, float scenery) const;
        void DrawLive(float cameraX, float fade, int beat) const;
        void DrawMissileEffects(const Missile& missile) const;

        WorldLook(const std::string& world, std::initializer_list<std::string> phaseNames);

    private:
        std::vector<std::unique_ptr<Backdrop>> phases{};
        Backdrop live;
        MissileEffects missileEffects;
    };
}
