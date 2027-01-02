#include "GooseUI/platform/gl_renderer.h"
#include "GooseUI/platform/gl_shaders.h"
#include "GooseUI/platform/gl_loader.h"

#include <algorithm>


namespace GooseUI::gl // Local
{
    unsigned int renderer::_createProgram(const std::string &vertexShader, const std::string &fragmentShader)
    {
        unsigned int compiledVertexShader = _compileShader(vertexShader, GL_VERTEX_SHADER);
        unsigned int compiledFragmentShader = _compileShader(fragmentShader, GL_FRAGMENT_SHADER);
        unsigned int program = glCreateProgram();

        glAttachShader(program, compiledVertexShader);
        glAttachShader(program, compiledFragmentShader);

        glLinkProgram(program);

        glDeleteShader(compiledVertexShader);
        glDeleteShader(compiledFragmentShader);

        return program;
    }

    unsigned int renderer::_compileShader(const std::string &shader, unsigned int type)
    {
        unsigned int shaderID = glCreateShader(type);
        const char* c_shader = shader.c_str();

        glShaderSource(shaderID, 1, &c_shader, nullptr);
        glCompileShader(shaderID);

        int completed;
        glGetShaderiv(shaderID, GL_COMPILE_STATUS, &completed);
        if(!completed)
        {
            char infoLog[512];
            glGetShaderInfoLog(shaderID, 512, nullptr, infoLog);
            printf("[GooseUI] Shader compile error: %s", infoLog);
        }

        return shaderID;
    }
}

namespace GooseUI::gl // Private
{
    renderer::renderer(){}
    renderer::~renderer()
    {
        glDeleteBuffers(1, &_sharedShader.vbo);
        glDeleteBuffers(1, &_sharedShader.ebo);
        glDeleteVertexArrays(1, &_sharedShader.vao);
        glDeleteProgram(_sharedShader.shader);
    }

    void renderer::init()
    {
        if(!isloaded()) { load(); printf("[GooseUI] Initilizing OpenGL \n"); }

        // initilize Resources
        if(_sharedShader.vbo == 0)
        {
            glGenVertexArrays(1, &_sharedShader.vao);
            glBindVertexArray(_sharedShader.vao);

            glGenBuffers(1, &_sharedShader.vbo);
            glBindBuffer(GL_ARRAY_BUFFER, _sharedShader.vbo);
            glBufferData(GL_ARRAY_BUFFER, 6 * 8 * sizeof(float), nullptr, GL_DYNAMIC_DRAW);

            unsigned int indices[] = {0, 1, 2, 2, 3, 0};
            glGenBuffers(1, &_sharedShader.ebo);
            glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _sharedShader.ebo);
            glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

            // position
            glEnableVertexAttribArray(0);
            glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 18 * sizeof(float), (void*)0);
            
