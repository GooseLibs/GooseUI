IF(GOOSEUI_OPENGL_SUPPORT)
  SET(OpenGL_GL_PREFERENCE GLVND)
  FIND_PACKAGE(OpenGL)

  IF(OPENGL_FOUND)
    MESSAGE(STATUS "[GooseUI] -- OpenGL Enabled")
    
    LIST(APPEND LIB_GOOSEUI_LIBRARY "OpenGL::GL")
    LIST(
        APPEND LIB_GOOSEUI_SRC
        "src/platform/gl_loader.cpp"
        "src/platform/gl_renderer.cpp"
    )

    ADD_COMPILE_DEFINITIONS(LIB_GOOSEUI_OPENGL_SUPPORT)
  ENDIF()
ENDIF()

IF(GOOSEUI_VULKAN_SUPPORT)
  FIND_PACKAGE(Vulkan)
  MESSAGE(FATAL_ERROR "[GooseUI] -- Vulkan support is currently disabled")
ENDIF()

IF(UNIX AND NOT APPLE)
ENDIF()