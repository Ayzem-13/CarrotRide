module carrotRide.zapper;

import std;
import carrotRide.geometry;
import carrotRide.obstacle;

namespace carrotRide
{
    namespace
    {
        bool CircleTouches(const Point center, const float radius, const Box& box)
        {
            const auto nearestX = std::clamp(center.x, box.x, box.x + box.width);
            const auto nearestY = std::clamp(center.y, box.y, box.y + box.height);
            return std::hypot(center.x - nearestX, center.y - nearestY) < radius;
        }
    }

    void Zapper::Update(float, const Box&)
    {
    }

    bool Zapper::Touches(const Box& box) const
    {
        const auto length = std::hypot(end.x - start.x, end.y - start.y);
        const auto alongX = (end.x - start.x) / length;
        const auto alongY = (end.y - start.y) / length;
        const auto offsetX = box.x + box.width / 2.0f - (start.x + end.x) / 2.0f;
        const auto offsetY = box.y + box.height / 2.0f - (start.y + end.y) / 2.0f;
        const auto distanceAlong = std::abs(offsetX * alongX + offsetY * alongY);
        const auto distanceAcross = std::abs(offsetY * alongX - offsetX * alongY);
        const auto boxReachAlong = (box.width * std::abs(alongX) + box.height * std::abs(alongY)) / 2.0f;
        const auto boxReachAcross = (box.width * std::abs(alongY) + box.height * std::abs(alongX)) / 2.0f;

        const auto barReachX = (length * std::abs(alongX) + thickness * std::abs(alongY)) / 2.0f;
        const auto barReachY = (length * std::abs(alongY) + thickness * std::abs(alongX)) / 2.0f;

        const auto overlapsX = std::abs(offsetX) < barReachX + box.width / 2.0f;
        const auto overlapsY = std::abs(offsetY) < barReachY + box.height / 2.0f;
        const auto overlapsAlong = distanceAlong < length / 2.0f + boxReachAlong;
        const auto overlapsAcross = distanceAcross < thickness / 2.0f + boxReachAcross;
        const auto touchesBar = overlapsX && overlapsY && overlapsAlong && overlapsAcross;
        const auto radius = thickness / 2.0f;
        return touchesBar || CircleTouches(start, radius, box) || CircleTouches(end, radius, box);
    }

    Box Zapper::GetBounds() const
    {
        const auto radius = thickness / 2.0f;
        const auto left = std::min(start.x, end.x) - radius;
        const auto top = std::min(start.y, end.y) - radius;
        return Box{
            .x = left,
            .y = top,
            .width = std::max(start.x, end.x) + radius - left,
            .height = std::max(start.y, end.y) + radius - top
        };
    }

    Zapper::Zapper(const Point start, const Point end, const float thickness)
        : start{start}, end{end}, thickness{thickness}
    {
    }

    void RotatingZapper::Update(const float deltaTime, const Box&)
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
