module;

#include <raylib.h>

export module raylib;

export namespace raylib
{
    using ::Color;
    using ::Vector2;
    using ::Rectangle;
    using ::Texture2D;
    using ::RenderTexture2D;
    using ::Image;
    using ::Sound;
    using ::Camera2D;

    using ::InitWindow;
    using ::CloseWindow;
    using ::IsWindowReady;
    using ::WindowShouldClose;
    using ::SetTargetFPS;
    using ::SetExitKey;
    using ::ToggleBorderlessWindowed;
    using ::GetScreenWidth;
    using ::GetScreenHeight;
    using ::GetTime;
    using ::GetApplicationDirectory;
    using ::IsKeyDown;
    using ::IsKeyPressed;
    using ::KEY_NULL;
    using ::KEY_SPACE;
    using ::KEY_ENTER;
    using ::KEY_ESCAPE;
    using ::KEY_LEFT;
    using ::KEY_RIGHT;
    using ::KEY_UP;
    using ::KEY_DOWN;
    using ::KEY_W;
    using ::KEY_A;
    using ::KEY_S;
    using ::KEY_D;
    using ::KEY_T;
    using ::KEY_F11;

    using ::LoadRenderTexture;
    using ::IsRenderTextureValid;
    using ::UnloadRenderTexture;
    using ::BeginTextureMode;
    using ::EndTextureMode;
    using ::BeginDrawing;
    using ::EndDrawing;
    using ::ClearBackground;
    using ::BeginMode2D;
    using ::EndMode2D;
    using ::DrawRectangleV;
    using ::DrawText;
    using ::MeasureText;
    using ::LoadImage;
    using ::IsImageValid;
    using ::UnloadImage;
    using ::GetImageColor;
    using ::LoadTexture;
    using ::IsTextureValid;
    using ::UnloadTexture;
    using ::DrawTexturePro;
    using ::Fade;

    using ::InitAudioDevice;
    using ::CloseAudioDevice;
    using ::IsAudioDeviceReady;
    using ::SetMasterVolume;
    using ::LoadSound;
    using ::IsSoundValid;
    using ::UnloadSound;
    using ::PlaySound;

    constexpr Color white{.r = 255, .g = 255, .b = 255, .a = 255};
    constexpr Color black{.r = 0, .g = 0, .b = 0, .a = 255};
    constexpr Color rayWhite{.r = 245, .g = 245, .b = 245, .a = 255};
    constexpr Color red{.r = 230, .g = 41, .b = 55, .a = 255};
}
