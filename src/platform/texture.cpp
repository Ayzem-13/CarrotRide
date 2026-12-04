module carrotRide.texture;

import std;
import raylib;
import carrotRide.geometry;
import carrotRide.sprite;
import carrotRide.window;

namespace carrotRide
{
    ImageLoadError::ImageLoadError(const std::string& file)
        : std::runtime_error{std::format("L'image {} n'a pas pu etre chargee", file)}
    {
    }

    void Texture::Draw(const Box& source, const Box& destination, const float rotation, const float opacity) const
    {
        const auto origin = raylib::Vector2{.x = destination.width / 2.0f, .y = destination.height / 2.0f};
        raylib::DrawTexturePro(
            texture,
            raylib::Rectangle{.x = source.x, .y = source.y, .width = source.width, .height = source.height},
            raylib::Rectangle{
                .x = destination.x + origin.x, .y = destination.y + origin.y,
                .width = destination.width, .height = destination.height
            },
            origin, rotation, raylib::Fade(raylib::white, opacity));
    }

    void Texture::DrawCentered(const Box& source, const Point center, const float rotation) const
    {
        const auto width = source.width * Sprite::scale;
        const auto height = source.height * Sprite::scale;
        Draw(source, Box{.x = center.x - width / 2.0f, .y = center.y - height / 2.0f, .width = width, .height = height},
             rotation);
    }

    Texture::Texture(const std::string& file) : texture{raylib::LoadTexture(AssetPath(file).c_str())}
    {
        if (!raylib::IsTextureValid(texture))
        {
            throw ImageLoadError{file};
        }
    }

    Texture::~Texture()
    {
        raylib::UnloadTexture(texture);
    }

    Mask Image::ToMask() const
    {
        auto alpha = std::vector<std::uint8_t>{};
        alpha.reserve(static_cast<std::size_t>(image.width * image.height));
        for (auto y = 0; y < image.height; ++y)
        {
            for (auto x = 0; x < image.width; ++x)
            {
                alpha.push_back(raylib::GetImageColor(image, x, y).a);
            }
        }
        return Mask{image.width, image.height, std::move(alpha)};
    }

    Image::Image(const std::string& file) : image{raylib::LoadImage(AssetPath(file).c_str())}
    {
        if (!raylib::IsImageValid(image))
        {
            throw ImageLoadError{file};
        }
    }

    Image::~Image()
    {
        raylib::UnloadImage(image);
    }

    std::string SheetFile(const Sheet sheet)
    {
        switch (sheet)
        {
        case Sheet::PLAYER:
            return "sprites/player.png";
        case Sheet::POST:
            return "sprites/barrier_post.png";
        case Sheet::BEAM:
            return "sprites/barrier_beam.png";
        case Sheet::HORSESHOE:
            return "sprites/horseshoe.png";
        case Sheet::HURDLE:
            return "sprites/hurdle.png";
        case Sheet::WATER_JUMP:
            return "sprites/water_jump.png";
        case Sheet::HAY_BALES:
            return "sprites/hay_bales.png";
        case Sheet::BANNER:
            return "sprites/banner.png";
        case Sheet::LANTERNS:
            return "sprites/lanterns.png";
        case Sheet::GOLDEN_CARROT:
            return "sprites/golden_carrot.png";
        case Sheet::NOTE:
            return "sprites/note.png";
        case Sheet::CAMERA_DRONE:
            return "sprites/camera_drone.png";
        case Sheet::LIGHT_RIG:
            return "sprites/light_rig.png";
        case Sheet::GLOWSTICK:
            return "sprites/glowstick.png";
        case Sheet::RIVAL:
            return "sprites/rival.png";
        case Sheet::CARROT_SHOT:
            return "sprites/carrot_shot.png";
        case Sheet::IMPACT:
            return "sprites/impact.png";
        }
        std::unreachable();
    }

    Masks LoadMasks()
    {
        return Masks{
            .player = Image{SheetFile(Sheet::PLAYER)}.ToMask(),
            .post = Image{SheetFile(Sheet::POST)}.ToMask(),
            .beam = Image{SheetFile(Sheet::BEAM)}.ToMask(),
            .horseshoe = Image{SheetFile(Sheet::HORSESHOE)}.ToMask(),
            .hurdle = Image{SheetFile(Sheet::HURDLE)}.ToMask(),
            .waterJump = Image{SheetFile(Sheet::WATER_JUMP)}.ToMask(),
            .hayBales = Image{SheetFile(Sheet::HAY_BALES)}.ToMask(),
            .banner = Image{SheetFile(Sheet::BANNER)}.ToMask(),
            .lanterns = Image{SheetFile(Sheet::LANTERNS)}.ToMask(),
            .goldenCarrot = Image{SheetFile(Sheet::GOLDEN_CARROT)}.ToMask(),
            .note = Image{SheetFile(Sheet::NOTE)}.ToMask(),
            .cameraDrone = Image{SheetFile(Sheet::CAMERA_DRONE)}.ToMask(),
            .lightRig = Image{SheetFile(Sheet::LIGHT_RIG)}.ToMask(),
            .glowstick = Image{SheetFile(Sheet::GLOWSTICK)}.ToMask(),
            .rival = Image{SheetFile(Sheet::RIVAL)}.ToMask(),
            .carrotShot = Image{SheetFile(Sheet::CARROT_SHOT)}.ToMask(),
            .impact = Image{SheetFile(Sheet::IMPACT)}.ToMask()
        };
    }
}
