module carrotRide.menu;

import std;

namespace carrotRide
{
    bool Menu::IsReady(const Course course)
    {
        return course == Course::HIPPODROME;
    }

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

    std::optional<Course> Menu::Choose() const
    {
        if (showingControls || !IsReady(GetSelected()))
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
