import std;
import carrotRide.application;

int main()
{
    try
    {
        carrotRide::RunApplication();
    }
    catch (const std::exception& error)
    {
        std::println(std::cerr, "CarrotRide : {}", error.what());
        return 1;
    }
    return 0;
}
