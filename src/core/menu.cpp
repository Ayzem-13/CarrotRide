module carrotRide.menu;

import std;

namespace carrotRide
{
    void Menu::SelectPrevious()
    {
        if (!showingControls && selected > 0)
        {
            --selected;
        }
    }

    void Menu::SelectNext()
    {
        if (!showingControls)
        {
            selected = std::min(selected + 1, courses.size() - 1);
        }
    }

    bool Menu::IsUnlocked(const Course course) const
    {
        return unlocked.contains(course);
    }

    std::optional<Course> Menu::Choose() const
    {
        if (showingControls || !IsUnlocked(GetSelected()))
        {
            return std::nullopt;
        }
        return GetSelected();
    }

    void Menu::OpenControls()
    {
        showingControls = true;
    }

    void Menu::CloseControls()
    {
        showingControls = false;
    }
}
