module carrotRide.progress;

import std;

namespace carrotRide
{
    namespace
    {
        constexpr std::string_view recordKey{"record"};
        constexpr std::string_view orbitKey{"orbitUnlocked"};
    }

    PlayerProgress::PlayerProgress(std::filesystem::path file) : file{std::move(file)}
    {
        auto input = std::ifstream{this->file};
        auto firstKey = std::string{};
        auto secondKey = std::string{};
        auto savedRecord = 0;
        auto orbitUnlocked = false;
        if (input >> firstKey >> savedRecord >> secondKey >> std::boolalpha >> orbitUnlocked
            && firstKey == recordKey && secondKey == orbitKey && savedRecord >= 0)
        {
            record = savedRecord;
            if (orbitUnlocked)
            {
                unlocked.insert(Course::ORBIT);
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
        output << std::format("{} {}\n{} {}\n", recordKey, record, orbitKey, IsUnlocked(Course::ORBIT));
        output.close();
        if (output)
        {
            auto ignored = std::error_code{};
            std::filesystem::rename(temporary, file, ignored);
        }
    }
}
