export module carrotRide.menu;

import std;
export import carrotRide.course;

export namespace carrotRide
{
    class Menu
    {
    public:
        static constexpr std::array courses{Course::HIPPODROME, Course::MYSTERY};

        static bool IsReady(Course course);

        void SelectPrevious();
        void SelectNext();
        std::optional<Course> Choose() const;
        void OpenControls();
        void CloseControls();

        inline Course GetSelected() const { return courses[selected]; }
        inline bool IsShowingControls() const { return showingControls; }

    private:
        std::size_t selected{0};
        bool showingControls{false};
    };
}