            // tex coords
            glEnableVertexAttribArray(1);
            glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 18 * sizeof(float), (void*)(2 * sizeof(float)));
            
            // color
            glEnableVertexAttribArray(2);
            glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, 18 * sizeof(float), (void*)(4 * sizeof(float)));
            
            // local
            glEnableVertexAttribArray(3);
            glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, 18 * sizeof(float), (void*)(8 * sizeof(float)));
            
            // halfW, halfH, radius, border
            glEnableVertexAttribArray(4);
            glVertexAttribPointer(4, 4, GL_FLOAT, GL_FALSE, 18 * sizeof(float), (void*)(10 * sizeof(float)));
            
            // border color
            glEnableVertexAttribArray(5);
            glVertexAttribPointer(5, 4, GL_FLOAT, GL_FALSE, 18 * sizeof(float), (void*)(14 * sizeof(float)));

            _sharedShader.shader = _createProgram(shared_vertexSrc, shared_fragmentSrc);
            glBindVertexArray(0);
        }
    }

    void renderer::beginFrame(int windowWidth, int windowHeight, const color &color)
    {
        _windowWidth = windowWidth;
        _windowHeight = windowHeight;

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        glEnable(GL_SCISSOR_TEST);
        glScissor(0, 0, _windowWidth, _windowHeight);
        
        glClearColor(color.R, color.G, color.B, color.A);
        glClear(GL_COLOR_BUFFER_BIT);

        glViewport(0, 0, _windowWidth, _windowHeight);
    }

    void renderer::endFrame()
    {
        // HANDELED PER WINDOW
    }

    unsigned int renderer::uploadTexture(const unsigned char *pixelData, int width, int height, bool crispPixels, bool grayscale)
    {
        // Convert form Crossplatform API to OpenGL
        unsigned int internalFormat = grayscale ? GL_R8 : GL_RGBA8;
        unsigned int format = grayscale ? GL_RED : GL_RGBA;
        unsigned int filter = crispPixels ? GL_NEAREST : GL_LINEAR;
            
        unsigned int id;
        glGenTextures(1, &id);
        
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, id);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

        if (grayscale) 
        {
            glTexParameteri(GL_TEXTURE_2D, 0x8E42, GL_RED);
            glTexParameteri(GL_TEXTURE_2D, 0x8E43, GL_RED);
            glTexParameteri(GL_TEXTURE_2D, 0x8E44, GL_RED);
            glTexParameteri(GL_TEXTURE_2D, 0x8E45, GL_RED);
        }

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filter);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filter);

        glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, width, height, 0, format, GL_UNSIGNED_BYTE, pixelData);
        glBindTexture(GL_TEXTURE_2D, 0);
        return id;
    }

    void renderer::drawRect(float X, float Y, float W, float H, const color &C, float radius, float borderWidth, const color &borderColor)
    {
        const float x0 = (2.0f * X) / _windowWidth - 1.0f;
        const float x1 = (2.0f * (X + W)) / _windowWidth - 1.0f;
        const float y0 = 1.0f - 2.0f * Y / _windowHeight;
        const float y1 = 1.0f - 2.0f * (Y + H) / _windowHeight;

        const float hw = W * 0.5f;
        const float hh = H * 0.5f;
        const float rad = std::max(0.0f, std::min({radius, hw, hh}));
        const color& B = borderColor;

        const float vertices[6][18] = {
            { x0,y0, 0,0, C.R,C.G,C.B,C.A, -hw,-hh, hw,hh,rad,borderWidth, B.R,B.G,B.B,B.A },
            { x1,y0, 0,0, C.R,C.G,C.B,C.A,  hw,-hh, hw,hh,rad,borderWidth, B.R,B.G,B.B,B.A },
            { x0,y1, 0,0, C.R,C.G,C.B,C.A, -hw, hh, hw,hh,rad,borderWidth, B.R,B.G,B.B,B.A },
            { x1,y0, 0,0, C.R,C.G,C.B,C.A,  hw,-hh, hw,hh,rad,borderWidth, B.R,B.G,B.B,B.A },
            { x1,y1, 0,0, C.R,C.G,C.B,C.A,  hw, hh, hw,hh,rad,borderWidth, B.R,B.G,B.B,B.A },
            { x0,y1, 0,0, C.R,C.G,C.B,C.A, -hw, hh, hw,hh,rad,borderWidth, B.R,B.G,B.B,B.A },
        };

        glUseProgram(_sharedShader.shader);
        glUniform1i(glGetUniformLocation(_sharedShader.shader, "u_Mode"), 0);
    
        glBindVertexArray(_sharedShader.vao);
        glBindBuffer(GL_ARRAY_BUFFER, _sharedShader.vbo);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STREAM_DRAW);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glBindVertexArray(0);
    }

    void renderer::drawTexture(unsigned int ID, float X, float Y, float W, float H, float u0, float u1, float v0, float v1, const color &C, bool isImage)
    {
        const float x0 = (2.0f * X) / _windowWidth - 1.0f;
        const float x1 = (2.0f * (X + W)) / _windowWidth - 1.0f;
        const float y0 = 1.0f - 2.0f * Y / _windowHeight;
        const float y1 = 1.0f - 2.0f * (Y + H) / _windowHeight;

        const float vertices[6][18] = {
            { x0,y0, u0,v0, C.R,C.G,C.B,C.A },
            { x1,y0, u1,v0, C.R,C.G,C.B,C.A },
            { x0,y1, u0,v1, C.R,C.G,C.B,C.A },
            { x1,y0, u1,v0, C.R,C.G,C.B,C.A },
            { x1,y1, u1,v1, C.R,C.G,C.B,C.A },
            { x0,y1, u0,v1, C.R,C.G,C.B,C.A },
        };

        glUseProgram(_sharedShader.shader);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, ID);
        glUniform1i(glGetUniformLocation(_sharedShader.shader, "u_Texture"), 0);
        glUniform1i(glGetUniformLocation(_sharedShader.shader, "u_Mode"), isImage ? 2 : 1);
    
        glBindVertexArray(_sharedShader.vao);
        glBindBuffer(GL_ARRAY_BUFFER, _sharedShader.vbo);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STREAM_DRAW);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glBindVertexArray(0);
    }

    void renderer::drawSdfFont()
    {
        // TODO
    }

    // returns
    int renderer::hasContext(){ return _context != nullptr; }
    context& renderer::getContext(){ return *_context; }
    void renderer::setContext(context *ctx){ _context = ctx; }
}