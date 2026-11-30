module carrotRide.sprite;

import carrotRide.geometry;

namespace carrotRide
{
    Box Animation::CellAt(const Point cellSize, const float time) const
    {
        const auto step = static_cast<int>(time / frameTime);
        const auto column = firstFrame + step % frameCount;
        return Box{.x = static_cast<float>(column) * cellSize.x, .y = static_cast<float>(row) * cellSize.y,
                   .width = cellSize.x, .height = cellSize.y};
    }
}
