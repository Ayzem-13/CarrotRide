module carrotRide.sprite;

import std;
import carrotRide.geometry;

namespace carrotRide
{
    namespace
    {
        struct Placed
        {
            const Sprite& sprite;
            const Mask& mask;
            float cosine;
            float sine;
        };

        Placed Place(const Sprite& sprite, const Mask& mask)
        {
            const auto angle = sprite.rotation * std::numbers::pi_v<float> / 180.0f;
            return Placed{.sprite = sprite, .mask = mask, .cosine = std::cos(angle), .sine = std::sin(angle)};
        }

        Box BoundsOf(const Placed& placed)
        {
            const auto halfWidth = placed.sprite.cell.width * Sprite::scale / 2.0f;
            const auto halfHeight = placed.sprite.cell.height * Sprite::scale / 2.0f;
            const auto reachX = std::abs(halfWidth * placed.cosine) + std::abs(halfHeight * placed.sine);
            const auto reachY = std::abs(halfWidth * placed.sine) + std::abs(halfHeight * placed.cosine);
            return Box{.x = placed.sprite.center.x - reachX, .y = placed.sprite.center.y - reachY,
                       .width = 2.0f * reachX, .height = 2.0f * reachY};
        }

        bool IsSolidTexel(const Placed& placed, const int x, const int y)
        {
            const auto& cell = placed.sprite.cell;
            const auto inside = x >= 0 && y >= 0
                                && x < static_cast<int>(cell.width) && y < static_cast<int>(cell.height);
            return inside && placed.mask.IsSolid(static_cast<int>(cell.x) + x, static_cast<int>(cell.y) + y);
        }

        bool IsSolidAt(const Placed& placed, const Point point)
        {
            const auto& cell = placed.sprite.cell;
            const auto dx = point.x - placed.sprite.center.x;
            const auto dy = point.y - placed.sprite.center.y;
            const auto localX = (dx * placed.cosine + dy * placed.sine) / Sprite::scale + cell.width / 2.0f;
            const auto localY = (dy * placed.cosine - dx * placed.sine) / Sprite::scale + cell.height / 2.0f;
            return IsSolidTexel(placed, static_cast<int>(std::floor(localX)), static_cast<int>(std::floor(localY)));
        }
    }

    Box Animation::CellAt(const Point cellSize, const float time) const
    {
        const auto step = static_cast<int>(time / frameTime);
        const auto column = firstFrame + (loops ? step % frameCount : std::min(step, frameCount - 1));
        return Box{.x = static_cast<float>(column) * cellSize.x, .y = static_cast<float>(row) * cellSize.y,
                   .width = cellSize.x, .height = cellSize.y};
    }

    bool Mask::IsSolid(const int x, const int y) const
    {
        if (x < 0 || y < 0 || x >= width || y >= height)
        {
            return false;
        }
        return alpha[static_cast<std::size_t>(y * width + x)] > 0;
    }

    Mask::Mask(const int width, const int height, std::vector<std::uint8_t> alpha)
        : width{width}, height{height}, alpha{std::move(alpha)}
    {
        if (this->alpha.size() != static_cast<std::size_t>(width * height))
        {
            throw std::invalid_argument{"Le masque n'a pas autant de pixels que sa taille"};
        }
    }

    const Mask& Masks::Of(const Sheet sheet) const
    {
        switch (sheet)
        {
        case Sheet::PLAYER:
            return player;
        case Sheet::POST:
            return post;
        case Sheet::BEAM:
            return beam;
        case Sheet::HORSESHOE:
            return horseshoe;
        case Sheet::HURDLE:
            return hurdle;
        case Sheet::WATER_JUMP:
            return waterJump;
        case Sheet::HAY_BALES:
            return hayBales;
        case Sheet::BANNER:
            return banner;
        case Sheet::LANTERNS:
            return lanterns;
        case Sheet::GOLDEN_CARROT:
            return goldenCarrot;
        case Sheet::NOTE:
            return note;
        case Sheet::CAMERA_DRONE:
            return cameraDrone;
        case Sheet::LIGHT_RIG:
            return lightRig;
        case Sheet::GLOWSTICK:
            return glowstick;
        case Sheet::RIVAL:
            return rival;
        case Sheet::CARROT_SHOT:
            return carrotShot;
        case Sheet::IMPACT:
            return impact;
        }
        std::unreachable();
    }

    std::optional<Point> FindContact(const Sprite& first, const Mask& firstMask,
                                     const Sprite& second, const Mask& secondMask, const Point pixelGrid)
    {
        const auto a = Place(first, firstMask);
        const auto b = Place(second, secondMask);
        const auto boundsA = BoundsOf(a);
        const auto boundsB = BoundsOf(b);
        const auto left = static_cast<int>(std::floor(std::max(boundsA.x, boundsB.x) - pixelGrid.x));
        const auto right = static_cast<int>(std::ceil(std::min(boundsA.x + boundsA.width, boundsB.x + boundsB.width)
                                                      - pixelGrid.x));
        const auto top = static_cast<int>(std::floor(std::max(boundsA.y, boundsB.y) - pixelGrid.y));
        const auto bottom = static_cast<int>(std::ceil(std::min(boundsA.y + boundsA.height, boundsB.y + boundsB.height)
                                                       - pixelGrid.y));
        for (auto y = top; y < bottom; ++y)
        {
            for (auto x = left; x < right; ++x)
            {
                const auto pixel = Point{.x = pixelGrid.x + static_cast<float>(x) + 0.5f,
                                         .y = pixelGrid.y + static_cast<float>(y) + 0.5f};
                if (IsSolidAt(a, pixel) && IsSolidAt(b, pixel))
                {
                    return pixel;
                }
            }
        }
        return std::nullopt;
    }
}
