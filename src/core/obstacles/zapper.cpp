module carrotRide.zapper;

import std;
import carrotRide.geometry;
import carrotRide.obstacle;

namespace carrotRide
{
    void Zapper::Update(float)
    {
    }

    bool Zapper::Touches(const Box& box) const
    {
        const auto bounds = Zapper::GetBounds();
        const auto length = std::hypot(end.x - start.x, end.y - start.y);
        const auto alongX = (end.x - start.x) / length;
        const auto alongY = (end.y - start.y) / length;
        const auto offsetX = box.x + box.width / 2.0f - (start.x + end.x) / 2.0f;
        const auto offsetY = box.y + box.height / 2.0f - (start.y + end.y) / 2.0f;
        const auto distanceAlong = std::abs(offsetX * alongX + offsetY * alongY);
        const auto distanceAcross = std::abs(offsetY * alongX - offsetX * alongY);
        const auto boxReachAlong = (box.width * std::abs(alongX) + box.height * std::abs(alongY)) / 2.0f;
        const auto boxReachAcross = (box.width * std::abs(alongY) + box.height * std::abs(alongX)) / 2.0f;

        const auto overlapsX = box.x < bounds.x + bounds.width && bounds.x < box.x + box.width;
        const auto overlapsY = box.y < bounds.y + bounds.height && bounds.y < box.y + box.height;
        const auto overlapsAlong = distanceAlong < length / 2.0f + boxReachAlong;
        const auto overlapsAcross = distanceAcross < thickness / 2.0f + boxReachAcross;
        return overlapsX && overlapsY && overlapsAlong && overlapsAcross;
    }

    Box Zapper::GetBounds() const
    {
        const auto length = std::hypot(end.x - start.x, end.y - start.y);
        const auto alongX = std::abs(end.x - start.x) / length;
        const auto alongY = std::abs(end.y - start.y) / length;
        const auto halfWidth = (length * alongX + thickness * alongY) / 2.0f;
        const auto halfHeight = (length * alongY + thickness * alongX) / 2.0f;
        const auto middleX = (start.x + end.x) / 2.0f;
        const auto middleY = (start.y + end.y) / 2.0f;
        return Box{
            .x = middleX - halfWidth,
            .y = middleY - halfHeight,
            .width = 2.0f * halfWidth,
            .height = 2.0f * halfHeight
        };
    }

    Zapper::Zapper(const Point start, const Point end, const float thickness)
        : start{start}, end{end}, thickness{thickness}
    {
    }

    void RotatingZapper::Update(const float deltaTime)
    {
        angle += angularSpeed * deltaTime;
        const auto halfBar = Point{.x = halfLength * std::cos(angle), .y = halfLength * std::sin(angle)};
        start = Point{.x = center.x - halfBar.x, .y = center.y - halfBar.y};
        end = Point{.x = center.x + halfBar.x, .y = center.y + halfBar.y};
    }

    Box RotatingZapper::GetBounds() const
    {
        const auto radius = halfLength + thickness / 2.0f;
        return Box{
            .x = center.x - radius,
            .y = center.y - radius,
            .width = 2.0f * radius,
            .height = 2.0f * radius
        };
    }

    RotatingZapper::RotatingZapper(const Point start, const Point end, const float thickness, const float angularSpeed)
        : Zapper{start, end, thickness},
          center{.x = (start.x + end.x) / 2.0f, .y = (start.y + end.y) / 2.0f},
          halfLength{std::hypot(end.x - start.x, end.y - start.y) / 2.0f},
          angle{std::atan2(end.y - start.y, end.x - start.x)},
          angularSpeed{angularSpeed}
    {
    }
}
