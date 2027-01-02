#include "GooseUI/graphics/context.h"
#include "GooseUI/graphics/style.h"

#include <algorithm>
#include <fstream>
#include <filesystem>


namespace GooseUI   // LOCAL
{
    static context::backend _type;
    static iRenderer* _renderer = nullptr;

    constexpr uint32_t hash(const char* key) { uint32_t h = 2166136261u; while (*key) h = (h ^ (uint8_t)*key++) * 16777619u; return h; } // Yoinked from GA

    static void readColor(std::istream& input, color& target)
    {
        int R, G, B, A;
        if(input >> R >> G >> B >> A)
        {
            target.R = std::clamp(R, 0, 255);
            target.G = std::clamp(G, 0, 255);
            target.B = std::clamp(B, 0, 255);
            target.A = std::clamp(A, 0, 255);
        }
    }
    
    static void readFloat(std::istream& input, float& target)
    { 
        float value; 
        if(input >> value)
        { 
            target = value; 
        } 
    };
}

namespace GooseUI   // PUBLIC
{
    void context::init(backend type, bool useSystemStyle)
    {
        if(_renderer){ return; }

        #if LIB_GOOSEUI_OPENGL_SUPPORT
        if(type == context::backend::OpenGL)
        { 
            _renderer = new gl::renderer(); 
            _type = context::backend::OpenGL;
        }
        #endif

        #if LIB_GOOSEUI_VULKAN_SUPPORT
        #endif

        if(useSystemStyle)
        {
            style &_style = appStyle::getStyle();
            std::filesystem::path globalStyle;

            #ifdef _WIN32
                if(std::getenv("LOCALAPPDATA")){ globalStyle = std::filesystem::path(std::getenv("LOCALAPPDATA")) / "GooseUISystem.theme" };
            #else
                if(std::getenv("HOME")){ globalStyle = std::filesystem::path(std::getenv("HOME")) / ".config" / "GooseUISystem.theme";}
            #endif

            if(globalStyle.empty()){ return; }
            
            std::ifstream file(globalStyle);
            if(!file.is_open()){ return; }

            std::string line;
            while(std::getline(file, line))
            {
                std::istringstream input(line);
                std::string key;

                input >> key;
                switch (hash(key.c_str())) 
                {
                    case hash("background"): { readColor(input, _style.background); } break;
                    case hash("surface"): { readColor(input, _style.surface); } break;
                    case hash("hover"): { readColor(input, _style.hover); } break;
                    case hash("accent"): { readColor(input, _style.accent); } break;
                    case hash("text"): { readColor(input, _style.text); } break;

                    case hash("rounding"): { readFloat(input, _style.rounding); } break;
                    case hash("padding"): { readFloat(input, _style.padding); } break;
                }
            }
        }
    }

    context::backend context::getBackendType(){ return _type; }
    iRenderer* context::getRenderer(){ return _renderer; }
}