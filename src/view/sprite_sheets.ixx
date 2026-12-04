export module carrotRide.spriteSheets;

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
        const Texture& Of(Sheet sheet) const;

        Texture player;
        Texture post;
        Texture beam;
        Texture horseshoe;
        Texture hurdle;
        Texture waterJump;
        Texture hayBales;
        Texture banner;
        Texture lanterns;
        Texture goldenCarrot;
        Texture note;
        Texture cameraDrone;
        Texture lightRig;
        Texture glowstick;
        Texture rival;
        Texture carrotShot;
        Texture impact;
    };
}
