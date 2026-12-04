#include <catch2/catch_all.hpp>

import std;
import carrotRide.column;
import carrotRide.course;
import carrotRide.game;
import carrotRide.glowstick;
import carrotRide.geometry;
import carrotRide.item;
import carrotRide.missile;
import carrotRide.player;
import carrotRide.prop;
import carrotRide.sprite;
import carrotRide.texture;
import carrotRide.theme;
import carrotRide.zapper;

using namespace carrotRide;

namespace
{
    const Masks& TestMasks()
    {
        static const auto masks = LoadMasks();
        return masks;
    }

    std::vector<PropKind> AllPropKinds()
    {
        auto kinds = std::vector<PropKind>{};
        for (const auto course : {Course::HIPPODROME, Course::ORBIT})
        {
            std::ranges::copy(ThemeOf(course).props, std::back_inserter(kinds));
        }
        return kinds;
    }

    constexpr auto timeStep = std::chrono::duration<float>{Game::timeStep}.count();
    constexpr auto playerCell = 64.0f;

    float RowOf(const Player& player)
    {
        return player.GetSprite(0.0f).cell.y / playerCell;
    }
}

TEST_CASE("Image d'une animation selon le temps", "[Sprite]")
{
    constexpr auto animation = Animation{.row = 2, .firstFrame = 1, .frameCount = 3, .frameTime = 0.1f};
    constexpr auto cell = Point{.x = 64.0f, .y = 32.0f};
    REQUIRE(animation.CellAt(cell, 0.0f) == Box{.x = 64.0f, .y = 64.0f, .width = 64.0f, .height = 32.0f});
    REQUIRE(animation.CellAt(cell, 0.15f).x == 128.0f);
    REQUIRE(animation.CellAt(cell, 0.35f).x == 64.0f);
}

TEST_CASE("Une animation jouee une seule fois reste sur sa derniere image", "[Sprite]")
{
    constexpr auto animation = Animation{.row = 1, .frameCount = 4, .frameTime = 0.1f, .loops = false};
    constexpr auto cell = Point{.x = 64.0f, .y = 64.0f};
    REQUIRE(animation.CellAt(cell, 0.0f).x == 0.0f);
    REQUIRE(animation.CellAt(cell, 0.25f).x == 128.0f);
    REQUIRE(animation.CellAt(cell, 0.35f).x == 192.0f);
    REQUIRE(animation.CellAt(cell, 5.0f).x == 192.0f);
}

TEST_CASE("Animation de la joueuse selon son etat", "[Sprite]")
{
    auto player = Player{};
    player.Update(timeStep, Jetpack::OFF);
    REQUIRE(RowOf(player) == 0.0f);

    player.Update(0.3f, Jetpack::ON);
    REQUIRE(RowOf(player) == 2.0f);

    player.Update(timeStep, Jetpack::OFF);
    REQUIRE(RowOf(player) == 3.0f);

    player.Crash();
    player.Tumble(timeStep);
    REQUIRE(RowOf(player) == 6.0f);
    REQUIRE(player.GetSprite(0.0f).cell.x == 0.0f);
    REQUIRE(player.GetSprite(0.25f).cell.x == 2.0f * playerCell);

    for (auto step = 0; step < 2000 && !player.IsStopped(); ++step)
    {
        player.Tumble(timeStep);
    }
    REQUIRE(player.GetSprite(0.25f).cell.x == 3.0f * playerCell);
}

TEST_CASE("L'horloge du jeu avance par pas fixes", "[Sprite]")
{
    auto game = Game{42, TestMasks()};
    REQUIRE(game.GetTime() == 0.0f);
    game.Update(std::chrono::milliseconds{12}, Jetpack::OFF);
    REQUIRE(game.GetTime() == Catch::Approx(2.0f * timeStep));
}

TEST_CASE("Sprites d'une barre", "[Sprite]")
{
    const auto zapper = Zapper{Point{.x = 100.0f, .y = 200.0f}, Point{.x = 300.0f, .y = 200.0f}, 30.0f};
    const auto sprites = zapper.GetSprites(0.0f);
    const auto posts = std::ranges::count(sprites, Sheet::POST, &Sprite::sheet);
    const auto beams = std::ranges::count(sprites, Sheet::BEAM, &Sprite::sheet);
    REQUIRE(posts == 2);
    REQUIRE(beams >= 7);
    for (const auto& sprite : sprites)
    {
        REQUIRE(sprite.center.y == 200.0f);
        REQUIRE(sprite.center.x >= 100.0f);
        REQUIRE(sprite.center.x <= 300.0f);
    }
    REQUIRE(sprites.back().center == Point{.x = 300.0f, .y = 200.0f});
}

