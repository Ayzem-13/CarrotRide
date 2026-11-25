export module carrotRide.application;

import raylib;
import carrotRide.config;
import carrotRide.player;
import carrotRide.window;

export namespace carrotRide
{
    class Application
    {
    public:
        Application()
        {
            const auto window = Window{
                config::window::width, config::window::height,
                config::window::title, config::window::targetFps
            };

            auto player = Player{};

            while (window.IsOpen())
            {
                const auto jetpack = window.IsSpaceDown() ? Jetpack::ON : Jetpack::OFF;
                player.Update(window.FrameTime(), jetpack);

                const auto frame = Frame{raylib::rayWhite};
                raylib::DrawRectangleV(
                    raylib::Vector2{.x = player.GetX(), .y = player.GetY()},
                    raylib::Vector2{.x = config::player::size, .y = config::player::size},
                    raylib::orange);
            }
        }
    };
}
