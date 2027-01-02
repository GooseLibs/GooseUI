#ifndef _LIB_GOOSEUI_CONTEXT_H_
#define _LIB_GOOSEUI_CONTEXT_H_

#if LIB_GOOSEUI_VULKAN_SUPPORT
    // TODO
#endif

#if LIB_GOOSEUI_OPENGL_SUPPORT
    #include "GooseUI/platform/gl_renderer.h"
#endif

/* 
    The Idea of this is too prevent people from having multiple Backends per application, which could cause future issues.
    This also simplifies adding a access point for a backendPanel to allow user access without dependence on making a custom widget
    
    4/27/26 - Added the fontFactory pointer here, it should also be static, but I dont need a identifier (backendType) because there only one font lib per os (Windows DWrite, Everything else FreeType)
    7/27/26 - Moved fontFactory pointer to fondManager to encurage its use
*/

namespace GooseUI
{
    class context 
    {
        public:
        enum class backend { OpenGL }; // VK Support pushed back

        static void init(backend type = backend::OpenGL, bool useSystemStyle = true);

        static backend getBackendType();
        static iRenderer* getRenderer();
    };
}


#endif /*_LIB_GOOSEUI_CONTEXT_H_*/