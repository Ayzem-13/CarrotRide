module;

#include <raylib.h>

export module raylib;

export namespace raylib
{
    using ::Color;

    using ::InitWindow;
    using ::CloseWindow;
    using ::IsWindowReady;
    using ::WindowShouldClose;
    using ::SetTargetFPS;

    using ::BeginDrawing;
    using ::EndDrawing;
    using ::ClearBackground;
    using ::DrawRectangle;

    inline constexpr Color rayWhite{.r = 245, .g = 245, .b = 245, .a = 255};
    inline constexpr Color orange{.r = 255, .g = 161, .b = 0, .a = 255};
}
