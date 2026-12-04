export module carrotRide.theme;

import std;
import carrotRide.course;
import carrotRide.prop;
import carrotRide.sprite;

export namespace carrotRide
{
    struct Theme
    {
        Sheet heroine{};
        Sheet rival{};
        Sheet barrierPost{};
        Sheet barrierBeam{};
        Sheet missile{};
        float gravity{};
        std::array<PropKind, 5> props{};
        std::vector<float> sceneryChanges{};

        float SceneryAt(float x) const;
    };

    const Theme& ThemeOf(Course course);
}
