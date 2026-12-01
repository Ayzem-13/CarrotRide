module carrotRide.popups;

import std;
import carrotRide.geometry;
import carrotRide.live;
import carrotRide.sprite;
import carrotRide.texture;

namespace carrotRide
{
    namespace
    {
        const std::string glyphsFile{"ui/reward_digits.png"};
        constexpr Point glyphCell{.x = 12.0f, .y = 16.0f};
        constexpr float glyphAdvance{11.0f};
        constexpr int metreGlyph{10};
        constexpr int plusGlyph{11};
        constexpr float rise{50.0f};

        int GlyphOf(const char character)
        {
            if (character == '+')
            {
                return plusGlyph;
            }
            if (character == 'm')
            {
                return metreGlyph;
            }
            return character - '0';
        }
    }

    Popups::Popups() : glyphs{glyphsFile}
    {
    }

    void Popups::Draw(const std::vector<Reward>& rewards) const
    {
        for (const auto& reward : rewards)
        {
            const auto progress = reward.age / Live::rewardSeconds;
            const auto text = std::format("+{}m", reward.metres);
            const auto width = (glyphAdvance * static_cast<float>(text.size() - 1) + glyphCell.x) * Sprite::scale;
            auto left = reward.position.x - width / 2.0f;
            const auto top = reward.position.y - rise * progress - glyphCell.y * Sprite::scale / 2.0f;
            for (const auto character : text)
            {
                const auto source = Box{.x = static_cast<float>(GlyphOf(character)) * glyphCell.x,
                                        .width = glyphCell.x, .height = glyphCell.y};
                glyphs.Draw(source, Box{.x = left, .y = top, .width = glyphCell.x * Sprite::scale,
                                        .height = glyphCell.y * Sprite::scale}, 0.0f, 1.0f - progress);
                left += glyphAdvance * Sprite::scale;
            }
        }
    }
}
