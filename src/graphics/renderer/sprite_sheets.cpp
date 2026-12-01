module carrotRide.spriteSheets;

import std;
import carrotRide.sprite;
import carrotRide.texture;

namespace carrotRide
{
    SpriteSheets::SpriteSheets()
        : player{SheetFile(Sheet::PLAYER)}, post{SheetFile(Sheet::POST)}, beam{SheetFile(Sheet::BEAM)},
          horseshoe{SheetFile(Sheet::HORSESHOE)}, hurdle{SheetFile(Sheet::HURDLE)},
          waterJump{SheetFile(Sheet::WATER_JUMP)}, hayBales{SheetFile(Sheet::HAY_BALES)},
          banner{SheetFile(Sheet::BANNER)}, lanterns{SheetFile(Sheet::LANTERNS)}
    {
    }

    void SpriteSheets::Draw(const Sprite& sprite) const
    {
        Of(sprite.sheet).DrawCentered(sprite.cell, sprite.center, sprite.rotation);
    }

    const Texture& SpriteSheets::Of(const Sheet sheet) const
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
        }
        std::unreachable();
    }
}
