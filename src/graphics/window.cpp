module carrotRide.window;

import std;
import raylib;

namespace carrotRide
{
    namespace
    {
        const std::string assetFolder{"assets"};
    }

    const char* WindowCreationError::what() const noexcept
    {
        return "La fenetre du jeu n'a pas pu etre creee";
    }

    bool Window::IsOpen() const
    {
        return !raylib::WindowShouldClose();
    }

    bool Window::IsSpaceDown() const
    {
        return raylib::IsKeyDown(raylib::KEY_SPACE);
    }

    bool Window::IsEnterPressed() const
    {
        return raylib::IsKeyPressed(raylib::KEY_ENTER);
    }

    bool Window::IsEscapePressed() const
    {
        return raylib::IsKeyPressed(raylib::KEY_ESCAPE);
    }

    bool Window::IsLeftPressed() const
    {
        return raylib::IsKeyPressed(raylib::KEY_LEFT);
    }

    bool Window::IsRightPressed() const
    {
        return raylib::IsKeyPressed(raylib::KEY_RIGHT);
    }

    Window::Window(const int width, const int height, const std::string& title, const int targetFps) : title{title}
    {
        raylib::InitWindow(width, height, this->title.c_str());
        if (!raylib::IsWindowReady())
        {
            throw WindowCreationError{};
        }
        raylib::SetTargetFPS(targetFps);
        raylib::SetExitKey(raylib::KEY_NULL);
    }

    Window::~Window()
    {
        raylib::CloseWindow();
    }

    void Frame::DrawRectangle(const float x, const float y, const float width, const float height,
                              const raylib::Color color) const
    {
        raylib::DrawRectangleV(raylib::Vector2{.x = x, .y = y}, raylib::Vector2{.x = width, .y = height}, color);
    }

    void Frame::DrawCenteredText(const std::string& text, const int y, const int fontSize,
                                 const raylib::Color color) const
    {
        const auto x = (raylib::GetScreenWidth() - raylib::MeasureText(text.c_str(), fontSize)) / 2;
        raylib::DrawText(text.c_str(), x, y, fontSize, color);
    }

    Frame::Frame(const raylib::Color background)
    {
        raylib::BeginDrawing();
        raylib::ClearBackground(background);
    }

    Frame::~Frame()
    {
        raylib::EndDrawing();
    }

    Camera::Camera(const float targetX, const float screenX)
    {
        raylib::BeginMode2D(raylib::Camera2D{
            .offset = raylib::Vector2{.x = screenX, .y = 0.0f},
            .target = raylib::Vector2{.x = targetX, .y = 0.0f},
            .rotation = 0.0f,
            .zoom = 1.0f
        });
    }

    Camera::~Camera()
    {
        raylib::EndMode2D();
    }

    std::string AssetPath(const std::string& file)
    {
        return (std::filesystem::path{raylib::GetApplicationDirectory()} / assetFolder / file).string();
    }
}
