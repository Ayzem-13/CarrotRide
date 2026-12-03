export module carrotRide.resultBoard;

import carrotRide.texture;

export namespace carrotRide
{
    class ResultBoard
    {
    public:
        void Draw(int distance, int record) const;

        ResultBoard();

    private:
        Texture panel;
        Texture title;
        Texture distanceLabel;
        Texture recordLabel;
        Texture digits;
        Texture retryButton;
        Texture menuLabel;
    };
}
