#ifndef _LIB_GOOSEUI_IRENDERER_H_
#define _LIB_GOOSEUI_IRENDERER_H_

#include "GooseUI/graphics/style.h"


namespace GooseUI
{
    class iRenderer
    {
        public:
        virtual ~iRenderer() = default;
        
        virtual void init() = 0;
        
        virtual void beginFrame(int windowWidth, int windowHeight, const color &C) = 0;
        virtual void endFrame() = 0;

        virtual unsigned int uploadTexture(const unsigned char* pixelData, int width, int height, bool crispPixels, bool grayscale) = 0;
        
        virtual void drawRect(float X, float Y, float W, float H, const color &C, float radius, float borderWidth, const color &borderColor) = 0;
        virtual void drawTexture(unsigned int ID, float X, float Y, float W, float H, float u0, float u1, float v0, float v1, const color& color, bool isImage = false) = 0;
        virtual void drawSdfFont() = 0;
    };
}


#endif /*_LIB_GOOSEUI_IRENDERER_H_*/