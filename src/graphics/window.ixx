export module carrotRide.window;

import std;
import raylib;

export namespace carrotRide
{
    class WindowCreationError : public std::exception
    {
    public:
        const char* what() const noexcept override;
    };

    class Window
    {
    public:
        bool IsOpen() const;
        bool IsSpaceDown() const;
        bool IsEnterPressed() const;

        Window(int width, int height, const std::string& title, int targetFps);
        ~Window();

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
        void DrawRectangle(float x, float y, float width, float height, raylib::Color color) const;
        void DrawLine(float startX, float startY, float endX, float endY, float thickness, raylib::Color color) const;
        void DrawCircle(float x, float y, float radius, raylib::Color color) const;
        void DrawCenteredText(const std::string& text, int y, int fontSize, raylib::Color color) const;

        explicit Frame(raylib::Color background);
        ~Frame();

        Frame(const Frame&) = delete;
        Frame& operator=(const Frame&) = delete;
        Frame(Frame&&) = delete;
        Frame& operator=(Frame&&) = delete;
    };

    class Camera
    {
    public:
        Camera(float targetX, float screenX);
        ~Camera();

        Camera(const Camera&) = delete;
        Camera& operator=(const Camera&) = delete;
        Camera(Camera&&) = delete;
        Camera& operator=(Camera&&) = delete;
    };
}
