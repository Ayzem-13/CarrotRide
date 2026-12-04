export module carrotRide.progress;

import std;
export import carrotRide.course;

export namespace carrotRide
{
    class PlayerProgress
    {
    public:
        explicit PlayerProgress(std::filesystem::path file);

        void SubmitDistance(int distance);
        void Unlock(Course course);
        bool IsUnlocked(Course course) const;

        inline int GetRecord() const { return record; }

    private:
        void Save() const;

        std::filesystem::path file;
        int record{0};
        std::set<Course> unlocked{Course::HIPPODROME};
    };
}
