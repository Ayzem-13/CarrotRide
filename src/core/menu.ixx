export module carrotRide.menu;

import std;

export namespace carrotRide
{
    enum class Course
    {
        HIPPODROME,
        MYSTERY
    };

    class Menu
    {
    public:
        static constexpr std::array courses{Course::HIPPODROME, Course::MYSTERY};

        void SelectPrevious();
        void SelectNext();
        bool IsUnlocked(Course course) const;
        std::optional<Course> Choose() const;

        inline Course GetSelected() const { return courses[selected]; }

    private:
        std::size_t selected{0};
        std::set<Course> unlocked{Course::HIPPODROME};
    };
}
