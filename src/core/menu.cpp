module carrotRide.menu;

import std;

namespace carrotRide
{
    void Menu::SelectPrevious()
    {
        if (selected > 0)
        {
            --selected;
        }
    }

    void Menu::SelectNext()
    {
        selected = std::min(selected + 1, courses.size() - 1);
    }

    bool Menu::IsUnlocked(const Course course) const
    {
        return unlocked.contains(course);
    }

    std::optional<Course> Menu::Choose() const
    {
        if (!IsUnlocked(GetSelected()))
        {
            return std::nullopt;
        }
        return GetSelected();
    }
}
