module carrotRide.prop;

import std;
import carrotRide.geometry;
import carrotRide.sprite;

namespace carrotRide
{
    namespace
    {
        Box PlaceProp(const PropKind& kind, const float left)
        {
            const auto width = kind.size.x * Sprite::scale;
            const auto height = kind.size.y * Sprite::scale;
            const auto top = kind.anchor == Anchor::TRACK
                                 ? world::height - world::wallThickness - height
                                 : world::wallThickness;
            return Box{.x = left, .y = top, .width = width, .height = height};
        }
    }

    void Prop::Update(float, const Box&)
    {
    }

    bool Prop::Touches(const Box& box) const
    {
        return bounds.Overlaps(box);
    }

    Box Prop::GetBounds() const
    {
        return bounds;
    }

    std::vector<Sprite> Prop::GetSprites(float) const
    {
        return {Sprite{
            .sheet = kind.sheet,
            .cell = Box{.width = kind.size.x, .height = kind.size.y},
            .center = Point{.x = bounds.x + bounds.width / 2.0f, .y = bounds.y + bounds.height / 2.0f}
        }};
    }

    Prop::Prop(const PropKind& kind, const float left) : kind{kind}, bounds{PlaceProp(kind, left)}
    {
    }
}
