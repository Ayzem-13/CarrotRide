export module carrotRide.bossHud;

import carrotRide.boss;
import carrotRide.geometry;
import carrotRide.qte;
import carrotRide.texture;

export namespace carrotRide
{
    Box QteArea(const Box& heroine);

    class BossHud
    {
    public:
        void Draw(const Boss& boss, const Box& heroine, bool canUnlock) const;

        BossHud();

    private:
        void DrawQte(const Qte& qte, const Box& area) const;
        void DrawHearts(int lives, const Box& area) const;

        Texture banner;
        Texture label;
        Texture health;
        Texture arrows;
        Texture timer;
        Texture hearts;
        Texture unlockedBanner;
    };
}
