export module carrotRide.renderer;

import std;
import carrotRide.bossHud;
import carrotRide.controlsScreen;
import carrotRide.course;
import carrotRide.game;
import carrotRide.menu;
import carrotRide.menuScreen;
import carrotRide.progress;
import carrotRide.pauseScreen;
import carrotRide.popups;
import carrotRide.resultBoard;
import carrotRide.spriteSheets;
import carrotRide.window;
import carrotRide.worldLook;

export namespace carrotRide
{
    class Renderer
    {
    public:
        void Draw(const Game& game, int record, bool paused, bool canUnlock) const;
        void DrawMenu(const Menu& menu, const PlayerProgress& progress) const;

        explicit Renderer(const Window& window);

    private:
        const WorldLook& LookOf(Course course) const;

        std::reference_wrapper<const Window> window;
        WorldLook racecourse;
        WorldLook orbit;
        SpriteSheets sheets;
        Popups popups;
        ResultBoard resultBoard;
        MenuScreen menuScreen;
        ControlsScreen controlsScreen;
        BossHud bossHud;
        PauseScreen pauseScreen;
    };
}
