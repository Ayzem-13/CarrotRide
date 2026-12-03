export module carrotRide.renderer;

import std;
import carrotRide.backdrop;
import carrotRide.bossHud;
import carrotRide.controlsScreen;
import carrotRide.game;
import carrotRide.menu;
import carrotRide.menuScreen;
import carrotRide.progress;
import carrotRide.missileEffects;
import carrotRide.pauseScreen;
import carrotRide.popups;
import carrotRide.resultBoard;
import carrotRide.spriteSheets;
import carrotRide.window;

export namespace carrotRide
{
    class Renderer
    {
    public:
        void Draw(const Game& game, int record, bool paused, bool canUnlock) const;
        void DrawMenu(const Menu& menu, const PlayerProgress& progress) const;

        explicit Renderer(const Window& window);

    private:
        std::reference_wrapper<const Window> window;
        Backdrop daytime;
        Backdrop night;
        Backdrop liveStage;
        SpriteSheets sheets;
        MissileEffects missileEffects;
        Popups popups;
        ResultBoard resultBoard;
        MenuScreen menuScreen;
        ControlsScreen controlsScreen;
        BossHud bossHud;
        PauseScreen pauseScreen;
    };
}