TEST_CASE("Les bornes suivent une barre tournante", "[Sprite]")
{
    auto zapper = RotatingZapper{Point{.x = 100.0f, .y = 200.0f}, Point{.x = 300.0f, .y = 200.0f}, 30.0f, 1.0f};
    zapper.Update(0.5f, Box{});
    const auto sprites = zapper.GetSprites(0.0f);
    REQUIRE(sprites.back().center.x == Catch::Approx(zapper.GetEnd().x));
    REQUIRE(sprites.back().center.y == Catch::Approx(zapper.GetEnd().y));
}

TEST_CASE("Fer a cheval seulement en vol", "[Sprite]")
{
    auto missile = Missile{0.0f};
    REQUIRE(missile.GetSprites(0.0f).empty());
    for (auto step = 0; step < 400; ++step)
    {
        missile.Update(timeStep, Box{.x = 10.0f, .y = 300.0f, .width = 50.0f, .height = 100.0f});
    }
    REQUIRE(missile.GetState() == MissileState::FLYING);
    const auto sprites = missile.GetSprites(0.0f);
    REQUIRE(sprites.size() == 1);
    REQUIRE(sprites.front().sheet == Sheet::HORSESHOE);
    REQUIRE(sprites.front().center == missile.GetPosition());
}

TEST_CASE("Sprite d'un obstacle du decor", "[Sprite]")
{
    for (const auto& kind : AllPropKinds())
    {
        const auto prop = Prop{kind, 1000.0f};
        const auto bounds = prop.GetBounds();
        const auto sprites = prop.GetSprites(0.0f);
        REQUIRE(sprites.size() == 1);
        REQUIRE(sprites.front().sheet == kind.sheet);
        REQUIRE(sprites.front().cell == Box{.width = kind.size.x, .height = kind.size.y});
        REQUIRE(sprites.front().center == Point{.x = bounds.x + bounds.width / 2.0f,
                                                .y = bounds.y + bounds.height / 2.0f});
        REQUIRE(bounds.width == kind.size.x * Sprite::scale);
        REQUIRE(bounds.height == kind.size.y * Sprite::scale);
    }
}

TEST_CASE("L'image d'un obstacle du decor touche la piste ou le plafond", "[Sprite]")
{
    for (const auto& kind : AllPropKinds())
    {
        const auto& mask = TestMasks().Of(kind.sheet);
        REQUIRE(static_cast<float>(mask.GetWidth()) == kind.size.x);
        REQUIRE(static_cast<float>(mask.GetHeight()) == kind.size.y);
        const auto row = kind.anchor == Anchor::TRACK ? mask.GetHeight() - 1 : 0;
        auto solid = false;
        for (auto x = 0; x < mask.GetWidth(); ++x)
        {
            solid = solid || mask.IsSolid(x, row);
        }
        REQUIRE(solid);
    }
}

TEST_CASE("L'image d'un objet du live a la taille de ses cases", "[Sprite]")
{
    for (const auto& kind : {Item::goldenCarrot, Item::note, Item::cameraDrone})
    {
        const auto& mask = TestMasks().Of(kind.sheet);
        REQUIRE(static_cast<float>(mask.GetWidth()) == kind.size.x * static_cast<float>(kind.animation.frameCount));
        REQUIRE(static_cast<float>(mask.GetHeight()) == kind.size.y);
    }
}

TEST_CASE("L'image de la rampe de projecteurs empile ses trois morceaux et touche le plafond", "[Sprite]")
{
    const auto& kind = Column::lightRig;
    const auto& mask = TestMasks().Of(kind.sheet);
    REQUIRE(static_cast<float>(mask.GetWidth()) == kind.width * static_cast<float>(kind.animation.frameCount));
    REQUIRE(static_cast<float>(mask.GetHeight()) == kind.topEnd + kind.middle + kind.bottomEnd);
    for (auto frame = 0; frame < kind.animation.frameCount; ++frame)
    {
        auto solid = false;
        for (auto x = 0; x < static_cast<int>(kind.width); ++x)
        {
            solid = solid || mask.IsSolid(frame * static_cast<int>(kind.width) + x, 0);
        }
        REQUIRE(solid);
    }
}

