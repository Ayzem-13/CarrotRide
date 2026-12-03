export module carrotRide.pauseScreen;

import carrotRide.texture;

export namespace carrotRide
{
    class PauseScreen
    {
    public:
        void Draw() const;

        PauseScreen();

    private:
        Texture title;
        Texture hint;
    };
}
