module carrotRide.texture;

import std;
import raylib;
import carrotRide.geometry;
import carrotRide.window;

namespace carrotRide
{
    TextureLoadError::TextureLoadError(const std::string& file)
        : std::runtime_error{std::format("L'image {} n'a pas pu etre chargee", file)}
    {
    }

    void Texture::Draw(const Box& source, const Box& destination, const float rotation) const
    {
        const auto origin = raylib::Vector2{.x = destination.width / 2.0f, .y = destination.height / 2.0f};
        raylib::DrawTexturePro(
            texture,
            raylib::Rectangle{.x = source.x, .y = source.y, .width = source.width, .height = source.height},
            raylib::Rectangle{
                .x = destination.x + origin.x, .y = destination.y + origin.y,
                .width = destination.width, .height = destination.height
            },
            origin, rotation, raylib::white);
    }

    Texture::Texture(const std::string& file) : texture{raylib::LoadTexture(AssetPath(file).c_str())}
    {
        if (!raylib::IsTextureValid(texture))
        {
            throw TextureLoadError{file};
        }
    }

    Texture::~Texture()
    {
        raylib::UnloadTexture(texture);
    }
}
