export module carrotRide.menuScreen;

import carrotRide.menu;
import carrotRide.progress;
import carrotRide.texture;

export namespace carrotRide
{
    class MenuScreen
    {
    public:
        void Draw(const Menu& menu, const PlayerProgress& progress) const;

        MenuScreen();

    private:
        void DrawCards(const Menu& menu, const PlayerProgress& progress) const;
        void DrawRecord(int record) const;

        Texture logo;
        Texture cards;
        Texture orbitCard;
        Texture hint;
        Texture recordLabel;
        Texture digits;
    };
}
