module carrotRide.progress;

import std;

namespace carrotRide
{
    namespace
    {
        constexpr std::string_view recordKey{"record"};
        constexpr std::string_view mysteryKey{"mysteryUnlocked"};
    }

    PlayerProgress::PlayerProgress(std::filesystem::path file) : file{std::move(file)}
    {
        auto input = std::ifstream{this->file};
        auto firstKey = std::string{};
        auto secondKey = std::string{};
        auto savedRecord = 0;
        auto mysteryUnlocked = false;
        if (input >> firstKey >> savedRecord >> secondKey >> std::boolalpha >> mysteryUnlocked
            && firstKey == recordKey && secondKey == mysteryKey && savedRecord >= 0)
        {
            record = savedRecord;
            if (mysteryUnlocked)
            {
                unlocked.insert(Course::MYSTERY);
            }
        }
    }

    void PlayerProgress::SubmitDistance(const int distance)
    {
        if (distance > record)
        {
            record = distance;
            Save();
        }
    }

    void PlayerProgress::Unlock(const Course course)
    {
        if (unlocked.insert(course).second)
        {
            Save();
        }
    }

    bool PlayerProgress::IsUnlocked(const Course course) const
    {
        return unlocked.contains(course);
    }

    void PlayerProgress::Save() const
    {
        auto temporary = file;
        temporary += ".tmp";
        auto output = std::ofstream{temporary};
        output << std::format("{} {}\n{} {}\n", recordKey, record, mysteryKey, IsUnlocked(Course::MYSTERY));
        output.close();
        if (output)
        {
            auto ignored = std::error_code{};
            std::filesystem::rename(temporary, file, ignored);
        }
    }
}
