IF(UNIX AND GOOSEUI_WAYLAND_SUPPORT AND NOT APPLE)
  MESSAGE(STATUS "[GooseUI] -- Display Service: Wayland")
  ADD_COMPILE_DEFINITIONS(GOOSEUI_HAS_WAYLAND)
  
  find_path(WAYLAND_CLIENT_DIR NAMES wayland-client.h PATH_SUFFIXES wayland)
  find_library(WAYLAND_CLIENT_LIB NAMES wayland-client)
  
  find_path(WAYLAND_EGL_DIR NAMES wayland-egl.h PATH_SUFFIXES wayland)
  find_library(WAYLAND_EGL_LIB NAMES wayland-egl)

  find_program(WAYLAND_SCANNER wayland-scanner REQUIRED)
  find_path(
    WAYLAND_PROTOCOLS_BASE 
    NAMES stable/xdg-shell/xdg-shell.xml 
    PATHS 
      /usr/share/wayland-protocols
      /usr/local/share/wayland-protocols
      /opt/share/wayland-protocols
  )

  if(NOT WAYLAND_CLIENT_DIR AND NOT WAYLAND_CLIENT_LIB)
    MESSAGE(FATAL_ERROR "[GooseUI] -- Faild to find wayland-client")
  endif()

  if(NOT WAYLAND_EGL_DIR AND NOT WAYLAND_EGL_LIB)
    MESSAGE(FATAL_ERROR "[GooseUI] -- Faild to find wayland-egl")
  endif()

  if(NOT WAYLAND_PROTOCOLS_BASE)
    MESSAGE(FATAL_ERROR "[GooseUI] -- Failed to find wayland-protocols")
  endif()

  function(generate_protocol xml_path basename)
    set(out_h "${CMAKE_CURRENT_BINARY_DIR}/wayland-protocols/${basename}-client-protocol.h")
    set(out_c "${CMAKE_CURRENT_BINARY_DIR}/wayland-protocols/${basename}-protocol.c")

    add_custom_command(
      OUTPUT ${out_h} ${out_c}
      COMMAND ${WAYLAND_SCANNER} client-header ${xml_path} ${out_h}
      COMMAND ${WAYLAND_SCANNER} private-code ${xml_path} ${out_c}
      DEPENDS ${xml_path}
      COMMENT "Generating Wayland protocol: ${basename}"
    )

    set(LIB_GOOSEUI_SRC ${LIB_GOOSEUI_SRC} ${out_c} PARENT_SCOPE)
  endfunction()

  generate_protocol("${WAYLAND_PROTOCOLS_BASE}/stable/xdg-shell/xdg-shell.xml" "xdg-shell")
  generate_protocol("${WAYLAND_PROTOCOLS_BASE}/unstable/xdg-decoration/xdg-decoration-unstable-v1.xml" "xdg-decoration-unstable-v1")
  generate_protocol("${WAYLAND_PROTOCOLS_BASE}/staging/cursor-shape/cursor-shape-v1.xml" "cursor-shape-v1")
  generate_protocol("${WAYLAND_PROTOCOLS_BASE}/stable/tablet/tablet-v2.xml" "tablet-v2")

  
  LIST(APPEND LIB_GOOSEUI_BUILD_FLAGS "wayland-client")

  LIST(
    APPEND LIB_GOOSEUI_INCLUDE 
    ${WAYLAND_CLIENT_DIR}
    ${WAYLAND_EGL_DIR}
  )

  LIST(
    APPEND LIB_GOOSEUI_EXTERNAL 
    ${WAYLAND_CLIENT_LIB}
    ${WAYLAND_EGL_LIB}
  )
  
  LIST(
    APPEND LIB_GOOSEUI_SRC
  )
  
ENDIF()