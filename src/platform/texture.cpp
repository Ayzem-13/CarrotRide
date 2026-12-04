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
            return "sprites/hippodrome/player.png";
        case Sheet::POST:
            return "sprites/hippodrome/barrier_post.png";
        case Sheet::BEAM:
            return "sprites/hippodrome/barrier_beam.png";
        case Sheet::HORSESHOE:
            return "sprites/common/horseshoe.png";
        case Sheet::HURDLE:
            return "sprites/hippodrome/hurdle.png";
        case Sheet::WATER_JUMP:
            return "sprites/hippodrome/water_jump.png";
        case Sheet::HAY_BALES:
            return "sprites/hippodrome/hay_bales.png";
        case Sheet::BANNER:
            return "sprites/hippodrome/banner.png";
        case Sheet::LANTERNS:
            return "sprites/hippodrome/lanterns.png";
        case Sheet::GOLDEN_CARROT:
            return "sprites/live/golden_carrot.png";
        case Sheet::NOTE:
            return "sprites/live/note.png";
        case Sheet::CAMERA_DRONE:
            return "sprites/live/camera_drone.png";
        case Sheet::LIGHT_RIG:
            return "sprites/live/light_rig.png";
        case Sheet::GLOWSTICK:
            return "sprites/live/glowstick.png";
        case Sheet::RIVAL:
            return "sprites/hippodrome/rival.png";
        case Sheet::CARROT_SHOT:
            return "sprites/common/carrot_shot.png";
        case Sheet::IMPACT:
            return "sprites/common/impact.png";
        case Sheet::PLAYER_SPACESUIT:
            return "sprites/orbit/player.png";
        case Sheet::RIVAL_SPACESUIT:
            return "sprites/orbit/rival.png";
        case Sheet::LASER_POST:
            return "sprites/orbit/laser_post.png";
        case Sheet::LASER_BEAM:
            return "sprites/orbit/laser_beam.png";
        case Sheet::METEOR:
            return "sprites/orbit/meteor.png";
        case Sheet::CARGO_CRATES:
            return "sprites/orbit/cargo_crates.png";
        case Sheet::SOLAR_COLLECTOR:
            return "sprites/orbit/solar_collector.png";
        case Sheet::FUEL_TANK:
            return "sprites/orbit/fuel_tank.png";
        case Sheet::ROBOT_ARM:
            return "sprites/orbit/robot_arm.png";
        case Sheet::CABLE_LIGHTS:
            return "sprites/orbit/cable_lights.png";
        }
        std::unreachable();
    }

    Masks LoadMasks()
    {
        auto masks = std::map<Sheet, Mask>{};
        for (const auto sheet : allSheets)
        {
            masks.emplace(sheet, Image{SheetFile(sheet)}.ToMask());
        }
        return Masks{std::move(masks)};
    }
}
