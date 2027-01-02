#ifndef _LIB_GOOSEUI_LAYOUT_H_
#define _LIB_GOOSEUI_LAYOUT_H_


namespace GooseUI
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

        enum scale
        {
            SCALE_NONE,
            SCALE_VERTICAL,
            SCALE_HORIZONTAL,
            SCALE_ALL
        };

        enum alignment
        {
            ALIGN_TOP = 1 << 0,
            ALIGN_BOTTOM = 1 << 1,
            ALIGN_LEFT = 1 << 2,
            ALIGN_RIGHT = 1 << 3
        };

        static void getInitalOffsets(int (&edgeDistanceArray)[4], int windowWidth, int windowHeight, int X, int Y, int width, int height);
        
        static void calcBitmapTextLayout(int widgetWidth,  int widgetHeight, float& scale, int& textWidth, int& textHeight);
        static void calcWidgetLayout(
            bool calcWithPos,
            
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