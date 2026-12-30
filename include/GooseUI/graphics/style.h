#ifndef _LIB_GOOSEUI_STYLE_H_
#define _LIB_GOOSEUI_STYLE_H_


namespace GooseUI
{
    struct color 
    { 
        float R; 
        float G;
        float B;
        float A = 255; 
    };

    struct style 
    {
        color background {30, 30, 35};
        color surface {60, 60, 70};
        color hover {80, 80, 95};
        color accent {245, 158, 11};
        color text {230, 234, 242};

        float rounding = 4.0f;
        float padding  = 8.0f;
    };
}


#endif /*_LIB_GOOSEUI_STYLE_H_*/