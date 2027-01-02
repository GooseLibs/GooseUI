#ifndef _LIB_GOOSEUI_GL_RENDERER_
#define _LIB_GOOSEUI_GL_RENDERER_

#include "GooseUI/abstractions/iRenderer.h"

#include <string>

#if defined(_WIN32)
    #include <windows.h>
#endif

#if defined(__unix__) && !defined(__APPLE__)
    #include <EGL/egl.h>

    #if(GOOSEUI_HAS_X11)
        #include <X11/Xlib.h>
    #endif

    #if(GOOSEUI_HAS_WAYLAND)
        #include <wayland-client.h>
        #include <wayland-egl.h>
    #endif
    
#endif


namespace GooseUI
{
    namespace gl
    {
        struct context
        {
            #if defined(_WIN32)
                HGLRC hglrc = nullptr;
                HDC   hdc   = nullptr;
            #endif

            #if defined(__unix__) && !defined(__APPLE__)
                #if defined(GOOSEUI_HAS_WAYLAND)
                    wl_egl_window* window = nullptr;
                    EGLSurface surface = nullptr;
                #endif

                EGLContext ctx = EGL_NO_CONTEXT;
                EGLDisplay display = EGL_NO_DISPLAY;
            #endif
        };

        class renderer : public GooseUI::iRenderer
        {
            struct shader
            {
                unsigned int shader = 0;
                unsigned int vbo = 0;
                unsigned int ebo = 0;
                unsigned int vao = 0;
            };

            context* _context = nullptr;

            shader _sharedShader;
            shader _vectorShader;

            unsigned int _windowWidth = 0;
            unsigned int _windowHeight = 0;
            
            unsigned int _compileShader(const std::string& shader, unsigned int type);
            unsigned int _createProgram(const std::string& vertexShader, const std::string& fragmentShader);

            public:
            renderer();
            ~renderer();

            int hasContext();
            context& getContext();
            void setContext(context* ctx);

            // Overides
            void init() override;

            void beginFrame(int windowWidth, int windowHeight, const color &C) override;
            void endFrame() override;

            unsigned int uploadTexture(const unsigned char* pixelData, int width, int height, bool crispPixels, bool grayscale) override;
            
            void drawRect(float X, float Y, float W, float H, const color &C, float radius, float borderWidth, const color &borderColor) override;
            void drawTexture(unsigned int ID, float X, float Y, float W, float H, float u0, float u1, float v0, float v1, const color& color, bool isImage = false) override;
            void drawSdfFont() override;
        };
    }
}


#endif  /*_LIB_GOOSEUI_GL_RENDERER_*/