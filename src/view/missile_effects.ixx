export module carrotRide.missileEffects;

import std;
import carrotRide.missile;
import carrotRide.texture;

export namespace carrotRide
{
    class MissileEffects
    {
    public:
        void Draw(const Missile& missile) const;

        explicit MissileEffects(const std::string& warningFile);

    private:
        Texture warning;
        Texture speedLines;
    };
}
