module carrotRide.backdrop;

import std;
import carrotRide.geometry;
import carrotRide.sprite;
import carrotRide.texture;

namespace carrotRide
{
    ParallaxLayer::ParallaxLayer(const Layer& layer)
        : texture{layer.file}, scroll{layer.scroll}, y{layer.y}, frames{layer.frames}
    {
    }

    void ParallaxLayer::Draw(const float cameraX, const float opacity, const int frame) const
    {
        const auto frameHeight = texture.GetHeight() / static_cast<float>(frames);
        const auto source = Box{.y = static_cast<float>(frame % frames) * frameHeight, .width = texture.GetWidth(),
                                .height = frameHeight};
        const auto width = source.width * Sprite::scale;
        const auto height = source.height * Sprite::scale;
        const auto left = -std::fmod(cameraX * scroll, width);
        texture.Draw(source, Box{.x = left, .y = y, .width = width, .height = height}, 0.0f, opacity);
        texture.Draw(source, Box{.x = left + width, .y = y, .width = width, .height = height}, 0.0f, opacity);
    }

    Backdrop::Backdrop(const Scenery& scenery)
        : sky{scenery.sky}, stadium{scenery.stadium}, hills{scenery.hills}, ground{scenery.ground}
    {
    }

    void Backdrop::Draw(const float cameraX, const float opacity, const int frame) const
    {
        sky.Draw(cameraX, opacity, frame);
        stadium.Draw(cameraX, opacity, frame);
        hills.Draw(cameraX, opacity, frame);
        ground.Draw(cameraX, opacity, frame);
    }
}
