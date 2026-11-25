export module carrotRide.application;

import raylib;
import carrotRide.config;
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

            while (window.IsOpen())
            {
                const auto frame = Frame{raylib::rayWhite};
                raylib::DrawRectangle(
                    config::player::startX, config::player::startY,
                    config::player::size, config::player::size,
                    raylib::orange);
            }
        }
    };
}
