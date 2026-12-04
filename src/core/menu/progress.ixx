export module carrotRide.progress;

import std;
export import carrotRide.course;

export namespace carrotRide
{
    class PlayerProgress
    {
    public:
        explicit PlayerProgress(std::filesystem::path file);

        void SubmitDistance(Course course, int distance);
        void Unlock(Course course);
        bool IsUnlocked(Course course) const;
        int GetRecord(Course course) const;

    private:
        void Save() const;

        std::filesystem::path file;
        std::map<Course, int> records{{Course::HIPPODROME, 0}, {Course::ORBIT, 0}};
        std::set<Course> unlocked{Course::HIPPODROME};
    };
}
