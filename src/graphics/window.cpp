module carrotRide.window;

import std;
import raylib;

namespace carrotRide
{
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

    Window::Window(const int width, const int height, const std::string& title, const int targetFps) : title{title}
    {
        raylib::InitWindow(width, height, this->title.c_str());
        if (!raylib::IsWindowReady())
        {
            throw WindowCreationError{};
        }
        raylib::SetTargetFPS(targetFps);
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

    void Frame::DrawLine(const float startX, const float startY, const float endX, const float endY,
                         const float thickness, const raylib::Color color) const
    {
        raylib::DrawLineEx(raylib::Vector2{.x = startX, .y = startY}, raylib::Vector2{.x = endX, .y = endY}, thickness,
                           color);
    }

    void Frame::DrawCircle(const float x, const float y, const float radius, const raylib::Color color) const
    {
        raylib::DrawCircleV(raylib::Vector2{.x = x, .y = y}, radius, color);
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
}
