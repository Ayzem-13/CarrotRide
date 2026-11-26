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
    using ::IsKeyDown;
    using ::KEY_SPACE;

    using ::BeginDrawing;
    using ::EndDrawing;
    using ::ClearBackground;
    using ::BeginMode2D;
    using ::EndMode2D;
    using ::DrawRectangleV;

    constexpr Color rayWhite{.r = 245, .g = 245, .b = 245, .a = 255};
    constexpr Color orange{.r = 255, .g = 161, .b = 0, .a = 255};
    constexpr Color darkGray{.r = 80, .g = 80, .b = 80, .a = 255};
}
