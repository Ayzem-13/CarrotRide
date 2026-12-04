import std;
import carrotRide.application;

int main()
{
    try
    {
        carrotRide::Application{}.Run();
    }
    catch (const std::exception& error)
    {
        std::println(std::cerr, "CarrotRide : {}", error.what());
        return 1;
    }
    return 0;
}
