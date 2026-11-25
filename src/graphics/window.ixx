export module carrotRide.window;

import std;
import raylib;

export namespace carrotRide
{
    class WindowCreationError : public std::exception
    {
    public:
        const char* what() const noexcept override { return "La fenetre du jeu n'a pas pu etre creee"; }
    };

    class Window
    {
    public:
        bool IsOpen() const { return !raylib::WindowShouldClose(); }
        float FrameTime() const { return raylib::GetFrameTime(); }
        bool IsSpaceDown() const { return raylib::IsKeyDown(raylib::KEY_SPACE); }

        Window(const int width, const int height, const std::string& title, const int targetFps) : title{title}
        {
            raylib::InitWindow(width, height, this->title.c_str());
            if (!raylib::IsWindowReady())
            {
                throw WindowCreationError{};
            }
            raylib::SetTargetFPS(targetFps);
        }

        ~Window() { raylib::CloseWindow(); }

        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;
        Window(Window&&) = delete;
        Window& operator=(Window&&) = delete;

    private:
        std::string title;
    };

    class Frame
    {
    public:
        explicit Frame(const raylib::Color background)
        {
            raylib::BeginDrawing();
            raylib::ClearBackground(background);
        }

        ~Frame() { raylib::EndDrawing(); }

        Frame(const Frame&) = delete;
        Frame& operator=(const Frame&) = delete;
        Frame(Frame&&) = delete;
        Frame& operator=(Frame&&) = delete;
    };
}
