export module carrotRide.missileEffects;

import carrotRide.missile;
import carrotRide.texture;

export namespace carrotRide
{
    class MissileEffects
    {
    public:
        void Draw(const Missile& missile) const;

        MissileEffects();

    private:
        Texture warning;
        Texture speedLines;
    };
}
