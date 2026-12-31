#ifndef _LIB_GOOSEUI_LAYOUT_H_
#define _LIB_GOOSEUI_LAYOUT_H_


namespace gooseUI
{
    class layout
    {
        public:
        struct restraints
        {
            int minWidth = 0;
            int minHeight = 0;
            int maxWidth = 0;
            int maxHeight = 0;
            
            int minX = 0;
            int minY = 0;
            int maxX = 0;
            int maxY = 0;
        };

        enum class scale
        {
            NONE,
            VERTICAL,
            HORIZONTAL,
            ALL
        };

        enum class alignment
        {
            TOP = 1 << 0,
            BOTTOM = 1 << 1,
            LEFT = 1 << 2,
            RIGHT = 1 << 3
        };

        static void getInitalOffesets(int (&edgeDistanceArray)[4], int windowWidth, int windowHeight, int X, int Y, int width, int height);
        
        static void calcBitmapTextLayout(int widgetWidth,  int widgetHeight, float& scale, int& textWidth, int& textHeight);
        static void calcWidgetLayout(
            scale scaleType,
            int alignments,
            restraints restraints,

            int edgeDistanceArray[4],
            int windowWitdth, int windowHeight,
            int windowX, int windowY,
            
            int& X, int& Y,
            int& width, int& height
        );
    };
}


#endif /*_LIB_GOOSEUI_LAYOUT_H_*/