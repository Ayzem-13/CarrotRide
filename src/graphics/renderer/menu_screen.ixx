export module carrotRide.menuScreen;

import carrotRide.menu;
import carrotRide.texture;

export namespace carrotRide
{
    class MenuScreen
    {
    public:
        void Draw(const Menu& menu, int record) const;

        MenuScreen();

    private:
        void DrawCards(const Menu& menu) const;
        void DrawRecord(int record) const;

        Texture logo;
        Texture cards;
        Texture soonCard;
        Texture hint;
        Texture recordLabel;
        Texture digits;
    };
}
