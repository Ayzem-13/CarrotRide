module carrotRide.spriteSheets;

import std;
import carrotRide.sprite;
import carrotRide.texture;

namespace carrotRide
{
    SpriteSheets::SpriteSheets()
    {
        for (const auto sheet : allSheets)
        {
            textures.emplace(sheet, SheetFile(sheet));
        }
    }

    void SpriteSheets::Draw(const Sprite& sprite) const
    {
        textures.at(sprite.sheet).DrawCentered(sprite.cell, sprite.center, sprite.rotation);
    }
}
