export module carrotRide.texture;

import std;
import raylib;
import carrotRide.geometry;
import carrotRide.sprite;

export namespace carrotRide
{
    class ImageLoadError : public std::runtime_error
    {
    public:
        explicit ImageLoadError(const std::string& file);
    };

    class Texture
    {
    public:
        void Draw(const Box& source, const Box& destination, float rotation = 0.0f, float opacity = 1.0f) const;
        void DrawCentered(const Box& source, Point center, float rotation = 0.0f) const;

        inline float GetWidth() const { return static_cast<float>(texture.width); }
        inline float GetHeight() const { return static_cast<float>(texture.height); }
        inline Box GetBounds() const { return Box{.width = GetWidth(), .height = GetHeight()}; }

        explicit Texture(const std::string& file);
        ~Texture();

        Texture(const Texture&) = delete;
        Texture& operator=(const Texture&) = delete;
        Texture(Texture&&) = delete;
        Texture& operator=(Texture&&) = delete;

    private:
        raylib::Texture2D texture;
    };

    class Image
    {
    public:
        Mask ToMask() const;

        explicit Image(const std::string& file);
        ~Image();

        Image(const Image&) = delete;
        Image& operator=(const Image&) = delete;
        Image(Image&&) = delete;
        Image& operator=(Image&&) = delete;

    private:
        raylib::Image image;
    };

    std::string SheetFile(Sheet sheet);
    Masks LoadMasks();
}
