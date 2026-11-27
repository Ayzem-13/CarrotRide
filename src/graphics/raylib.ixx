module;

#include <raylib.h>

export module raylib;

export namespace raylib
{
    using ::Color;
    using ::Vector2;
    using ::Camera2D;

    using ::InitWindow;
    using ::CloseWindow;
    using ::IsWindowReady;
    using ::WindowShouldClose;
    using ::SetTargetFPS;
    using ::GetScreenWidth;
    using ::IsKeyDown;
    using ::IsKeyPressed;
    using ::KEY_SPACE;
    using ::KEY_ENTER;

    using ::BeginDrawing;
    using ::EndDrawing;
    using ::ClearBackground;
    using ::BeginMode2D;
    using ::EndMode2D;
    using ::DrawRectangleV;
    using ::DrawLineEx;
    using ::DrawCircleV;
    using ::DrawText;
    using ::MeasureText;

    constexpr Color rayWhite{.r = 245, .g = 245, .b = 245, .a = 255};
    constexpr Color orange{.r = 255, .g = 161, .b = 0, .a = 255};
    constexpr Color gold{.r = 255, .g = 203, .b = 0, .a = 255};
    constexpr Color gray{.r = 130, .g = 130, .b = 130, .a = 255};
    constexpr Color darkGray{.r = 80, .g = 80, .b = 80, .a = 255};
    constexpr Color red{.r = 230, .g = 41, .b = 55, .a = 255};
}
