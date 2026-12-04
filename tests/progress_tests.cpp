#include <catch2/catch_all.hpp>

import std;
import carrotRide.progress;

using namespace carrotRide;

namespace
{
    std::filesystem::path EmptyFolder()
    {
        const auto folder = std::filesystem::temp_directory_path() / "carrotRide_progress_tests";
        std::filesystem::remove_all(folder);
        std::filesystem::create_directories(folder);
        return folder;
    }

    std::string ReadAll(const std::filesystem::path& file)
    {
        auto input = std::ifstream{file};
        return std::string{std::istreambuf_iterator<char>{input}, std::istreambuf_iterator<char>{}};
    }
}

TEST_CASE("Au premier lancement, aucun record et seul l'hippodrome est debloque", "[Progress]")
{
    const auto progress = PlayerProgress{EmptyFolder() / "save.txt"};
    REQUIRE(progress.GetRecord(Course::HIPPODROME) == 0);
    REQUIRE(progress.GetRecord(Course::ORBIT) == 0);
    REQUIRE(progress.IsUnlocked(Course::HIPPODROME));
    REQUIRE_FALSE(progress.IsUnlocked(Course::ORBIT));
}

TEST_CASE("Un nouveau record est sauvegarde et relu au lancement suivant", "[Progress]")
{
    const auto file = EmptyFolder() / "save.txt";
    auto progress = PlayerProgress{file};
    progress.SubmitDistance(Course::HIPPODROME, 321);
    REQUIRE(progress.GetRecord(Course::HIPPODROME) == 321);
    REQUIRE(PlayerProgress{file}.GetRecord(Course::HIPPODROME) == 321);
}

TEST_CASE("Une distance plus courte ne remplace pas le record", "[Progress]")
{
    const auto file = EmptyFolder() / "save.txt";
    auto progress = PlayerProgress{file};
    progress.SubmitDistance(Course::HIPPODROME, 500);
    progress.SubmitDistance(Course::HIPPODROME, 200);
    REQUIRE(progress.GetRecord(Course::HIPPODROME) == 500);
    REQUIRE(PlayerProgress{file}.GetRecord(Course::HIPPODROME) == 500);
}

TEST_CASE("Chaque monde garde son propre record", "[Progress]")
{
    const auto file = EmptyFolder() / "save.txt";
    auto progress = PlayerProgress{file};
    progress.SubmitDistance(Course::HIPPODROME, 500);
    progress.SubmitDistance(Course::ORBIT, 200);
    REQUIRE(progress.GetRecord(Course::HIPPODROME) == 500);
    REQUIRE(progress.GetRecord(Course::ORBIT) == 200);
    const auto relaunched = PlayerProgress{file};
    REQUIRE(relaunched.GetRecord(Course::HIPPODROME) == 500);
    REQUIRE(relaunched.GetRecord(Course::ORBIT) == 200);
}

TEST_CASE("L'autre monde debloque le reste au lancement suivant, avec le record", "[Progress]")
{
    const auto file = EmptyFolder() / "save.txt";
    auto progress = PlayerProgress{file};
    progress.SubmitDistance(Course::HIPPODROME, 800);
    progress.Unlock(Course::ORBIT);
    REQUIRE(progress.IsUnlocked(Course::ORBIT));
    const auto relaunched = PlayerProgress{file};
    REQUIRE(relaunched.IsUnlocked(Course::ORBIT));
    REQUIRE(relaunched.GetRecord(Course::HIPPODROME) == 800);
}

TEST_CASE("La sauvegarde est un petit texte lisible, sans fichier temporaire qui traine", "[Progress]")
{
    const auto folder = EmptyFolder();
    const auto file = folder / "save.txt";
    auto progress = PlayerProgress{file};
    progress.SubmitDistance(Course::HIPPODROME, 1234);
    progress.Unlock(Course::ORBIT);
    progress.SubmitDistance(Course::ORBIT, 56);
    REQUIRE(ReadAll(file) == "hippodromeRecord 1234\norbitRecord 56\norbitUnlocked true\n");
    REQUIRE(std::ranges::distance(std::filesystem::directory_iterator{folder}, std::filesystem::directory_iterator{})
            == 1);
}

TEST_CASE("Un fichier de sauvegarde abime fait repartir de zero", "[Progress]")
{
    const auto file = EmptyFolder() / "save.txt";
    for (const auto* const text : {"", "hippodromeRecord douze\norbitRecord 3\norbitUnlocked true\n",
                                   "hippodromeRecord 12\norbitRecord 3\n",
                                   "hippodromeRecord -5\norbitRecord 3\norbitUnlocked true\n",
                                   "hippodromeRecord 12\norbitRecord -3\norbitUnlocked true\n",
                                   "hippodromeRecord 12\norbitRecord 3\norbitUnlocked peut-etre\n",
                                   "hippodromeRecord 99999999999\norbitRecord 3\norbitUnlocked true\n",
                                   "record 12\norbitUnlocked true\n"})
    {
        std::ofstream{file} << text;
        const auto progress = PlayerProgress{file};
        REQUIRE(progress.GetRecord(Course::HIPPODROME) == 0);
        REQUIRE(progress.GetRecord(Course::ORBIT) == 0);
        REQUIRE_FALSE(progress.IsUnlocked(Course::ORBIT));
    }
}