TEST_CASE("L'image du baton lumineux a deux images par couleur", "[Sprite]")
{
    const auto& mask = TestMasks().Of(Sheet::GLOWSTICK);
    REQUIRE(static_cast<float>(mask.GetWidth()) == 2.0f * Glowstick::size.x);
    REQUIRE(static_cast<float>(mask.GetHeight()) == static_cast<float>(Glowstick::colours) * Glowstick::size.y);
}

TEST_CASE("Les pixels de la joueuse restent dans sa boite", "[Sprite]")
{
    const auto& mask = TestMasks().Of(Sheet::PLAYER);
    auto running = Player{};
    running.Update(timeStep, Jetpack::OFF);
    auto flying = Player{};
    flying.Update(0.3f, Jetpack::ON);
    auto falling = flying;
    falling.Update(timeStep, Jetpack::OFF);
    for (const auto& player : {running, flying, falling})
    {
        const auto box = player.GetBox();
        for (auto step = 0; step < 100; ++step)
        {
            const auto sprite = player.GetSprite(static_cast<float>(step) * 0.01f);
            const auto left = sprite.center.x - sprite.cell.width * Sprite::scale / 2.0f;
            const auto top = sprite.center.y - sprite.cell.height * Sprite::scale / 2.0f;
            for (auto y = 0; y < static_cast<int>(sprite.cell.height); ++y)
            {
                for (auto x = 0; x < static_cast<int>(sprite.cell.width); ++x)
                {
                    if (mask.IsSolid(static_cast<int>(sprite.cell.x) + x, static_cast<int>(sprite.cell.y) + y))
                    {
                        const auto pixelX = left + static_cast<float>(x) * Sprite::scale;
                        const auto pixelY = top + static_cast<float>(y) * Sprite::scale;
                        REQUIRE(pixelX >= box.x);
                        REQUIRE(pixelX + Sprite::scale <= box.x + box.width);
                        REQUIRE(pixelY >= box.y);
                        REQUIRE(pixelY + Sprite::scale <= box.y + box.height);
                    }
                }
            }
        }
    }
}

TEST_CASE("La collision suit l'image de l'animation", "[Sprite]")
{
    const auto& mask = TestMasks().Of(Sheet::PLAYER);
    const auto dot = Mask{1, 1, {255}};
    auto player = Player{};
    player.Update(timeStep, Jetpack::OFF);
    const auto first = player.GetSprite(0.0f);
    const auto next = player.GetSprite(0.08f);
    REQUIRE(first.cell != next.cell);

    auto onlyInFirst = false;
    const auto left = first.center.x - first.cell.width * Sprite::scale / 2.0f;
    const auto top = first.center.y - first.cell.height * Sprite::scale / 2.0f;
    for (auto y = 0; y < static_cast<int>(first.cell.height) && !onlyInFirst; ++y)
    {
        for (auto x = 0; x < static_cast<int>(first.cell.width) && !onlyInFirst; ++x)
        {
            const auto probe = Sprite{
                .cell = Box{.width = 1.0f, .height = 1.0f},
                .center = Point{.x = left + (static_cast<float>(x) + 0.5f) * Sprite::scale,
                                .y = top + (static_cast<float>(y) + 0.5f) * Sprite::scale}
            };
            onlyInFirst = FindContact(first, mask, probe, dot).has_value()
                          && !FindContact(next, mask, probe, dot).has_value();
        }
    }
    REQUIRE(onlyInFirst);
}

TEST_CASE("Une borne qui tourne touche puis ne touche plus", "[Sprite]")
{
    const auto& masks = TestMasks();
    const auto dot = Mask{1, 1, {255}};
    const auto probe = Sprite{.cell = Box{.width = 1.0f, .height = 1.0f}, .center = Point{.x = 100.0f, .y = 0.0f}};
    auto zapper = RotatingZapper{Point{.x = -100.0f, .y = 0.0f}, Point{.x = 100.0f, .y = 0.0f}, 32.0f,
                                 std::numbers::pi_v<float> / 2.0f};
    const auto touchesProbe = [&]
    {
        return std::ranges::any_of(zapper.GetSprites(0.0f), [&](const Sprite& part)
        {
            return FindContact(part, masks.Of(part.sheet), probe, dot).has_value();
        });
    };
    REQUIRE(touchesProbe());
    zapper.Update(1.0f, Box{});
    REQUIRE_FALSE(touchesProbe());
}
