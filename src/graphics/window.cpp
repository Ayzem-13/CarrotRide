module carrotRide.window;

import std;
import raylib;

namespace carrotRide
{
    namespace
    {
        const std::string assetFolder{"assets"};
        constexpr auto azertyZ = raylib::KEY_W;
        constexpr auto azertyQ = raylib::KEY_A;
        constexpr auto azertyS = raylib::KEY_S;
        constexpr auto azertyD = raylib::KEY_D;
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

    bool Window::IsF11Pressed() const
    {
        return raylib::IsKeyPressed(raylib::KEY_F11);
    }

    void Window::ToggleFullscreen()
    {
        raylib::ToggleBorderlessWindowed();
    }

    bool Window::IsLeftPressed() const
    {
        return raylib::IsKeyPressed(raylib::KEY_LEFT);
    }

    bool Window::IsRightPressed() const
    {
        return raylib::IsKeyPressed(raylib::KEY_RIGHT);
    }

    bool Window::IsUpPressed() const
    {
        return raylib::IsKeyPressed(raylib::KEY_UP);
    }

    bool Window::IsDownPressed() const
    {
        return raylib::IsKeyPressed(raylib::KEY_DOWN);
    }

    bool Window::IsZPressed() const
    {
        return raylib::IsKeyPressed(azertyZ);
    }

    bool Window::IsQPressed() const
    {
        return raylib::IsKeyPressed(azertyQ);
    }

    bool Window::IsSPressed() const
    {
        return raylib::IsKeyPressed(azertyS);
    }

    bool Window::IsDPressed() const
    {
        return raylib::IsKeyPressed(azertyD);
    }

    bool Window::IsTPressed() const
    {
        return raylib::IsKeyPressed(raylib::KEY_T);
    }

    Window::Window(const int width, const int height, const std::string& title, const int targetFps) : title{title}
    {
        raylib::InitWindow(width, height, this->title.c_str());
        if (!raylib::IsWindowReady())
        {
            throw WindowCreationError{};
        }
        canvas = raylib::LoadRenderTexture(width, height);
        if (!raylib::IsRenderTextureValid(canvas))
        {
            raylib::CloseWindow();
            throw WindowCreationError{};
        }
        raylib::SetTargetFPS(targetFps);
        raylib::SetExitKey(raylib::KEY_NULL);
    }

    Window::~Window()
    {
        raylib::UnloadRenderTexture(canvas);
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
        const auto x = (canvas.get().texture.width - raylib::MeasureText(text.c_str(), fontSize)) / 2;
        raylib::DrawText(text.c_str(), x, y, fontSize, color);
    }

    Frame::Frame(const Window& window, const raylib::Color background) : canvas{window.GetCanvas()}
    {
        raylib::BeginTextureMode(canvas.get());
        raylib::ClearBackground(background);
    }

    Frame::~Frame()
    {
        raylib::EndTextureMode();
        const auto& image = canvas.get().texture;
        const auto width = static_cast<float>(image.width);
        const auto height = static_cast<float>(image.height);
        const auto screenWidth = static_cast<float>(raylib::GetScreenWidth());
        const auto screenHeight = static_cast<float>(raylib::GetScreenHeight());
        const auto zoom = std::min(screenWidth / width, screenHeight / height);
        raylib::BeginDrawing();
        raylib::ClearBackground(raylib::black);
        raylib::DrawTexturePro(image, raylib::Rectangle{.x = 0.0f, .y = 0.0f, .width = width, .height = -height},
                               raylib::Rectangle{.x = (screenWidth - width * zoom) / 2.0f,
                                                 .y = (screenHeight - height * zoom) / 2.0f,
                                                 .width = width * zoom, .height = height * zoom},
                               raylib::Vector2{}, 0.0f, raylib::white);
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

    std::filesystem::path ApplicationFolder()
    {
        return std::filesystem::path{raylib::GetApplicationDirectory()};
    }

    std::string AssetPath(const std::string& file)
    {
        return (ApplicationFolder() / assetFolder / file).string();
    }
}
