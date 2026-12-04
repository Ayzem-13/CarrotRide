export module carrotRide.spriteSheets;

import std;
import carrotRide.sprite;
import carrotRide.texture;

export namespace carrotRide
{
    class SpriteSheets
    {
    public:
        void Draw(const Sprite& sprite) const;

        SpriteSheets();

    private:
        std::map<Sheet, Texture> textures{};
    };
}
