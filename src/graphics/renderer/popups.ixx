export module carrotRide.popups;

import std;
import carrotRide.live;
import carrotRide.texture;

export namespace carrotRide
{
    class Popups
    {
    public:
        void Draw(const std::vector<Reward>& rewards) const;

        Popups();

    private:
        Texture glyphs;
    };
}
