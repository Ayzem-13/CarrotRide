#include <catch2/catch_all.hpp>

import std;
import carrotRide.geometry;
import carrotRide.sprite;

using namespace carrotRide;

namespace
{
    Mask Full(const int width, const int height)
    {
        return Mask{width, height, std::vector<std::uint8_t>(static_cast<std::size_t>(width * height), 255)};
    }

    Sprite At(const float x, const float y, const Mask& mask, const float rotation = 0.0f)
    {
        return Sprite{
            .cell = Box{.width = static_cast<float>(mask.GetWidth()), .height = static_cast<float>(mask.GetHeight())},
            .center = Point{.x = x, .y = y},
            .rotation = rotation
        };
    }

    bool Touch(const Sprite& first, const Mask& firstMask, const Sprite& second, const Mask& secondMask)
    {
        return FindContact(first, firstMask, second, secondMask).has_value();
    }
}

TEST_CASE("Pixel plein ou vide", "[Collision]")
{
    const auto mask = Mask{2, 1, {255, 0}};
    REQUIRE(mask.IsSolid(0, 0));
    REQUIRE_FALSE(mask.IsSolid(1, 0));
    REQUIRE_FALSE(mask.IsSolid(2, 0));
    REQUIRE_FALSE(mask.IsSolid(-1, 0));
}

TEST_CASE("Deux pixels qui se chevauchent", "[Collision]")
{
    const auto dot = Full(1, 1);
    const auto first = At(10.0f, 10.0f, dot);
    REQUIRE(Touch(first, dot, At(11.4f, 10.0f, dot), dot));
    REQUIRE_FALSE(Touch(first, dot, At(13.0f, 10.0f, dot), dot));
}

TEST_CASE("Le point de contact est un pixel commun", "[Collision]")
{
    const auto dot = Full(1, 1);
    REQUIRE(FindContact(At(10.0f, 10.0f, dot), dot, At(11.4f, 10.0f, dot), dot) == Point{.x = 10.5f, .y = 9.5f});
}

TEST_CASE("Grille des pixels de l'ecran decalee par la camera", "[Collision]")
{
    const auto dot = Full(1, 1);
    const auto first = At(10.0f, 10.0f, dot);
    const auto second = At(11.8f, 10.0f, dot);
    REQUIRE_FALSE(FindContact(first, dot, second, dot).has_value());
    REQUIRE(FindContact(first, dot, second, dot, Point{.x = 0.4f}) == Point{.x = 10.9f, .y = 9.5f});
}

TEST_CASE("Un trou transparent ne touche pas", "[Collision]")
{
    auto alpha = std::vector<std::uint8_t>(9, 255);
    alpha[4] = 0;
    const auto ring = Mask{3, 3, alpha};
    const auto dot = Full(1, 1);
    const auto ringSprite = At(10.0f, 10.0f, ring);
    REQUIRE_FALSE(Touch(ringSprite, ring, At(10.0f, 10.0f, dot), dot));
    REQUIRE(Touch(ringSprite, ring, At(8.0f, 10.0f, dot), dot));
}

TEST_CASE("Sprite tourne comme dans Raylib", "[Collision]")
{
    const auto halfBar = Mask{2, 1, {255, 0}};
    const auto dot = Full(1, 1);
    const auto above = At(10.0f, 8.0f, dot);
    REQUIRE_FALSE(Touch(At(10.0f, 10.0f, halfBar), halfBar, above, dot));
    REQUIRE(Touch(At(10.0f, 10.0f, halfBar, 90.0f), halfBar, above, dot));
    REQUIRE_FALSE(Touch(At(10.0f, 10.0f, halfBar, -90.0f), halfBar, above, dot));
}

TEST_CASE("Sprites eloignes", "[Collision]")
{
    const auto big = Full(64, 64);
    const auto first = At(0.0f, 0.0f, big);
    REQUIRE_FALSE(Touch(first, big, At(500.0f, 0.0f, big), big));
    REQUIRE(Touch(first, big, At(100.0f, 0.0f, big, 45.0f), big));
}

TEST_CASE("Masque asymetrique tourne de 45 degres a une position non entiere", "[Collision]")
{
    const auto leftEnd = Mask{4, 1, {255, 0, 0, 0}};
    const auto dot = Full(1, 1);
    const auto probe = At(8.18f, 8.58f, dot);
    REQUIRE(Touch(At(10.3f, 10.7f, leftEnd, 45.0f), leftEnd, probe, dot));
    REQUIRE_FALSE(Touch(At(10.3f, 10.7f, leftEnd), leftEnd, probe, dot));
    REQUIRE_FALSE(Touch(At(10.3f, 10.7f, leftEnd, -45.0f), leftEnd, probe, dot));
}
