module carrotRide.item;

import std;
import carrotRide.geometry;
import carrotRide.obstacle;
import carrotRide.sprite;

namespace carrotRide
{
    void Item::Update(float, const Box&)
    {
    }

    bool Item::Touches(const Box& box) const
    {
        return GetBounds().Overlaps(box);
    }

    Box Item::GetBounds() const
    {
        const auto width = kind.size.x * Sprite::scale;
        const auto height = kind.size.y * Sprite::scale;
        return Box{.x = center.x - width / 2.0f, .y = center.y - height / 2.0f, .width = width, .height = height};
    }

    std::vector<Sprite> Item::GetSprites(const float time) const
    {
        return {Sprite{.sheet = kind.sheet, .cell = kind.animation.CellAt(kind.size, time), .center = center}};
    }

    Effect Item::GetEffect() const
    {
        return kind.effect;
    }

    Item::Item(const ItemKind& kind, const Point center) : kind{kind}, center{center}
    {
    }
}
