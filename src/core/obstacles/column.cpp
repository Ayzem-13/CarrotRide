module carrotRide.column;

import std;
import carrotRide.geometry;
import carrotRide.obstacle;
import carrotRide.sprite;

namespace carrotRide
{
    namespace
    {
        int MiddlesWithin(const ColumnKind& kind, const float maxLength)
        {
            const auto room = (maxLength - kind.ShortestLength()) / (kind.middle * Sprite::scale);
            return std::max(static_cast<int>(std::floor(room)), 0);
        }

        Box PlaceColumn(const ColumnKind& kind, const float centerX, const int middles)
        {
            const auto width = kind.width * Sprite::scale;
            const auto length = kind.ShortestLength() + static_cast<float>(middles) * kind.middle * Sprite::scale;
            return Box{.x = centerX - width / 2.0f, .y = world::wallThickness, .width = width, .height = length};
        }
    }

    void Column::Update(float, const Box&)
    {
    }

    bool Column::Touches(const Box& box) const
    {
        return bounds.Overlaps(box);
    }

    Box Column::GetBounds() const
    {
        return bounds;
    }

    std::vector<Sprite> Column::GetSprites(const float time) const
    {
        const auto frameHeight = kind.topEnd + kind.middle + kind.bottomEnd;
        const auto frameX = kind.animation.CellAt(Point{.x = kind.width, .y = frameHeight}, time).x;
        auto sprites = std::vector<Sprite>{};
        auto top = bounds.y;
        const auto stack = [&](const float partY, const float partHeight)
        {
            const auto center = Point{.x = bounds.x + bounds.width / 2.0f,
                                      .y = top + partHeight * Sprite::scale / 2.0f};
            sprites.push_back(Sprite{
                .sheet = kind.sheet, .cell = Box{.x = frameX, .y = partY, .width = kind.width, .height = partHeight},
                .center = center
            });
            top += partHeight * Sprite::scale;
        };
        stack(0.0f, kind.topEnd);
        for (auto index = 0; index < middles; ++index)
        {
            stack(kind.topEnd, kind.middle);
        }
        stack(kind.topEnd + kind.middle, kind.bottomEnd);
        return sprites;
    }

    Effect Column::GetEffect() const
    {
        return Effect::END_LIVE;
    }

    Column::Column(const ColumnKind& kind, const float centerX, const float maxLength)
        : kind{kind}, middles{MiddlesWithin(kind, maxLength)}, bounds{PlaceColumn(kind, centerX, middles)}
    {
    }
}
