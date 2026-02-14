cmake_minimum_required(VERSION 3.25)
project(vkrestor VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(VKRESTOR_ENABLE_VULKAN "Enable Vulkan compute in ncnn backend" ON)
option(VKRESTOR_BUILD_GUI "Build Qt/QML GUI" ON)
option(VKRESTOR_BUILD_CLI "Build CLI" ON)
option(VKRESTOR_BUILD_TESTS "Build smoke tests" ON)

find_package(ncnn CONFIG REQUIRED)
find_package(OpenCV REQUIRED COMPONENTS core imgproc imgcodecs)

set(VKRESTOR_NCNN_TARGET ncnn::ncnn)
if(NOT TARGET ncnn::ncnn AND TARGET ncnn)
  set(VKRESTOR_NCNN_TARGET ncnn)
endif()
if(NOT TARGET ${VKRESTOR_NCNN_TARGET})
  message(FATAL_ERROR "ncnn target not found. Set CMAKE_PREFIX_PATH to your ncnn install.")
endif()

add_library(vkrestor_core
  src/core/inference_engine.cpp
  src/core/model_registry.cpp
)
target_include_directories(vkrestor_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(vkrestor_core PUBLIC ${VKRESTOR_NCNN_TARGET} ${OpenCV_LIBS})
target_compile_definitions(vkrestor_core PUBLIC VKRESTOR_ENABLE_VULKAN=$<BOOL:${VKRESTOR_ENABLE_VULKAN}>)

if(VKRESTOR_BUILD_CLI)
  add_executable(vkrestor_cli src/cli/main.cpp)
  target_link_libraries(vkrestor_cli PRIVATE vkrestor_core)
endif()

if(VKRESTOR_BUILD_GUI)
  find_package(Qt6 6.5 REQUIRED COMPONENTS Core Gui Qml Quick QuickControls2)
  qt_standard_project_setup()

  qt_add_executable(vkrestor_gui
    src/gui/main.cpp
    src/gui/app_controller.cpp
    src/gui/app_controller.hpp
  )
  target_link_libraries(vkrestor_gui PRIVATE
    vkrestor_core
    Qt6::Core
    Qt6::Gui
    Qt6::Qml
    Qt6::Quick
    Qt6::QuickControls2
  )

  qt_add_resources(vkrestor_gui vkrestor_qml
    PREFIX /
    FILES
      src/gui/qml/Main.qml
  )
endif()

if(VKRESTOR_BUILD_TESTS)
  enable_testing()
  add_executable(vkrestor_smoke tests/smoke.cpp)
  target_link_libraries(vkrestor_smoke PRIVATE vkrestor_core)
  add_test(NAME vkrestor_smoke COMMAND vkrestor_smoke)
endif()

