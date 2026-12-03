export module carrotRide.renderer;

import carrotRide.backdrop;
import carrotRide.bossHud;
import carrotRide.game;
import carrotRide.menu;
import carrotRide.menuScreen;
import carrotRide.missileEffects;
import carrotRide.pauseScreen;
import carrotRide.popups;
import carrotRide.resultBoard;
import carrotRide.spriteSheets;

export namespace carrotRide
{
    class Renderer
    {
    public:
        void Draw(const Game& game, int record, bool paused) const;
        void DrawMenu(const Menu& menu, int record) const;

        Renderer();

    private:
        Backdrop daytime;
        Backdrop night;
        Backdrop liveStage;
        SpriteSheets sheets;
        MissileEffects missileEffects;
        Popups popups;
        ResultBoard resultBoard;
        MenuScreen menuScreen;
        BossHud bossHud;
        PauseScreen pauseScreen;
    };
}
