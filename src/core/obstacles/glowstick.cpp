module carrotRide.glowstick;

import std;
import carrotRide.geometry;
import carrotRide.obstacle;
import carrotRide.sprite;

namespace carrotRide
{
    namespace
    {
        constexpr float glowTime{0.1f};
    }

    void Glowstick::Update(const float deltaTime, const Box& player)
    {
        flying = flying || player.x >= triggerX;
        if (!flying)
        {
            return;
        }
        flightTime += deltaTime;
        position = Point{.x = path.from.x + path.velocity.x * flightTime,
                         .y = path.from.y + path.velocity.y * flightTime
                              + path.gravity * flightTime * flightTime / 2.0f};
    }

    bool Glowstick::Touches(const Box& box) const
    {
        return flying && GetBounds().Overlaps(box);
    }

    Box Glowstick::GetBounds() const
    {
        return Box{.x = position.x - reach, .y = position.y - reach, .width = 2.0f * reach, .height = 2.0f * reach};
    }

    std::vector<Sprite> Glowstick::GetSprites(const float time) const
    {
        if (!flying)
        {
            return {};
        }
        const auto glow = Animation{.row = colour, .frameCount = 2, .frameTime = glowTime};
        return {Sprite{.sheet = Sheet::GLOWSTICK, .cell = glow.CellAt(size, time), .center = position,
                       .rotation = spinSpeed * flightTime}};
    }

    Effect Glowstick::GetEffect() const
    {
        return Effect::END_LIVE;
    }

    Glowstick::Glowstick(const float triggerX, const Throw& path, const int colour)
        : triggerX{triggerX}, path{path}, colour{colour}, position{path.from}
    {
    }
}
