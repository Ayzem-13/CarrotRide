export module carrotRide.resultBoard;

import carrotRide.texture;

export namespace carrotRide
{
    class ResultBoard
    {
    public:
        void Draw(int distance, int record, bool unlocked) const;

        ResultBoard();

    private:
        Texture panel;
        Texture title;
        Texture distanceLabel;
        Texture recordLabel;
        Texture digits;
        Texture retryButton;
        Texture menuLabel;
        Texture unlockedBanner;
    };
}
