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
        bool IsEscapePressed() const;
        bool IsLeftPressed() const;
        bool IsRightPressed() const;
        bool IsUpPressed() const;
        bool IsDownPressed() const;
        bool IsZPressed() const;
        bool IsQPressed() const;
        bool IsSPressed() const;
        bool IsDPressed() const;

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

    std::string AssetPath(const std::string& file);
}
