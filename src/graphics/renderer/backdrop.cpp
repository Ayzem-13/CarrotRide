module carrotRide.backdrop;

import std;
import carrotRide.geometry;
import carrotRide.sprite;
import carrotRide.texture;

namespace carrotRide
{
    ParallaxLayer::ParallaxLayer(const Layer& layer) : texture{layer.file}, scroll{layer.scroll}, y{layer.y}
    {
    }

    void ParallaxLayer::Draw(const float cameraX) const
    {
        const auto width = texture.GetWidth() * Sprite::scale;
        const auto height = texture.GetHeight() * Sprite::scale;
        const auto left = -std::fmod(cameraX * scroll, width);
        texture.Draw(texture.GetBounds(), Box{.x = left, .y = y, .width = width, .height = height});
        texture.Draw(texture.GetBounds(), Box{.x = left + width, .y = y, .width = width, .height = height});
    }

    Backdrop::Backdrop(const Scenery& scenery)
        : sky{scenery.sky}, stadium{scenery.stadium}, hills{scenery.hills}, ground{scenery.ground}
    {
    }

    void Backdrop::Draw(const float cameraX) const
    {
        sky.Draw(cameraX);
        stadium.Draw(cameraX);
        hills.Draw(cameraX);
        ground.Draw(cameraX);
    }
}
