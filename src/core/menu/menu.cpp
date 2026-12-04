module carrotRide.menu;

import std;
import carrotRide.progress;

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

    std::optional<Course> Menu::Choose(const PlayerProgress& progress) const
    {
        if (showingControls || !progress.IsUnlocked(GetSelected()))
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
