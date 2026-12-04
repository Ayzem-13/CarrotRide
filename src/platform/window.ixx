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
        bool IsTPressed() const;
        bool IsF11Pressed() const;
        void ToggleFullscreen();

        inline const raylib::RenderTexture2D& GetCanvas() const { return canvas; }

        Window(int width, int height, const std::string& title, int targetFps);
        ~Window();

        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;
        Window(Window&&) = delete;
        Window& operator=(Window&&) = delete;

    private:
        std::string title;
        raylib::RenderTexture2D canvas{};
    };

    class Frame
    {
    public:
        void DrawRectangle(float x, float y, float width, float height, raylib::Color color) const;
        void DrawCenteredText(const std::string& text, int y, int fontSize, raylib::Color color) const;

        Frame(const Window& window, raylib::Color background);
        ~Frame();

        Frame(const Frame&) = delete;
        Frame& operator=(const Frame&) = delete;
        Frame(Frame&&) = delete;
        Frame& operator=(Frame&&) = delete;

    private:
        std::reference_wrapper<const raylib::RenderTexture2D> canvas;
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

    std::filesystem::path ApplicationFolder();
    std::string AssetPath(const std::string& file);
}
