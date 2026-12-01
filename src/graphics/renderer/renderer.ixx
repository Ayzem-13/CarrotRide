export module carrotRide.renderer;

import carrotRide.backdrop;
import carrotRide.game;
import carrotRide.missileEffects;
import carrotRide.resultBoard;
import carrotRide.spriteSheets;

export namespace carrotRide
{
    class Renderer
    {
    public:
        void Draw(const Game& game, int record) const;

        Renderer();

    private:
        Backdrop daytime;
        Backdrop night;
        SpriteSheets sheets;
        MissileEffects missileEffects;
        ResultBoard resultBoard;
    };
}
