export module carrotRide.renderer;

import carrotRide.config;
import carrotRide.game;
import carrotRide.texture;

export namespace carrotRide
{
    class Renderer
    {
    public:
        void Draw(const Game& game) const;

    private:
        Texture sky{config::background::sky.file};
        Texture stadium{config::background::stadium.file};
        Texture hills{config::background::hills.file};
        Texture ground{config::background::ground.file};
        Texture playerSheet{config::sprite::playerFile};
        Texture post{config::sprite::postFile};
        Texture beam{config::sprite::beamFile};
        Texture horseshoe{config::sprite::horseshoeFile};
        Texture speedLines{config::sprite::speedLinesFile};
        Texture warning{config::sprite::warningFile};
    };
}
