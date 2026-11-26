export module carrotRide.config;

import std;

export namespace carrotRide::config
{
    namespace window
    {
        constexpr unsigned int width{1280};
        constexpr unsigned int height{720};
        constexpr unsigned int targetFps{60};
        const std::string title{"CarrotRide"};
    }

    namespace game
    {
        constexpr std::chrono::milliseconds timeStep{5};
    }

    namespace world
    {
        constexpr float height{720.0f};
        constexpr float wallThickness{40.0f};
    }

    namespace player
    {
        constexpr float size{50.0f};
        constexpr float startX{200.0f};
        constexpr float ceilingY{world::wallThickness};
        constexpr float floorY{world::height - world::wallThickness - size};
        constexpr float gravity{1800.0f};
        constexpr float jetpackThrust{3600.0f};
        constexpr float runSpeed{400.0f};
    }

    namespace message
    {
        const std::string lost{"Perdu !"};
        constexpr int lostY{280};
        constexpr int lostFontSize{80};
        
        const std::string restart{"Appuie sur Entrée pour rejouer"};
        constexpr int restartY{380};
        constexpr int restartFontSize{30};
    }
}
