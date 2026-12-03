export module carrotRide.bossHud;

import carrotRide.boss;
import carrotRide.texture;

export namespace carrotRide
{
    class BossHud
    {
    public:
        void Draw(const Boss& boss) const;

        BossHud();

    private:
        Texture banner;
    };
}
