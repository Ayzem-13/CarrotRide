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
          banner{SheetFile(Sheet::BANNER)}, lanterns{SheetFile(Sheet::LANTERNS)},
          goldenCarrot{SheetFile(Sheet::GOLDEN_CARROT)}, note{SheetFile(Sheet::NOTE)},
          cameraDrone{SheetFile(Sheet::CAMERA_DRONE)}, lightRig{SheetFile(Sheet::LIGHT_RIG)},
          glowstick{SheetFile(Sheet::GLOWSTICK)}, rival{SheetFile(Sheet::RIVAL)},
          carrotShot{SheetFile(Sheet::CARROT_SHOT)}, impact{SheetFile(Sheet::IMPACT)}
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
}
