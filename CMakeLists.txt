cmake_minimum_required(VERSION 3.20)
project(StutterWatch LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# spdlog
FetchContent_Declare(
  spdlog
  GIT_REPOSITORY https://github.com/gabime/spdlog.git
  GIT_TAG v1.13.0
)
FetchContent_MakeAvailable(spdlog)

# imgui only for Windows overlay
if(WIN32)
  FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG v1.90.5
  )
  FetchContent_MakeAvailable(imgui)
  set(IMGUI_SOURCES
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_demo.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_win32.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_dx11.cpp
  )
  add_library(imgui STATIC ${IMGUI_SOURCES})
  target_include_directories(imgui PUBLIC ${imgui_SOURCE_DIR} ${imgui_SOURCE_DIR}/backends)
endif()

file(GLOB APP_SOURCES CONFIGURE_DEPENDS
  app/*.cpp
  core/*.cpp
  common/*.cpp
)

if(WIN32)
  file(GLOB OVERLAY_SOURCES CONFIGURE_DEPENDS overlay/*.cpp)
  list(APPEND APP_SOURCES ${OVERLAY_SOURCES})
endif()

add_executable(stutterwatch ${APP_SOURCES})

target_include_directories(stutterwatch PRIVATE app core common overlay)

target_link_libraries(stutterwatch PRIVATE spdlog::spdlog_header_only)

if(WIN32)
  target_link_libraries(stutterwatch PRIVATE imgui d3d11 dxgi)
  target_compile_definitions(stutterwatch PRIVATE UNICODE)
endif()

install(TARGETS stutterwatch RUNTIME DESTINATION bin)
