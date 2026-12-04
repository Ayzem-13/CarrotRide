module carrotRide.zapper;

import std;
import carrotRide.geometry;
import carrotRide.obstacle;
import carrotRide.sprite;

namespace carrotRide
{
    namespace
    {
        constexpr Point postCell{.x = 34.0f, .y = 24.0f};
        constexpr Point beamCell{.x = 22.0f, .y = 16.0f};
        constexpr Animation beam{.frameCount = 3, .frameTime = 0.1f};
        constexpr float beamOverlap{1.0f};

        float PostReach()
        {
            return std::hypot(postCell.x, postCell.y) * Sprite::scale / 2.0f;
        }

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
        return touchesBar || CircleTouches(start, PostReach(), box) || CircleTouches(end, PostReach(), box);
    }

    Box Zapper::GetBounds() const
    {
        const auto radius = PostReach();
        const auto left = std::min(start.x, end.x) - radius;
        const auto top = std::min(start.y, end.y) - radius;
        return Box{
            .x = left,
            .y = top,
            .width = std::max(start.x, end.x) + radius - left,
            .height = std::max(start.y, end.y) + radius - top
        };
    }

    std::vector<Sprite> Zapper::GetSprites(const float time) const
    {
        const auto length = std::hypot(end.x - start.x, end.y - start.y);
        const auto direction = Point{.x = (end.x - start.x) / length, .y = (end.y - start.y) / length};
        const auto rotation = std::atan2(direction.y, direction.x) * 180.0f / std::numbers::pi_v<float> - 90.0f;
        const auto tileLength = (beamCell.y - beamOverlap) * Sprite::scale;
        const auto tiles = static_cast<int>(std::ceil(length / tileLength));
        const auto first = (length - static_cast<float>(tiles - 1) * tileLength) / 2.0f;
        const auto cell = beam.CellAt(beamCell, time);
        auto sprites = std::vector<Sprite>{};
        for (auto i = 0; i < tiles; ++i)
        {
            const auto distance = first + static_cast<float>(i) * tileLength;
            const auto center = Point{.x = start.x + direction.x * distance, .y = start.y + direction.y * distance};
            sprites.push_back(Sprite{.sheet = beamSheet, .cell = cell, .center = center, .rotation = rotation});
        }
        const auto post = Box{.width = postCell.x, .height = postCell.y};
        sprites.push_back(Sprite{.sheet = postSheet, .cell = post, .center = start, .rotation = rotation});
        sprites.push_back(Sprite{.sheet = postSheet, .cell = post, .center = end, .rotation = rotation + 180.0f});
        return sprites;
    }

    Zapper::Zapper(const Point start, const Point end, const float thickness, const Sheet postSheet,
                   const Sheet beamSheet)
        : start{start}, end{end}, thickness{thickness}, postSheet{postSheet}, beamSheet{beamSheet}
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
        const auto radius = halfLength + PostReach();
        return Box{
            .x = center.x - radius,
            .y = center.y - radius,
            .width = 2.0f * radius,
            .height = 2.0f * radius
        };
    }

    RotatingZapper::RotatingZapper(const Point start, const Point end, const float thickness, const float angularSpeed,
                                   const Sheet postSheet, const Sheet beamSheet)
        : Zapper{start, end, thickness, postSheet, beamSheet},
          center{.x = (start.x + end.x) / 2.0f, .y = (start.y + end.y) / 2.0f},
          halfLength{std::hypot(end.x - start.x, end.y - start.y) / 2.0f},
          angle{std::atan2(end.y - start.y, end.x - start.x)},
          angularSpeed{angularSpeed}
    {
    }
}
