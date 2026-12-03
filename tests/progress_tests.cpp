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
    REQUIRE(progress.GetRecord() == 0);
    REQUIRE(progress.IsUnlocked(Course::HIPPODROME));
    REQUIRE_FALSE(progress.IsUnlocked(Course::MYSTERY));
}

TEST_CASE("Un nouveau record est sauvegarde et relu au lancement suivant", "[Progress]")
{
    const auto file = EmptyFolder() / "save.txt";
    auto progress = PlayerProgress{file};
    progress.SubmitDistance(321);
    REQUIRE(progress.GetRecord() == 321);
    REQUIRE(PlayerProgress{file}.GetRecord() == 321);
}

TEST_CASE("Une distance plus courte ne remplace pas le record", "[Progress]")
{
    const auto file = EmptyFolder() / "save.txt";
    auto progress = PlayerProgress{file};
    progress.SubmitDistance(500);
    progress.SubmitDistance(200);
    REQUIRE(progress.GetRecord() == 500);
    REQUIRE(PlayerProgress{file}.GetRecord() == 500);
}

TEST_CASE("L'autre monde debloque le reste au lancement suivant, avec le record", "[Progress]")
{
    const auto file = EmptyFolder() / "save.txt";
    auto progress = PlayerProgress{file};
    progress.SubmitDistance(800);
    progress.Unlock(Course::MYSTERY);
    REQUIRE(progress.IsUnlocked(Course::MYSTERY));
    const auto relaunched = PlayerProgress{file};
    REQUIRE(relaunched.IsUnlocked(Course::MYSTERY));
    REQUIRE(relaunched.GetRecord() == 800);
}

TEST_CASE("La sauvegarde est un petit texte lisible, sans fichier temporaire qui traine", "[Progress]")
{
    const auto folder = EmptyFolder();
    const auto file = folder / "save.txt";
    auto progress = PlayerProgress{file};
    progress.SubmitDistance(1234);
    progress.Unlock(Course::MYSTERY);
    REQUIRE(ReadAll(file) == "record 1234\nmysteryUnlocked true\n");
    REQUIRE(std::ranges::distance(std::filesystem::directory_iterator{folder}, std::filesystem::directory_iterator{})
            == 1);
}

TEST_CASE("Un fichier de sauvegarde abime fait repartir de zero", "[Progress]")
{
    const auto file = EmptyFolder() / "save.txt";
    for (const auto* const text : {"", "record douze\nmysteryUnlocked true\n", "record 12\n",
                                   "record -5\nmysteryUnlocked true\n", "record 12\nmysteryUnlocked peut-etre\n",
                                   "record 99999999999\nmysteryUnlocked true\n", "score 12\nmysteryUnlocked true\n"})
    {
        std::ofstream{file} << text;
        const auto progress = PlayerProgress{file};
        REQUIRE(progress.GetRecord() == 0);
        REQUIRE_FALSE(progress.IsUnlocked(Course::MYSTERY));
    }
}
