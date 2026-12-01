export module carrotRide.renderer;

import carrotRide.game;
import carrotRide.sprite;
import carrotRide.texture;

export namespace carrotRide
{
    class Renderer
    {
    public:
        void Draw(const Game& game, int record) const;

        Renderer();

    private:
        const Texture& TextureOf(Sheet sheet) const;
        void DrawResultBoard(int distance, int record) const;

        Texture sky;
        Texture stadium;
        Texture hills;
        Texture ground;
        Texture playerSheet;
        Texture post;
        Texture beam;
        Texture horseshoe;
        Texture speedLines;
        Texture warning;
        Texture panel;
        Texture titleLost;
        Texture labelDistance;
        Texture labelRecord;
        Texture digits;
        Texture retryButton;
    };
}
