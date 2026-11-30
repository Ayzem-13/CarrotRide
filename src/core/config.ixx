export module carrotRide.config;

import std;
import carrotRide.geometry;

export namespace carrotRide::config
{
    struct Ramp
    {
        float easy{};
        float hard{};

        float At(const float difficulty) const
        {
            return std::lerp(easy, hard, difficulty);
        }
    };

    struct Label
    {
        std::string text{};
        int y{};
        int fontSize{};
    };

    struct Layer
    {
        std::string file{};
        float scroll{};
        float y{};
    };

    struct Animation
    {
        int row{};
        int firstFrame{};
        int frameCount{};
        float frameTime{};
    };

    namespace window
    {
        constexpr unsigned int width{1280};
        constexpr unsigned int height{720};
        constexpr unsigned int targetFps{60};
        const std::string title{"CarrotRide"};
        const std::string assetFolder{"assets"};
    }

    namespace game
    {
        constexpr std::chrono::milliseconds timeStep{5};
        constexpr std::chrono::milliseconds maxFrameTime{100};
    }

    namespace world
    {
        constexpr float height{static_cast<float>(window::height)};
        constexpr float wallThickness{40.0f};
        constexpr float pixelsPerMeter{50.0f};
        constexpr float lookAhead{2560.0f};
    }

    constexpr float MetresToPixels(const float metres)
    {
        return metres * world::pixelsPerMeter;
    }

    namespace player
    {
        constexpr float width{50.0f};
        constexpr float height{100.0f};
        constexpr float startX{200.0f};
        constexpr float ceilingY{world::wallThickness};
        constexpr float floorY{world::height - world::wallThickness - height};
        constexpr float gravity{1800.0f};
        constexpr float jetpackThrust{3600.0f};
        constexpr float runSpeed{400.0f};
        constexpr float maxRunSpeed{800.0f};
        constexpr float runAcceleration{6.0f};
    }

    namespace crash
    {
        constexpr float kick{600.0f};
        constexpr float bounce{0.5f};
        constexpr float minBounceSpeed{100.0f};
        constexpr float friction{400.0f};
    }

    namespace generator
    {
        constexpr std::array directions{
            Point{.x = 1.0f, .y = 0.0f}, Point{.x = 0.0f, .y = 1.0f},
            Point{.x = 1.0f, .y = -1.0f}, Point{.x = 1.0f, .y = 1.0f}
        };
        constexpr float barThickness{30.0f};
        constexpr float wallMargin{10.0f};
        constexpr float minY{world::wallThickness + wallMargin};
        constexpr float maxY{world::height - world::wallThickness - wallMargin};
        constexpr float laneSlack{35.0f};
        constexpr float routeAboveChance{0.5f};
        constexpr float shiftSafetyFactor{1.2f};
        constexpr float minLength{100.0f};
        constexpr Ramp maxLength{.easy = 180.0f, .hard = 300.0f};
        constexpr Ramp aimChance{.easy = 0.7f, .hard = 1.0f};
        constexpr Ramp barPause{.easy = 1.0f, .hard = 0.25f};
        constexpr Ramp calmPause{.easy = 1.5f, .hard = 2.0f};
        constexpr int minBarsBetweenCalms{5};
        constexpr int maxBarsBetweenCalms{8};
        constexpr float rotatingFromX{player::startX + MetresToPixels(200.0f)};
        constexpr Ramp rotatingChance{.easy = 0.0f, .hard = 0.25f};
        constexpr float maxRotatingLength{200.0f};
        constexpr float rotationSpeed{2.0f};
        constexpr float clockwiseChance{0.5f};
        constexpr float difficultyDistance{MetresToPixels(1500.0f)};
    }

    namespace missile
    {
        constexpr float width{60.0f};
        constexpr float height{30.0f};
        constexpr float warningAhead{1040.0f};
        constexpr float warningTime{1.0f};
        constexpr float lockTime{0.3f};
        constexpr float speed{1200.0f};
        constexpr float fromX{player::startX + MetresToPixels(100.0f)};
        constexpr Ramp chance{.easy = 0.3f, .hard = 1.0f};
    }

    namespace sprite
    {
        constexpr float scale{2.0f};
        const std::string playerFile{"sprites/player.png"};
        constexpr Point playerCell{.x = 64.0f, .y = 64.0f};
        constexpr Point playerTorso{.x = 41.5f, .y = 32.0f};
        constexpr Animation run{.row = 0, .frameCount = 8, .frameTime = 0.08f};
        constexpr Animation fly{.row = 2, .frameCount = 8, .frameTime = 0.08f};
        constexpr Animation fall{.row = 3, .frameCount = 4, .frameTime = 0.1f};
        constexpr Animation tumble{.row = 6, .frameCount = 3, .frameTime = 0.1f};
        constexpr Animation stunned{.row = 6, .firstFrame = 3, .frameCount = 1, .frameTime = 1.0f};
        const std::string postFile{"sprites/barrier_post.png"};
        const std::string beamFile{"sprites/barrier_beam.png"};
        constexpr Point beamCell{.x = 22.0f, .y = 16.0f};
        constexpr Animation beam{.frameCount = 3, .frameTime = 0.1f};
        constexpr float beamOverlap{1.0f};
        const std::string horseshoeFile{"sprites/horseshoe.png"};
        constexpr Point horseshoeCell{.x = 34.0f, .y = 34.0f};
        constexpr Animation horseshoe{.frameCount = 4, .frameTime = 0.07f};
        const std::string speedLinesFile{"sprites/speed_lines.png"};
        const std::string warningFile{"sprites/warning.png"};
        constexpr Point warningCell{.x = 26.0f, .y = 26.0f};
        constexpr Animation warning{.frameCount = 2, .frameTime = 0.15f};
        constexpr Animation locked{.frameCount = 1, .frameTime = 1.0f};
    }

    namespace background
    {
        const Layer sky{.file = "background/sky.png", .scroll = 0.12f};
        const Layer stadium{.file = "background/stadium.png", .scroll = 0.38f};
        const Layer hills{.file = "background/hills.png", .scroll = 0.72f};
        const Layer ground{.file = "background/ground.png", .scroll = 1.0f, .y = 588.0f};
        constexpr float ceilingShade{0.5f};
    }

    namespace sound
    {
        constexpr float volume{0.8f};
        const std::array<std::string, 3> screamFiles{
            "sounds/scream_1.mp3", "sounds/scream_2.mp3", "sounds/scream_3.mp3"
        };
    }

    namespace message
    {
        const Label lost{.text = "Perdu !", .y = 280, .fontSize = 80};
        const Label restart{.text = "Appuie sur Entrée pour rejouer", .y = 380, .fontSize = 30};
        constexpr int distanceY{5};
        constexpr int distanceFontSize{30};
        constexpr float lostShade{0.4f};
    }
}
