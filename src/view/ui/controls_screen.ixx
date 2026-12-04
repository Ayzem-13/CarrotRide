export module carrotRide.controlsScreen;

import carrotRide.texture;

export namespace carrotRide
{
    class ControlsScreen
    {
    public:
        void Draw() const;

        ControlsScreen();

    private:
        Texture title;
        Texture board;
        Texture hint;
    };
}
