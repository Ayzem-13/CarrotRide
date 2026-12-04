module carrotRide.progress;

import std;

namespace carrotRide
{
    namespace
    {
        constexpr std::string_view hippodromeKey{"hippodromeRecord"};
        constexpr std::string_view orbitKey{"orbitRecord"};
        constexpr std::string_view unlockedKey{"orbitUnlocked"};
    }

    PlayerProgress::PlayerProgress(std::filesystem::path file) : file{std::move(file)}
    {
        auto input = std::ifstream{this->file};
        auto firstKey = std::string{};
        auto secondKey = std::string{};
        auto thirdKey = std::string{};
        auto hippodromeRecord = 0;
        auto orbitRecord = 0;
        auto orbitUnlocked = false;
        if (input >> firstKey >> hippodromeRecord >> secondKey >> orbitRecord >> thirdKey >> std::boolalpha
                  >> orbitUnlocked
            && firstKey == hippodromeKey && secondKey == orbitKey && thirdKey == unlockedKey
            && hippodromeRecord >= 0 && orbitRecord >= 0)
        {
            records[Course::HIPPODROME] = hippodromeRecord;
            records[Course::ORBIT] = orbitRecord;
            if (orbitUnlocked)
            {
                unlocked.insert(Course::ORBIT);
            }
        }
    }

    void PlayerProgress::SubmitDistance(const Course course, const int distance)
    {
        if (distance > records.at(course))
        {
            records[course] = distance;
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

    int PlayerProgress::GetRecord(const Course course) const
    {
        return records.at(course);
    }

    void PlayerProgress::Save() const
    {
        auto temporary = file;
        temporary += ".tmp";
        auto output = std::ofstream{temporary};
        output << std::format("{} {}\n{} {}\n{} {}\n", hippodromeKey, GetRecord(Course::HIPPODROME), orbitKey,
                              GetRecord(Course::ORBIT), unlockedKey, IsUnlocked(Course::ORBIT));
        output.close();
        if (output)
        {
            auto ignored = std::error_code{};
            std::filesystem::rename(temporary, file, ignored);
        }
    }
}
