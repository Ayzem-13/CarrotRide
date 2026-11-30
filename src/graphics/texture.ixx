export module carrotRide.texture;

import std;
import raylib;
import carrotRide.geometry;

export namespace carrotRide
{
    class TextureLoadError : public std::runtime_error
    {
    public:
        explicit TextureLoadError(const std::string& file);
    };

    class Texture
    {
    public:
        void Draw(const Box& source, const Box& destination, float rotation = 0.0f) const;

        inline float GetWidth() const { return static_cast<float>(texture.width); }
        inline float GetHeight() const { return static_cast<float>(texture.height); }

        explicit Texture(const std::string& file);
        ~Texture();

        Texture(const Texture&) = delete;
        Texture& operator=(const Texture&) = delete;
        Texture(Texture&&) = delete;
        Texture& operator=(Texture&&) = delete;

    private:
        raylib::Texture2D texture;
    };
}
