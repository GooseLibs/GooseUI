CMAKE_MINIMUM_REQUIRED(VERSION 4.2.0)
PROJECT(GooseUI VERSION 0.1.0)

# ------------------------------- Options -------------------------------
OPTION(GOOSEUI_XORG_SUPPORT "X11 Support" ON)
OPTION(GOOSEUI_WAYLAND_SUPPORT "Wayland Support" ON)
OPTION(GOOSEUI_WIN32_SUPPORT "Windows Support" ON)

OPTION(GOOSEUI_OPENGL_SUPPORT "Use OpenGL" ON)
OPTION(GOOSEUI_VULKAN_SUPPORT "Use Vulkan" OFF)

OPTION(GOOSEUI_INSTALL "ExportTargets" ON)
OPTION(GOOSEUI_TESTS "IncludeTests" ON)

# -------------------------------- Files --------------------------------
INCLUDE("${CMAKE_SOURCE_DIR}/cmake/core.cmake")
INCLUDE("${CMAKE_SOURCE_DIR}/cmake/graphics.cmake")

INCLUDE("${CMAKE_SOURCE_DIR}/cmake/windows.cmake")
INCLUDE("${CMAKE_SOURCE_DIR}/cmake/linux.cmake")
INCLUDE("${CMAKE_SOURCE_DIR}/cmake/linux-wl.cmake")
INCLUDE("${CMAKE_SOURCE_DIR}/cmake/linux-x11.cmake")

# --------------------------------- Lib ---------------------------------
ADD_LIBRARY(${PROJECT_NAME} ${LIB_GOOSEUI_SRC} "include")
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC "include")

TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PRIVATE ${LIB_GOOSEUI_INCLUDE})
TARGET_LINK_LIBRARIES(${PROJECT_NAME} PRIVATE ${LIB_GOOSEUI_EXTERNAL})
TARGET_LINK_DIRECTORIES(${PROJECT_NAME} PRIVATE ${LIB_GOOSEUI_BUILD_FLAGS})