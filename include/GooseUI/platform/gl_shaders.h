#ifndef _LIB_GOOSEUI_GL_SHADERS_H_
#define _LIB_GOOSEUI_GL_SHADERS_H_


namespace GooseUI
{
    namespace gl
    {
        static const char* shared_vertexSrc = R"(
            #version 330 core
        
            layout(location = 0) in vec2 aPos;
            layout(location = 1) in vec2 aTexCoords;
            layout(location = 2) in vec4 aColor;
            layout(location = 3) in vec2 aLocal;       // pixels from rect center
            layout(location = 4) in vec4 aRect;        // halfW, halfH, radius, borderWidth
            layout(location = 5) in vec4 aBorderColor;

            out vec2 TexCoords;
            out vec4 vColor;
            out vec2 vLocal;
            out vec4 vRect;
            out vec4 vBorderColor;

            void main() 
            {
                gl_Position = vec4(aPos, 0.0, 1.0);
                TexCoords = aTexCoords;
                vColor = aColor;
                vLocal = aLocal;
                vRect = aRect;
                vBorderColor = aBorderColor;
            }
        )";

        static const char* shared_fragmentSrc = R"(
            #version 330 core

            in vec2 TexCoords;
            in vec4 vColor;
            in vec2 vLocal;
            in vec4 vRect;
            in vec4 vBorderColor;
            
            out vec4 FragColor;

            uniform sampler2D u_Texture;
            uniform int u_Mode;   // 0 = rect, 1 = text, 2 = image

            void main()
            {
                vec4 color = vColor;
                if(u_Mode == 1)
                {
                    color.a *= texture(u_Texture, TexCoords).r;
                }else if(u_Mode == 2)
                {
                    color *= texture(u_Texture, TexCoords);
                }

                if (vRect.x > 0.0) // 0 = plain quad (text, images)
                {
                    vec2  cornerOffset = abs(vLocal) - vRect.xy + vRect.z;
                    float edgeDistance = length(max(cornerOffset, 0.0)) + min(max(cornerOffset.x, cornerOffset.y), 0.0) - vRect.z;
                    float aaWidth = max(fwidth(edgeDistance), 0.0001);
                
                    if (vRect.w > 0.0) 
                    {
                        float innerMask = clamp(0.5 - (edgeDistance + vRect.w) / aaWidth, 0.0, 1.0);
                        color = mix(vBorderColor, color, innerMask);
                    }

                    color.a *= clamp(0.5 - edgeDistance / aaWidth, 0.0, 1.0);
                }

                FragColor = color;
            }
        )";
    }
}


#endif /*_LIB_GOOSEUI_GL_SHADERS_H_*/