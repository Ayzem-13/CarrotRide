export module carrotRide.backdrop;

import std;
import carrotRide.texture;

export namespace carrotRide
{
    struct Layer
    {
        std::string file{};
        float scroll{};
        float y{};
        int frames{1};
    };

    struct Scenery
    {
        Layer sky{};
        Layer stadium{};
        Layer hills{};
        Layer ground{};
    };
}

namespace carrotRide
{
    class ParallaxLayer
    {
    public:
        void Draw(float cameraX, float opacity, int frame) const;

        explicit ParallaxLayer(const Layer& layer);

    private:
        Texture texture;
        float scroll;
        float y;
        int frames;
    };
}

export namespace carrotRide
{
    class Backdrop
    {
    public:
        void Draw(float cameraX, float opacity = 1.0f, int frame = 0) const;

        explicit Backdrop(const Scenery& scenery);

    private:
        ParallaxLayer sky;
        ParallaxLayer stadium;
        ParallaxLayer hills;
        ParallaxLayer ground;
    };
}
